// Backend Vulkan 1.1: pipeline cache simples, descritores por draw,
// uploads host-visible (correção primeiro; subalocação/staging persistente
// é etapa de perf com frame real). Sem MSAA/bindless/interlock.
#include "xenos_draw/vulkan_backend.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <initializer_list>
#include <map>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <unistd.h>

namespace xenos_draw {
namespace {

bool vk_ok(VkResult r, const char* what, std::string& error) {
  if (r == VK_SUCCESS) return true;
  error = std::string(what) + " falhou: VkResult=" + std::to_string(int(r));
  return false;
}

VkBlendFactor blend_factor(uint32_t f, bool& ok) {
  ok = true;
  switch (f) {
    case 0: return VK_BLEND_FACTOR_ZERO;
    case 1: return VK_BLEND_FACTOR_ONE;
    case 4: return VK_BLEND_FACTOR_SRC_COLOR;
    case 5: return VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
    case 6: return VK_BLEND_FACTOR_SRC_ALPHA;
    case 7: return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    case 8: return VK_BLEND_FACTOR_DST_COLOR;
    case 9: return VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR;
    case 10: return VK_BLEND_FACTOR_DST_ALPHA;
    case 11: return VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA;
    case 12: return VK_BLEND_FACTOR_CONSTANT_COLOR;
    case 13: return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR;
    case 14: return VK_BLEND_FACTOR_CONSTANT_ALPHA;
    case 15: return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA;
    case 16: return VK_BLEND_FACTOR_SRC_ALPHA_SATURATE;
    default: ok = false; return VK_BLEND_FACTOR_ONE;
  }
}
VkBlendOp blend_op(uint32_t op, bool& ok) {
  ok = true;
  switch (op) {
    case 0: return VK_BLEND_OP_ADD;
    case 1: return VK_BLEND_OP_SUBTRACT;
    case 2: return VK_BLEND_OP_MIN;
    case 3: return VK_BLEND_OP_MAX;
    case 4: return VK_BLEND_OP_REVERSE_SUBTRACT;
    default: ok = false; return VK_BLEND_OP_ADD;
  }
}
VkCompareOp compare_op(uint32_t f) {
  // CompareFunction Xenos já está na ordem Vulkan (never..always).
  return static_cast<VkCompareOp>(std::min(f, 7u));
}
VkStencilOp stencil_op(uint32_t op) {
  switch (op) {
    case 0: return VK_STENCIL_OP_KEEP;
    case 1: return VK_STENCIL_OP_ZERO;
    case 2: return VK_STENCIL_OP_REPLACE;
    case 3: return VK_STENCIL_OP_INCREMENT_AND_CLAMP;
    case 4: return VK_STENCIL_OP_DECREMENT_AND_CLAMP;
    case 5: return VK_STENCIL_OP_INVERT;
    case 6: return VK_STENCIL_OP_INCREMENT_AND_WRAP;
    default: return VK_STENCIL_OP_DECREMENT_AND_WRAP;
  }
}
VkSamplerAddressMode clamp_mode(uint32_t c) {
  switch (c) {
    case 0: return VK_SAMPLER_ADDRESS_MODE_REPEAT;
    case 1: return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
    case 2: case 4: return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    case 3: case 5: return VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE;
    default: return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER;
  }
}

}  // namespace

bool expand_primitives(const DrawPacket& packet, const DrawState& state,
                       const std::vector<uint32_t>& indices,
                       std::vector<uint32_t>& out,
                       VkPrimitiveTopology& topology, bool& restart,
                       std::string& error) {
  out.clear();
  restart = false;
  // Rodada38: sem copia intermediaria src (era indices copiado 2x +
  // 2 allocs por draw; census indices ~55M/90s VM). Auto-index gera
  // direto em out; quad list le da fonte (gerada se auto-index).
  const bool auto_index = packet.source_select == 2;
  std::vector<uint32_t> auto_src;
  const std::vector<uint32_t>* src_ptr = &indices;
  if (auto_index && packet.prim_type == 13) {
    auto_src.resize(packet.num_indices);
    for (uint32_t i = 0; i < packet.num_indices; ++i) auto_src[i] = i;
    src_ptr = &auto_src;
  }
  const std::vector<uint32_t>& src = *src_ptr;
  auto fill_out = [&]() {
    if (auto_index) {
      out.resize(packet.num_indices);
      for (uint32_t i = 0; i < packet.num_indices; ++i) out[i] = i;
    } else {
      out = indices;
    }
  };
  const uint32_t reset = state.raster.multi_prim_ib_enable
                             ? state.multi_prim_reset_index
                             : UINT32_MAX;
  auto is_reset = [&](uint32_t v) { return v == reset; };
  switch (packet.prim_type) {
    case 1: topology = VK_PRIMITIVE_TOPOLOGY_POINT_LIST; break;
    case 2: topology = VK_PRIMITIVE_TOPOLOGY_LINE_LIST; break;
    case 3: topology = VK_PRIMITIVE_TOPOLOGY_LINE_STRIP; restart = true; break;
    case 4: topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST; break;
    case 5: topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN; restart = true; break;
    case 6: case 7:
      topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP; restart = true; break;
    case 12: topology = VK_PRIMITIVE_TOPOLOGY_LINE_STRIP; restart = true; break;
    case 8:  // rectangle list: 4o canto não existe no buffer de índices;
             // quem gera o vértice é expand_rectangle_list (record_draw).
      error = "rectangle list requer expand_rectangle_list (geracao de 4o vertice)";
      return false;
    case 13: {  // quad list -> triângulos
      topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
      for (size_t i = 0; i + 3 < src.size(); i += 4) {
        if (is_reset(src[i])) continue;
        out.insert(out.end(), {src[i], src[i + 1], src[i + 2],
                               src[i], src[i + 2], src[i + 3]});
      }
      return true;
    }
    case 14: {  // quad strip -> triângulos
      topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
      restart = true;
      fill_out();
      break;
    }
    case 15:  // polygon -> fan
      topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN;
      restart = true;
      fill_out();
      break;
    default:
      error = "prim_type " + std::to_string(packet.prim_type) +
              " nao suportado (tessellation/2D copy/...)";
      return false;
  }
  if (out.empty()) fill_out();
  if (restart && reset != UINT32_MAX)
    for (uint32_t& v : out)
      if (v == reset) v = 0xFFFFFFFFu;
  return true;
}

bool expand_rectangle_list(
    const PreparedDraw& draw,
    std::vector<std::vector<std::array<float, 4>>>& out_vertex_data,
    std::vector<uint32_t>& out_indices, std::string& error) {
  // r53b: materializa da fonte efetiva (shared ou legado); rect
  // list e o unico caminho que precisa da copia expandida.
  out_vertex_data.resize(draw.vertex_data.size());
  for (size_t loc = 0; loc < draw.vertex_data.size(); ++loc) {
    const auto span = vertex_attribute_data(draw, loc);
    out_vertex_data[loc].assign(span.begin(), span.end());
  }
  out_indices.clear();
  std::vector<uint32_t> src = draw.indices;
  if (draw.packet.source_select == 2) {  // auto-index
    src.resize(draw.packet.num_indices);
    for (uint32_t i = 0; i < draw.packet.num_indices; ++i) src[i] = i;
  }
  if (src.size() % 3 != 0) {
    error = "rectangle list com count nao multiplo de 3 (" +
            std::to_string(src.size()) + ")";
    return false;
  }
  const uint32_t reset = draw.state.raster.multi_prim_ib_enable
                             ? draw.state.multi_prim_reset_index
                             : UINT32_MAX;
  // vertex_data é indexado por vértice guest (0..vertex_count-1) e o draw
  // indexado soma indx_offset via vertexOffset; o vértice sintético entra no
  // fim do array e seu índice emitido compensa o offset.
  const uint32_t base_vertex_count =
      out_vertex_data.empty() ? draw.vertex_count
                              : uint32_t(out_vertex_data[0].size());
  if (draw.state.indx_offset > base_vertex_count) {
    error = "rectangle list com indx_offset alem dos vertices decodificados";
    return false;
  }
  uint32_t synthetic_count = 0;
  for (size_t i = 0; i < src.size(); i += 3) {
    const uint32_t a = src[i], b = src[i + 1], c = src[i + 2];
    if (a == reset || b == reset || c == reset) {
      error = "rectangle list com restart multi-prim nao suportado";
      return false;
    }
    const uint32_t ia = a + draw.state.indx_offset;
    const uint32_t ib = b + draw.state.indx_offset;
    const uint32_t ic = c + draw.state.indx_offset;
    if (ia >= base_vertex_count || ib >= base_vertex_count ||
        ic >= base_vertex_count) {
      error = "rectangle list com indice alem dos vertices decodificados";
      return false;
    }
    // Rodada11 (evidência VM): rect a=(0,0) b=(640,0) c=(640,360) — c é o
    // canto OPOSTO a a, b é adjacente. 4o vértice d = a + c - b = (0,360)
    // por atributo (exato p/ posição e interpoladores afins de quad UI).
    // A fórmula antiga b+c-a gerava paralelogramo deslocado.
    for (auto& attribute : out_vertex_data) {
      std::array<float, 4> d{};
      for (int comp = 0; comp < 4; ++comp)
        d[comp] = attribute[ia][comp] + attribute[ic][comp] - attribute[ib][comp];
      attribute.push_back(d);
    }
    const uint32_t d_index =
        base_vertex_count + synthetic_count - draw.state.indx_offset;
    ++synthetic_count;
    out_indices.insert(out_indices.end(), {a, b, c, a, c, d_index});
  }
  return true;
}

// Rodada23 integrador: alpha_ref via push constant (offset 0, float,
// fragment). Antes o ref float animado era constante SPIR-V: variante
// de modulo/pipeline por valor de fade, leak ate OOM na VM/device.
bool apply_alpha_test_spirv(const std::vector<uint32_t>& spirv, uint32_t func,
                            std::vector<uint32_t>& out,
                            std::string& error) {
  out = spirv;
  if (func == 7) return true;  // always: sem discard
  if (func > 7) {
    error = "alpha test func invalida: " + std::to_string(func);
    return false;
  }
  if (spirv.size() < 5 || spirv[0] != 0x07230203u) {
    error = "alpha test: SPIR-V invalido";
    return false;
  }
  // Opcodes SPIR-V usados aqui.
  constexpr uint16_t kOpTypeBool = 20, kOpTypeFloat = 22, kOpTypeVector = 23,
                     kOpTypePointer = 32, kOpConstant = 43,
                     kOpConstantFalse = 42, kOpFunction = 54,
                     kOpVariable = 59, kOpLoad = 61,
                     kOpCompositeExtract = 81, kOpDecorate = 71,
                     kOpLabel = 248, kOpBranchConditional = 250,
                     kOpKill = 252, kOpReturn = 253,
                     kOpSelectionMerge = 247, kOpTypeInt = 21,
                     kOpTypeStruct = 30, kOpAccessChain = 65,
                     kOpMemberDecorate = 72;
  // Localiza tipos, a variável de saída Location 0 e o fim da seção de
  // tipos/constantes/globais (primeiro OpFunction).
  uint32_t t_bool = 0, t_float = 0, t_vec4 = 0, t_ptr_out_vec4 = 0;
  uint32_t out_var = 0, false_const = 0;
  size_t first_function = spirv.size();
  size_t float_type_end = 0;
  size_t first_type = spirv.size();
  std::map<uint32_t, uint32_t> location_of_var;
  std::map<uint32_t, uint32_t> var_pointer_type;
  for (size_t i = 5; i < spirv.size();) {
    const uint32_t word = spirv[i];
    const uint32_t count = word >> 16;
    const uint16_t opcode = uint16_t(word & 0xFFFF);
    if (count == 0 || i + count > spirv.size()) {
      error = "alpha test: SPIR-V truncado";
      return false;
    }
    const uint32_t* ops = &spirv[i + 1];
    if (opcode >= 19 && opcode <= 38 && first_type == spirv.size())
      first_type = i;
    switch (opcode) {
      case kOpTypeBool: t_bool = ops[0]; break;
      case kOpTypeFloat:
        if (count >= 3 && ops[1] == 32) { t_float = ops[0]; float_type_end = i + count; }
        break;
      case kOpTypeVector:
        if (count >= 4 && ops[1] == t_float && ops[2] == 4) t_vec4 = ops[0];
        break;
      case kOpTypePointer:
        // StorageClass Output = 3.
        if (count >= 4 && ops[1] == 3 && ops[2] == t_vec4) t_ptr_out_vec4 = ops[0];
        break;
      case kOpConstantFalse: false_const = ops[1]; break;
      case kOpDecorate:
        // Decoration Location = 30.
        if (count >= 4 && ops[1] == 30) location_of_var[ops[0]] = ops[2];
        break;
      case kOpVariable:
        if (count >= 4 && ops[2] == 3) var_pointer_type[ops[1]] = ops[0];
        break;
      case kOpFunction:
        if (first_function == spirv.size()) first_function = i;
        break;
      default: break;
    }
    i += count;
  }
  for (const auto& [var, location] : location_of_var)
    if (location == 0 && var_pointer_type[var] == t_ptr_out_vec4) out_var = var;
  if (!t_bool || !t_float || !t_vec4 || !t_ptr_out_vec4 || !out_var ||
      !float_type_end || first_function == spirv.size()) {
    error = "alpha test requer PS com export oC0 (Location 0 vec4)";
    return false;
  }
  uint32_t next_id = spirv[3];  // bound
  auto new_id = [&]() { return next_id++; };
  auto emit = [](std::vector<uint32_t>& dst, uint16_t opcode,
                 std::initializer_list<uint32_t> ops) {
    dst.push_back((uint32_t(ops.size() + 1) << 16) | opcode);
    dst.insert(dst.end(), ops.begin(), ops.end());
  };
  // Push constant {float alpha_ref}: struct+ptr+var na secao de
  // tipos/globais, decoracoes Block/Offset na secao de anotacoes.
  const uint32_t t_int = new_id();
  const uint32_t int_zero = new_id();
  const uint32_t pc_struct = new_id();
  const uint32_t pc_ptr_struct = new_id();
  const uint32_t pc_ptr_float = new_id();
  const uint32_t pc_var = new_id();
  std::vector<uint32_t> constants;
  emit(constants, kOpTypeInt, {t_int, 32, 0});
  emit(constants, kOpConstant, {t_int, int_zero, 0});
  if (func == 0 && !false_const) {
    false_const = new_id();
    emit(constants, kOpConstantFalse, {t_bool, false_const});
  }
  std::vector<uint32_t> decorations;
  // Decoration Block = 2; MemberDecorate Offset = 35.
  emit(decorations, kOpDecorate, {pc_struct, 2});
  emit(decorations, kOpMemberDecorate, {pc_struct, 0, 35, 0});
  std::vector<uint32_t> globals;
  emit(globals, kOpTypeStruct, {pc_struct, t_float});
  // StorageClass PushConstant = 9.
  emit(globals, kOpTypePointer, {pc_ptr_struct, 9, pc_struct});
  emit(globals, kOpTypePointer, {pc_ptr_float, 9, t_float});
  emit(globals, kOpVariable, {pc_ptr_struct, pc_var, 9});
  // Comparação ordenada alpha <func> ref (NaN reprova, exceto != ordenado
  // também reprova — mesmo comportamento do compare fixo D3D p/ NaN).
  uint16_t compare_opcode = 0;
  switch (func) {
    case 1: compare_opcode = 184; break;  // OpFOrdLessThan
    case 2: compare_opcode = 180; break;  // OpFOrdEqual
    case 3: compare_opcode = 188; break;  // OpFOrdLessThanEqual
    case 4: compare_opcode = 186; break;  // OpFOrdGreaterThan
    case 5: compare_opcode = 182; break;  // OpFOrdNotEqual
    case 6: compare_opcode = 190; break;  // OpFOrdGreaterThanEqual
    default: break;                       // 0 = never
  }
  // Reconstrói: header + constantes inseridas + corpo com teste antes de
  // cada OpReturn (o tradutor emite um único return no fim do main, mas o
  // patch não depende disso).
  std::vector<uint32_t> result;
  result.reserve(spirv.size() + constants.size() + decorations.size() +
                 globals.size() + 32);
  result.insert(result.end(), spirv.begin(), spirv.begin() + 5);
  bool patched_return = false;
  for (size_t i = 5; i < spirv.size();) {
    if (i == first_type)
      result.insert(result.end(), decorations.begin(), decorations.end());
    if (i == first_function)
      result.insert(result.end(), globals.begin(), globals.end());
    const uint32_t word = spirv[i];
    const uint32_t count = word >> 16;
    const uint16_t opcode = uint16_t(word & 0xFFFF);
    if (opcode == kOpReturn && i >= first_function) {
      const uint32_t color = new_id();
      const uint32_t alpha = new_id();
      const uint32_t pass = (func == 0) ? false_const : new_id();
      const uint32_t kill_label = new_id();
      const uint32_t merge_label = new_id();
      emit(result, kOpLoad, {t_vec4, color, out_var});
      emit(result, kOpCompositeExtract, {t_float, alpha, color, 3});
      if (func != 0) {
        const uint32_t ref_ptr = new_id();
        const uint32_t ref_val = new_id();
        emit(result, kOpAccessChain, {pc_ptr_float, ref_ptr, pc_var, int_zero});
        emit(result, kOpLoad, {t_float, ref_val, ref_ptr});
        emit(result, compare_opcode, {t_bool, pass, alpha, ref_val});
      }
      emit(result, kOpSelectionMerge, {merge_label, 0});
      emit(result, kOpBranchConditional, {pass, merge_label, kill_label});
      emit(result, kOpLabel, {kill_label});
      emit(result, kOpKill, {});
      emit(result, kOpLabel, {merge_label});
      patched_return = true;
    }
    result.insert(result.end(), spirv.begin() + i, spirv.begin() + i + count);
    if (i + count == float_type_end)
      result.insert(result.end(), constants.begin(), constants.end());
    i += count;
  }
  if (!patched_return) {
    error = "alpha test: PS sem OpReturn p/ injetar discard";
    return false;
  }
  result[3] = next_id;  // bound atualizado
  out = std::move(result);
  return true;
}

void DrawResources::destroy(VkDevice device) {
  if (descriptor_pool) vkDestroyDescriptorPool(device, descriptor_pool, nullptr);
  for (VkSampler s : samplers) vkDestroySampler(device, s, nullptr);
  for (VkImageView v : image_views) vkDestroyImageView(device, v, nullptr);
  for (VkImage i : images) vkDestroyImage(device, i, nullptr);
  for (VkBuffer b : buffers) vkDestroyBuffer(device, b, nullptr);
  for (VkDeviceMemory m : memories) vkFreeMemory(device, m, nullptr);
  *this = DrawResources{};
}

struct VulkanDrawRenderer::Impl {
  VkPhysicalDevice physical = VK_NULL_HANDLE;
  VkDevice device = VK_NULL_HANDLE;
  VkPhysicalDeviceMemoryProperties mem_props{};
  // r48 integrador: BGRA8 sampled+transfer_dst e obrigatorio no
  // Vulkan 1.1, mas driver (G57/FlareVK) nao conferido no device.
  // Consulta format properties 1x; sem suporte, imagem RGBA8 com os
  // mesmos bytes + view swizzle R<->B compensa (zero copia CPU).
  // F1_R48_BGRA_UNSUPPORTED=1 forca o fallback p/ teste VM.
  // r58 cores (device v237: swapchain/RT format=37 RGBA8_UNORM,
  // R48_BGRA sampled_transfer_dst=1, resolve dest_format=6, present
  // shader passthrough com alpha forcado — cores erradas so no
  // device; frame VM lavapipe correto): a imagem BGRA do stash era
  // o unico formato divergente do caminho device (RT, latch,
  // swapchain e present sao todos RGBA8). Default agora e o
  // fallback RGBA8+view-swizzle-RB, byte-equivalente e sem custo
  // por pixel, eliminando a dependencia do sampled BGRA do driver.
  // Rollback: F1_R58_BGRA_IMAGE=1 volta a imagem BGRA (se o driver
  // reportar suporte); F1_R48_BGRA_UNSUPPORTED=1 segue forcando o
  // fallback mesmo com o rollback ligado.
  int bgra_ok_cache = -1;
  bool bgra_sampled_ok() {
    if (bgra_ok_cache >= 0) return bgra_ok_cache != 0;
    bool ok = false;
    const char* force = std::getenv("F1_R48_BGRA_UNSUPPORTED");
    const char* want_bgra = std::getenv("F1_R58_BGRA_IMAGE");
    const bool bgra_image_on =
        want_bgra && std::strcmp(want_bgra, "0") != 0;
    if (physical && bgra_image_on &&
        !(force && std::strcmp(force, "0") != 0)) {
      VkFormatProperties fp{};
      vkGetPhysicalDeviceFormatProperties(
          physical, VK_FORMAT_B8G8R8A8_UNORM, &fp);
      const VkFormatFeatureFlags need =
          VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT |
          VK_FORMAT_FEATURE_TRANSFER_DST_BIT;
      ok = (fp.optimalTilingFeatures & need) == need;
    }
    bgra_ok_cache = ok ? 1 : 0;
    std::fprintf(stderr, "R48_BGRA sampled_transfer_dst=%d%s\n", ok ? 1 : 0,
                 ok ? "" : " fallback=RGBA8+view-swizzle-RB");
    return ok;
  }
  // Rodada40: unordered_map (find por draw; std::map pagava arvore).
  std::unordered_map<uint64_t, VkPipeline> pipelines;
  std::unordered_map<uint64_t, VkPipelineLayout> layouts;
  std::unordered_map<uint64_t, VkDescriptorSetLayout> set_layouts;
  // Rodada41 (default ON r43 (desc -70-85% us/draw, hit ~97%); F1_R41_DESC_CACHE=0 desliga): variantes com UBO
  // dinamico (binding 0 UNIFORM_BUFFER_DYNAMIC) p/ o cache de
  // descriptor set abaixo. Mapas separados: layout dinamico nao e
  // compativel com pipeline layout estatico (descriptorType difere).
  std::unordered_map<uint64_t, VkPipelineLayout> layouts_dyn;
  std::unordered_map<uint64_t, VkDescriptorSetLayout> set_layouts_dyn;
  std::unordered_map<uint64_t, VkShaderModule> modules;
  // Rodada19: cache de VkImage+view+sampler por content_key do backend
  // (fetch constant crua + hash do conteúdo guest). Sem ele, cada draw
  // criava imagem/memória/view/sampler + staging + copy (record 18% do
  // wall VM r19a). Admissão só na 2ª aparição da chave: frame de vídeo
  // YUV muda o hash a cada frame e não polui o cache. Eviction LRU só
  // de entrada sem uso há >1024 draws (+waitIdle): a integração faz
  // submit+wait por draw, e a guarda de idade protege cmd buffer ainda
  // não submetido de chamador genérico. F1_TEX_CACHE=0 desliga junto
  // com o cache decodificado do backend (A/B).
  struct CachedTex {
    bool sampler_cached = false;  // r56b: sampler do cache r56
    VkImage image = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkImageView view = VK_NULL_HANDLE;
    VkSampler sampler = VK_NULL_HANDLE;
    uint64_t bytes = 0;
    uint64_t last_used_draw = 0;
  };
  std::unordered_map<uint64_t, CachedTex> tex_cache;
  std::unordered_map<uint64_t, uint32_t> tex_seen;
  uint64_t tex_cache_bytes = 0, draw_counter = 0;
  // Rodada40 diag: sub-timers do record (F1_DIAG_TIMING).
  uint64_t rt_expand_ns = 0, rt_pipe_ns = 0, rt_upload_ns = 0,
           rt_tex_ns = 0, rt_desc_ns = 0, rt_cmd_ns = 0;
  // r49b sub-timers restantes (diag only)
  uint64_t r49_module_ns=0,r49_layout_ns=0,r49_pipekey_ns=0,r49_pipecreate_ns=0,
    r49_module_miss=0,r49_pipe_miss=0,r49_layout_miss=0,
    r49_ubo_ns=0,r49_vtxup_ns=0,r49_ssboup_ns=0,r49_idxup_ns=0,
    r49_ubo_B=0,r49_vtx_B=0,r49_ssbo_B=0,r49_idx_B=0,r49_ssbo_cache_hit=0,
    r49_tex_n=0,r49_tex_stash_ns=0,r49_tex_cache_ns=0,r49_tex_upload_ns=0,
    r49_tex_stash_n=0,r49_tex_stash_up=0,r49_tex_cache_hit=0,r49_tex_vol=0,
    r49_tex_vol_B=0,r49_desc_key_ns=0,r49_desc_write_ns=0,
    r49_ssbo_cache_ns=0,r49_ssbo_lazy_ns=0,r49_ssbo_copy_ns=0,
    r49_ssbo_cache_n=0,r49_ssbo_lazy_n=0,r49_ssbo_copy_n=0,
    r49_ssbo_lazy_B=0,r49_ssbo_copy_B=0,r49_ssbo_slots=0;
  std::unordered_map<uint64_t,uint64_t> r49_ssbo_keys_seen, r49_lazy_seen;
  uint64_t r49_lazy_repeat=0, r49_copy_repeat=0;
  // r50a frente A census ssbo_lazy persistente + swap.
  uint64_t r50_lazy_persist_n=0, r50_lazy_persist_B=0,
           r50_lazy_epoch_repeat=0, r50_lazy_first_skip=0,
           r50_lazy_fallback=0, r50_lazy_admit=0, r50_lazy_evict=0,
           r50_swap_fast_n=0, r50_swap_fast_B=0;
  static bool diag_timing() {
    static const bool on = std::getenv("F1_DIAG_TIMING") != nullptr;
    return on;
  }
  // r53a frente A: GPU copy direto do buffer adotado (stash r52) p/
  // a imagem persistente, sem memcpy ext->staging. Default ON;
  // F1_R53_TEX_GPU_COPY=0 = staging legado (A/B mesmo binario; a
  // integracao tambem le o env: sem TRANSFER_SRC no anel e sem
  // adopt_vk_buffer, entao o rollback nao grava copy invalida).
  static bool r53_gpu_copy_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R53_TEX_GPU_COPY");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  uint64_t r53_gpu_copy_n = 0, r53_gpu_copy_B = 0,
           r53_staging_n = 0, r53_staging_B = 0;
  // Rodada40: flags diag R28 cacheadas (getenv por draw removido).
  static uint32_t diag_flags() {
    static const uint32_t f = [] {
      uint32_t v = 0;
      if (std::getenv("F1_R28_NO_CULL")) v |= 1;
      if (std::getenv("F1_R28_NO_STENCIL")) v |= 2;
      if (std::getenv("F1_R28_NO_BLEND")) v |= 4;
      if (std::getenv("F1_R28_MASK15")) v |= 8;
      if (std::getenv("F1_DIAG_NO_DEPTH")) v |= 16;
      if (std::getenv("F1_R25_NO_ALPHA_TEST")) v |= 32;
      if (std::getenv("F1_DIAG_MEM")) v |= 64;
      return v;
    }();
    return f;
  }

  // ---- r50 frente B: VkPipelineCache (memoria + persistente opt-in)
  // Legado: vkCreateGraphicsPipelines(VK_NULL_HANDLE) recompilava
  // VS+PS a cada pipeline distinto (r49: pipecreate 1539ms/158
  // misses lavapipe, one-off de loading; no G57 e compile do
  // driver). Cache em memoria ja deixa o driver reusar shader
  // compilado entre pipelines que compartilham modulo; com
  // F1_R50_PIPE_CACHE_PATH=<arquivo> o blob do driver persiste
  // entre runs (header validado vendor/device/UUID; invalido =
  // ignora e comeca vazio). Save periodico a cada 16 pipelines
  // novos + shutdown/~Impl (runner morto por timeout/crash nao
  // perde tudo), atomico tmp+rename, teto 64MB.
  // Rollback exato legado: F1_R50_PIPE_CACHE=0 (VK_NULL_HANDLE).
  VkPipelineCache r50_pipe_cache = VK_NULL_HANDLE;
  VkPhysicalDeviceProperties r50_props{};
  std::string r50_pipe_path;
  bool r50_pipe_dirty = false, r50_pipe_save_pending = false;
  int r50_pipe_state = 0;  // 0=off 1=memoria 2=persistente-loaded 3=persistente-cold
  uint64_t r50_pipe_saves = 0, r50_pipe_save_ns = 0,
           r50_pipe_loaded_B = 0, r50_pipe_saved_B = 0;
  static bool r50_pipe_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R50_PIPE_CACHE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  void r50_pipe_cache_save(const char* why) {
    if (!r50_pipe_cache || r50_pipe_path.empty() || !r50_pipe_dirty)
      return;
    const int64_t t0 = now_ns();
    size_t size = 0;
    std::vector<uint8_t> data;
    bool ok = vkGetPipelineCacheData(device, r50_pipe_cache, &size,
                                     nullptr) == VK_SUCCESS &&
              size >= sizeof(VkPipelineCacheHeaderVersionOne) &&
              size <= (64ull << 20);
    if (ok) {
      data.resize(size);
      ok = vkGetPipelineCacheData(device, r50_pipe_cache, &size,
                                  data.data()) == VK_SUCCESS;
      data.resize(size);
    }
    if (ok) {
      const std::string tmp = r50_pipe_path + ".tmp";
      FILE* f = std::fopen(tmp.c_str(), "wb");
      ok = f && std::fwrite(data.data(), 1, data.size(), f) == data.size();
      if (f) ok = (std::fclose(f) == 0) && ok;
      if (ok) ok = std::rename(tmp.c_str(), r50_pipe_path.c_str()) == 0;
    }
    r50_pipe_save_ns += uint64_t(now_ns() - t0);
    if (ok) {
      r50_pipe_dirty = false;
      ++r50_pipe_saves;
      r50_pipe_saved_B = data.size();
    }
    std::fprintf(stderr,
        "R50_PIPE_CACHE save why=%s ok=%d bytes=%zu saves=%llu save_ms=%llu\n",
        why, ok ? 1 : 0, data.size(),
        (unsigned long long)r50_pipe_saves,
        (unsigned long long)(r50_pipe_save_ns / 1000000));
  }
  void r50_pipe_cache_destroy() {
    if (!r50_pipe_cache) return;
    r50_pipe_cache_save("shutdown");
    vkDestroyPipelineCache(device, r50_pipe_cache, nullptr);
    r50_pipe_cache = VK_NULL_HANDLE;
    r50_pipe_state = 0;
  }
  void r50_pipe_cache_init() {
    r50_pipe_cache_destroy();
    if (!r50_pipe_on()) {
      std::fprintf(stderr, "R50_PIPE_CACHE state=off rollback\n");
      return;
    }
    const char* p = std::getenv("F1_R50_PIPE_CACHE_PATH");
    r50_pipe_path = p ? p : "";
    std::vector<uint8_t> data;
    const char* reject = nullptr;
    if (!r50_pipe_path.empty()) {
      if (FILE* f = std::fopen(r50_pipe_path.c_str(), "rb")) {
        std::fseek(f, 0, SEEK_END);
        const long n = std::ftell(f);
        std::fseek(f, 0, SEEK_SET);
        if (n > 0 && n <= long(64ull << 20)) {
          data.resize(size_t(n));
          if (std::fread(data.data(), 1, data.size(), f) != data.size())
            reject = "read";
        } else if (n > 0) reject = "size";
        std::fclose(f);
      }
      if (!data.empty() && !reject) {
        if (data.size() < sizeof(VkPipelineCacheHeaderVersionOne)) {
          reject = "short";
        } else {
          VkPipelineCacheHeaderVersionOne h;
          std::memcpy(&h, data.data(), sizeof(h));
          if (h.headerSize < sizeof(h) ||
              h.headerVersion != VK_PIPELINE_CACHE_HEADER_VERSION_ONE)
            reject = "header";
          else if (h.vendorID != r50_props.vendorID ||
                   h.deviceID != r50_props.deviceID ||
                   std::memcmp(h.pipelineCacheUUID,
                               r50_props.pipelineCacheUUID,
                               VK_UUID_SIZE) != 0)
            reject = "device-uuid";
        }
      }
      if (reject) data.clear();
    }
    VkPipelineCacheCreateInfo info{
        VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
    info.initialDataSize = data.size();
    info.pInitialData = data.empty() ? nullptr : data.data();
    VkResult r = vkCreatePipelineCache(device, &info, nullptr,
                                       &r50_pipe_cache);
    if (r != VK_SUCCESS && !data.empty()) {  // blob recusado: vazio
      reject = "driver";
      data.clear();
      info.initialDataSize = 0;
      info.pInitialData = nullptr;
      r = vkCreatePipelineCache(device, &info, nullptr, &r50_pipe_cache);
    }
    if (r != VK_SUCCESS) {
      r50_pipe_cache = VK_NULL_HANDLE;
      std::fprintf(stderr,
          "R50_PIPE_CACHE state=create-failed VkResult=%d (legado)\n",
          int(r));
      return;
    }
    r50_pipe_loaded_B = data.size();
    r50_pipe_state = r50_pipe_path.empty() ? 1 : (data.empty() ? 3 : 2);
    std::fprintf(stderr,
        "R50_PIPE_CACHE state=%s loaded_bytes=%zu reject=%s path_set=%d\n",
        r50_pipe_state == 1 ? "memory"
        : r50_pipe_state == 2 ? "persistent-loaded" : "persistent-cold",
        data.size(), reject ? reject : "-", r50_pipe_path.empty() ? 0 : 1);
  }
  // ---- r56 warmup: specs de pipeline persistentes + pre-compilacao
  // O VkPipelineCache persistente (r50) so paga se o driver guardar
  // blob (Mali sim, lavapipe nao: blob=32B) e mesmo assim o compile
  // acontece no 1o draw que cria cada pipeline. Aqui a spec completa
  // de cada pipeline criado (VS/PS por ucode_hash + alpha variant,
  // topologia, vertex locations, bindings do layout, blend/depth/
  // stencil/raster finais, formatos do RP, pipe_key exato do record)
  // e gravada append-only em F1_R56_PIPE_SPEC_PATH; no proximo attach
  // com F1_R56_SHADER_WARMUP=1 o warmup recria modulos de todos os
  // shaders do cache de traducao e replaya as specs com o MESMO
  // pipe_key, entao o 1o draw real acerta pipelines[] e nao paga
  // vkCreateGraphicsPipelines no loading/menu. Spec com shader fora
  // do snapshot (cache de traducao desligado/limpo) e pulada contada.
  // Rollback: sem F1_R56_SHADER_WARMUP=1 nada grava nem replaya.
  struct R56PipeSpec {
    uint64_t pipe_key = 0, vs_hash = 0, ps_hash = 0, layout_key = 0;
    uint32_t alpha_key = 0, topology = 0, restart = 0;
    uint32_t attachment_count = 1, color_format = 0, depth_format = 0;
    uint32_t desc_dyn = 0, cull_mode = 0, front_face = 0;
    uint32_t depth_test = 0, depth_write = 0, depth_compare = 0;
    uint32_t stencil_test = 0;
    VkStencilOpState stencil_front{}, stencil_back{};
    struct Blend {
      uint32_t enable = 0, src_color = 0, dst_color = 0, op_color = 0;
      uint32_t src_alpha = 0, dst_alpha = 0, op_alpha = 0, write_mask = 0;
    };
    Blend blends[4]{};
    float blend_const[4]{};
    std::vector<uint32_t> vtx_locations;
    // (binding, VkDescriptorType, stageFlags) sem o binding 0
    // (tipo do 0 vem de desc_dyn); stage exato do record (SSBO so VS)
    struct Binding { uint32_t binding, type, stages; };
    std::vector<Binding> bindings;
  };
  bool r56_specs_loaded = false, r56_spec_broken = false;
  bool r56_warmup_done = false;
  std::vector<R56PipeSpec> r56_specs;
  std::unordered_set<uint64_t> r56_known_pipes;
  std::vector<uint8_t> r56_spec_buf;
  uint64_t r56_spec_buf_n = 0, r56_specs_recorded = 0;
  uint64_t r56_warmup_modules = 0, r56_warmup_pipelines = 0;
  VulkanDrawRenderer::ShaderWarmupStats r56_last_stats;
  std::unordered_map<uint64_t, VkRenderPass> r56_dummy_rps;
  static const char* r56_spec_path() {
    static const char* p = [] {
      const char* path = std::getenv("F1_R56_PIPE_SPEC_PATH");
      return (path && *path) ? path : (const char*)nullptr;
    }();
    return p;
  }
  static bool r56_recording() {
    return shader_warmup_enabled() && r56_spec_path() != nullptr;
  }
  static uint32_t r56_fnv(const uint8_t* p, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) { h ^= p[i]; h *= 16777619u; }
    return h;
  }
  void r56_spec_flush() {
    const char* path = r56_spec_path();
    if (!path || r56_spec_broken || r56_spec_buf.empty()) return;
    bool ok = false;
    if (FILE* f = std::fopen(path, "ab")) {
      std::fseek(f, 0, SEEK_END);
      if (std::ftell(f) == 0) {
        const uint64_t magic = 0x0000363550503146ull;  // "F1PP56\0\0" LE
        const uint32_t ver = 1, res = kShaderTranslatorVersion;
        ok = std::fwrite(&magic, 8, 1, f) == 1 &&
             std::fwrite(&ver, 4, 1, f) == 1 &&
             std::fwrite(&res, 4, 1, f) == 1;
      } else ok = true;
      ok = ok && std::fwrite(r56_spec_buf.data(), 1, r56_spec_buf.size(),
                             f) == r56_spec_buf.size();
      ok = (std::fclose(f) == 0) && ok;
    }
    if (!ok) r56_spec_broken = true;
    r56_spec_buf.clear();
    r56_spec_buf_n = 0;
  }
  void r56_spec_record(const R56PipeSpec& s) {
    if (!r56_recording() || r56_spec_broken) return;
    if (!r56_known_pipes.insert(s.pipe_key).second) return;
    std::vector<uint8_t> payload;
    auto w32 = [&](uint32_t v) {
      const size_t at = payload.size(); payload.resize(at + 4);
      std::memcpy(payload.data() + at, &v, 4);
    };
    auto w64 = [&](uint64_t v) {
      const size_t at = payload.size(); payload.resize(at + 8);
      std::memcpy(payload.data() + at, &v, 8);
    };
    auto wf = [&](float v) { uint32_t b; std::memcpy(&b, &v, 4); w32(b); };
    w64(s.pipe_key); w64(s.vs_hash); w64(s.ps_hash); w64(s.layout_key);
    w32(s.alpha_key); w32(s.topology); w32(s.restart);
    w32(s.attachment_count); w32(s.color_format); w32(s.depth_format);
    w32(s.desc_dyn); w32(s.cull_mode); w32(s.front_face);
    w32(s.depth_test); w32(s.depth_write); w32(s.depth_compare);
    w32(s.stencil_test);
    for (const VkStencilOpState* st : {&s.stencil_front, &s.stencil_back}) {
      w32(uint32_t(st->failOp)); w32(uint32_t(st->passOp));
      w32(uint32_t(st->depthFailOp)); w32(uint32_t(st->compareOp));
      w32(st->compareMask); w32(st->writeMask); w32(st->reference);
    }
    for (const auto& b : s.blends) {
      w32(b.enable); w32(b.src_color); w32(b.dst_color); w32(b.op_color);
      w32(b.src_alpha); w32(b.dst_alpha); w32(b.op_alpha);
      w32(b.write_mask);
    }
    for (float v : s.blend_const) wf(v);
    w32(uint32_t(s.vtx_locations.size()));
    for (uint32_t v : s.vtx_locations) w32(v);
    w32(uint32_t(s.bindings.size()));
    for (const auto& b : s.bindings) { w32(b.binding); w32(b.type); w32(b.stages); }
    const uint32_t len = uint32_t(payload.size());
    const uint32_t cks = r56_fnv(payload.data(), payload.size());
    const size_t at = r56_spec_buf.size();
    r56_spec_buf.resize(at + 16 + payload.size());
    std::memcpy(r56_spec_buf.data() + at, &s.pipe_key, 8);
    std::memcpy(r56_spec_buf.data() + at + 8, &len, 4);
    std::memcpy(r56_spec_buf.data() + at + 12, &cks, 4);
    std::memcpy(r56_spec_buf.data() + at + 16, payload.data(),
                payload.size());
    ++r56_specs_recorded;
    if (++r56_spec_buf_n >= 16 || r56_spec_buf.size() >= (256u << 10))
      r56_spec_flush();
  }
  void r56_specs_load() {
    r56_specs_loaded = true;
    const char* path = r56_spec_path();
    if (!path) return;
    const int64_t t0 = now_ns();
    std::vector<uint8_t> data;
    if (FILE* f = std::fopen(path, "rb")) {
      std::fseek(f, 0, SEEK_END);
      const long n = std::ftell(f);
      std::fseek(f, 0, SEEK_SET);
      if (n > 0 && n <= long(16ull << 20)) {
        data.resize(size_t(n));
        if (std::fread(data.data(), 1, data.size(), f) != data.size())
          data.clear();
      }
      std::fclose(f);
    }
    size_t valid_end = 0;
    const char* reject = nullptr;
    bool invalidate = false;
    if (data.size() >= 16) {
      uint64_t magic; uint32_t ver, res;
      std::memcpy(&magic, data.data(), 8);
      std::memcpy(&ver, data.data() + 8, 4);
      std::memcpy(&res, data.data() + 12, 4);
      (void)res;  // versao do tradutor e informativa: spec e estado, o
                  // SPIR-V vem do cache de traducao (invalidado la)
      if (magic != 0x0000363550503146ull) reject = "header";
      else if (ver != 1) { reject = "spec-version"; invalidate = true; }
      else valid_end = 16;
    } else if (!data.empty()) { reject = "short"; invalidate = true; }
    size_t off = valid_end;
    while (!reject && off + 16 <= data.size() && r56_specs.size() < 4096) {
      uint64_t key; uint32_t len, cks;
      std::memcpy(&key, data.data() + off, 8);
      std::memcpy(&len, data.data() + off + 8, 4);
      std::memcpy(&cks, data.data() + off + 12, 4);
      if (len > (64u << 10) || off + 16 + len > data.size() ||
          r56_fnv(data.data() + off + 16, len) != cks)
        break;
      const uint8_t* p = data.data() + off + 16;
      const uint8_t* end = p + len;
      auto rd32 = [&](uint32_t& v) {
        if (end - p < 4) return false;
        std::memcpy(&v, p, 4); p += 4; return true;
      };
      auto rd64 = [&](uint64_t& v) {
        if (end - p < 8) return false;
        std::memcpy(&v, p, 8); p += 8; return true;
      };
      R56PipeSpec s;
      bool ok = rd64(s.pipe_key) && s.pipe_key == key && rd64(s.vs_hash) &&
                rd64(s.ps_hash) && rd64(s.layout_key) &&
                rd32(s.alpha_key) && rd32(s.topology) && rd32(s.restart) &&
                rd32(s.attachment_count) && s.attachment_count >= 1 &&
                s.attachment_count <= 4 && rd32(s.color_format) &&
                rd32(s.depth_format) && rd32(s.desc_dyn) &&
                rd32(s.cull_mode) && rd32(s.front_face) &&
                rd32(s.depth_test) && rd32(s.depth_write) &&
                rd32(s.depth_compare) && rd32(s.stencil_test);
      for (VkStencilOpState* st : {&s.stencil_front, &s.stencil_back}) {
        uint32_t v[7]{};
        for (int i = 0; ok && i < 7; ++i) ok = rd32(v[i]);
        if (!ok) break;
        st->failOp = VkStencilOp(v[0]); st->passOp = VkStencilOp(v[1]);
        st->depthFailOp = VkStencilOp(v[2]);
        st->compareOp = VkCompareOp(v[3]);
        st->compareMask = v[4]; st->writeMask = v[5]; st->reference = v[6];
      }
      for (auto& b : s.blends) {
        ok = ok && rd32(b.enable) && rd32(b.src_color) && rd32(b.dst_color) &&
             rd32(b.op_color) && rd32(b.src_alpha) && rd32(b.dst_alpha) &&
             rd32(b.op_alpha) && rd32(b.write_mask);
      }
      for (float& v : s.blend_const) {
        uint32_t bits = 0;
        ok = ok && rd32(bits);
        std::memcpy(&v, &bits, 4);
      }
      uint32_t cnt = 0;
      ok = ok && rd32(cnt) && cnt <= 64;
      for (uint32_t i = 0; ok && i < cnt; ++i) {
        uint32_t v = 0; ok = rd32(v);
        if (ok) s.vtx_locations.push_back(v);
      }
      ok = ok && rd32(cnt) && cnt <= 128;
      for (uint32_t i = 0; ok && i < cnt; ++i) {
        R56PipeSpec::Binding b{};
        ok = rd32(b.binding) && rd32(b.type) && rd32(b.stages) &&
             b.binding >= 1 && b.binding < 256;
        if (ok) s.bindings.push_back(b);
      }
      if (!ok || p != end) break;
      if (r56_known_pipes.insert(s.pipe_key).second)
        r56_specs.push_back(std::move(s));
      off += 16 + len;
      valid_end = off;
    }
    if (invalidate) {
      if (FILE* f = std::fopen(path, "wb")) std::fclose(f);
      else r56_spec_broken = true;
      valid_end = 0;
    } else if (reject) {
      r56_spec_broken = true;
    } else if (valid_end < data.size()) {
      if (FILE* f = std::fopen(path, "r+b")) {
        if (::ftruncate(::fileno(f), long(valid_end)) != 0)
          r56_spec_broken = true;
        std::fclose(f);
      } else r56_spec_broken = true;
      reject = "tail-truncated";
    }
    std::fprintf(stderr,
        "R56_PIPE_SPECS loaded=%zu bytes=%zu valid=%zu load_ms=%llu "
        "reject=%s broken=%d\n",
        r56_specs.size(), data.size(), valid_end,
        (unsigned long long)((now_ns() - t0) / 1000000),
        reject ? reject : "-", r56_spec_broken ? 1 : 0);
  }
  // Mesma chave de get_module no record (ucode_hash+stage+variante).
  bool r56_get_module(const TranslatedShader& sh, uint64_t variant_key,
                      const std::vector<uint32_t>* spirv_override,
                      VkShaderModule& mod, std::string& error) {
    const uint64_t key =
        sh.ucode_hash ^ (uint64_t(sh.stage) << 63) ^
        (variant_key * 1099511628211ull);
    auto it = modules.find(key);
    if (it != modules.end()) { mod = it->second; return true; }
    const std::vector<uint32_t>& spirv =
        spirv_override ? *spirv_override : *sh.spirv;
    VkShaderModuleCreateInfo info{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
    info.codeSize = spirv.size() * 4;
    info.pCode = spirv.data();
    if (!vk_ok(vkCreateShaderModule(device, &info, nullptr, &mod),
               "vkCreateShaderModule(warmup)", error))
      return false;
    modules[key] = mod;
    ++r49_module_miss;
    return true;
  }
  VkRenderPass r56_dummy_rp(uint32_t attachment_count, uint32_t color_format,
                            uint32_t depth_format) {
    const uint64_t key = uint64_t(color_format) |
                         (uint64_t(depth_format) << 32) |
                         (uint64_t(attachment_count) << 56);
    auto it = r56_dummy_rps.find(key);
    if (it != r56_dummy_rps.end()) return it->second;
    // Pipeline compativel = mesmos formatos/amostras/contagem; load/
    // store/layout do dummy nao afetam compatibilidade.
    VkAttachmentDescription atts[5]{};
    VkAttachmentReference color_refs[4]{};
    for (uint32_t i = 0; i < attachment_count; ++i) {
      atts[i].format = VkFormat(color_format);
      atts[i].samples = VK_SAMPLE_COUNT_1_BIT;
      atts[i].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
      atts[i].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
      atts[i].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
      atts[i].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
      atts[i].initialLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
      atts[i].finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
      color_refs[i] = {i, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    }
    VkAttachmentReference depth_ref{};
    VkSubpassDescription sub{};
    sub.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    sub.colorAttachmentCount = attachment_count;
    sub.pColorAttachments = color_refs;
    uint32_t total = attachment_count;
    if (depth_format != uint32_t(VK_FORMAT_UNDEFINED)) {
      VkAttachmentDescription& d = atts[attachment_count];
      d.format = VkFormat(depth_format);
      d.samples = VK_SAMPLE_COUNT_1_BIT;
      d.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
      d.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
      d.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
      d.stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;
      d.initialLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
      d.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
      depth_ref = {attachment_count,
                   VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL};
      sub.pDepthStencilAttachment = &depth_ref;
      ++total;
    }
    VkRenderPassCreateInfo info{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
    info.attachmentCount = total;
    info.pAttachments = atts;
    info.subpassCount = 1;
    info.pSubpasses = &sub;
    VkRenderPass rp = VK_NULL_HANDLE;
    if (vkCreateRenderPass(device, &info, nullptr, &rp) != VK_SUCCESS)
      return VK_NULL_HANDLE;
    r56_dummy_rps[key] = rp;
    return rp;
  }
  VulkanDrawRenderer::ShaderWarmupStats r56_warmup(
      const VulkanDrawRenderer::WarmupProgress& progress) {
    VulkanDrawRenderer::ShaderWarmupStats stats;
    if (r56_warmup_done) return r56_last_stats;
    if (!device) return stats;
    r56_warmup_done = true;
    const int64_t t0 = now_ns();
    uint64_t max_ms = 10000;
    if (const char* e = std::getenv("F1_R56_WARMUP_MAX_MS"))
      max_ms = std::strtoull(e, nullptr, 10);
    auto capped = [&] {
      return max_ms > 0 &&
             uint64_t(now_ns() - t0) / 1000000ull >= max_ms;
    };
    auto report = [&](const char* phase, uint64_t done, uint64_t total) {
      std::fprintf(stderr, "R56_WARMUP phase=%s done=%llu total=%llu "
                           "pct=%llu elapsed_ms=%llu\n",
                   phase, (unsigned long long)done,
                   (unsigned long long)total,
                   (unsigned long long)(total ? done * 100 / total : 100),
                   (unsigned long long)((now_ns() - t0) / 1000000));
      std::fflush(stderr);
      if (progress) progress(phase, done, total);
    };
    const std::vector<TranslatedShader> snapshot = warmup_shader_snapshot();
    std::unordered_map<uint64_t, const TranslatedShader*> by_hash_stage;
    for (const auto& sh : snapshot)
      by_hash_stage[sh.ucode_hash ^ (uint64_t(sh.stage) << 63)] = &sh;
    // Fase 1: modulos de todos os shaders conhecidos (dedup pela
    // chave do record; variante de opcoes com mesmo ucode_hash reusa
    // o 1o modulo, igual ao comportamento atual do record).
    stats.modules_total = by_hash_stage.size();
    report("modules", 0, stats.modules_total);
    uint64_t done = 0;
    for (const auto& [k, sh] : by_hash_stage) {
      (void)k;
      if (capped()) { stats.capped = true; break; }
      VkShaderModule mod = VK_NULL_HANDLE;
      std::string error;
      const size_t before = modules.size();
      if (sh->spirv && r56_get_module(*sh, 0, nullptr, mod, error) &&
          modules.size() > before)
        ++stats.modules_created;
      if (++done % 32 == 0) report("modules", done, stats.modules_total);
    }
    report("modules", done, stats.modules_total);
    r56_warmup_modules = stats.modules_created;
    // Fase 2: replay das specs de pipeline de sessoes anteriores.
    if (!r56_specs_loaded) r56_specs_load();
    stats.pipelines_total = r56_specs.size();
    report("pipelines", 0, stats.pipelines_total);
    done = 0;
    for (const R56PipeSpec& s : r56_specs) {
      ++done;
      if (done % 32 == 0) report("pipelines", done, stats.pipelines_total);
      if (capped()) { stats.capped = true; break; }
      if (pipelines.count(s.pipe_key)) continue;
      auto vs_it = by_hash_stage.find(s.vs_hash);  // stage VS=0
      auto ps_it = by_hash_stage.find(
          s.ps_hash ^ (uint64_t(ShaderStage::kPixel) << 63));
      if (vs_it == by_hash_stage.end() || ps_it == by_hash_stage.end() ||
          !vs_it->second->spirv || !ps_it->second->spirv) {
        ++stats.pipelines_skipped;
        continue;
      }
      std::string error;
      VkShaderModule vs_mod = VK_NULL_HANDLE, ps_mod = VK_NULL_HANDLE;
      std::vector<uint32_t> ps_alpha;
      const std::vector<uint32_t>* ps_override = nullptr;
      if (s.alpha_key != 0) {
        const uint64_t akey =
            s.ps_hash ^ (uint64_t(ShaderStage::kPixel) << 63) ^
            (uint64_t(s.alpha_key) * 1099511628211ull);
        if (!modules.count(akey)) {
          if (!apply_alpha_test_spirv(*ps_it->second->spirv, s.alpha_key,
                                      ps_alpha, error)) {
            ++stats.pipelines_skipped;
            continue;
          }
          ps_override = &ps_alpha;
        }
      }
      if (!r56_get_module(*vs_it->second, 0, nullptr, vs_mod, error) ||
          !r56_get_module(*ps_it->second, s.alpha_key, ps_override, ps_mod,
                          error)) {
        ++stats.pipelines_skipped;
        continue;
      }
      // Layouts nos mesmos mapas do record (reuso no 1o draw real).
      const bool desc_dyn = s.desc_dyn != 0;
      auto& set_layout_map = desc_dyn ? set_layouts_dyn : set_layouts;
      VkDescriptorSetLayout set_layout = VK_NULL_HANDLE;
      auto slit = set_layout_map.find(s.layout_key);
      if (slit != set_layout_map.end()) {
        set_layout = slit->second;
      } else {
        std::vector<VkDescriptorSetLayoutBinding> bindings;
        bindings.push_back(
            {0,
             desc_dyn ? VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC
                      : VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
             1, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
             nullptr});
        for (const auto& b : s.bindings)
          bindings.push_back({b.binding, VkDescriptorType(b.type), 1,
                              VkShaderStageFlags(b.stages), nullptr});
        VkDescriptorSetLayoutCreateInfo info{
            VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        info.bindingCount = uint32_t(bindings.size());
        info.pBindings = bindings.data();
        if (vkCreateDescriptorSetLayout(device, &info, nullptr,
                                        &set_layout) != VK_SUCCESS) {
          ++stats.pipelines_skipped;
          continue;
        }
        set_layout_map[s.layout_key] = set_layout;
        ++r49_layout_miss;
      }
      auto& pipe_layout_map = desc_dyn ? layouts_dyn : layouts;
      VkPipelineLayout pipe_layout = VK_NULL_HANDLE;
      auto plit = pipe_layout_map.find(s.layout_key);
      if (plit != pipe_layout_map.end()) {
        pipe_layout = plit->second;
      } else {
        VkPushConstantRange pc_range{VK_SHADER_STAGE_FRAGMENT_BIT, 0, 4};
        VkPipelineLayoutCreateInfo info{
            VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        info.setLayoutCount = 1;
        info.pSetLayouts = &set_layout;
        info.pushConstantRangeCount = 1;
        info.pPushConstantRanges = &pc_range;
        if (vkCreatePipelineLayout(device, &info, nullptr, &pipe_layout) !=
            VK_SUCCESS) {
          ++stats.pipelines_skipped;
          continue;
        }
        pipe_layout_map[s.layout_key] = pipe_layout;
      }
      VkRenderPass rp =
          r56_dummy_rp(s.attachment_count, s.color_format, s.depth_format);
      if (!rp) { ++stats.pipelines_skipped; continue; }
      VkPipelineShaderStageCreateInfo stages[2]{};
      stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
      stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
      stages[0].module = vs_mod;
      stages[0].pName = "main";
      stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
      stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
      stages[1].module = ps_mod;
      stages[1].pName = "main";
      std::vector<VkVertexInputBindingDescription> vb;
      std::vector<VkVertexInputAttributeDescription> va;
      for (uint32_t loc : s.vtx_locations) {
        vb.push_back({loc, 16, VK_VERTEX_INPUT_RATE_VERTEX});
        va.push_back({loc, loc, VK_FORMAT_R32G32B32A32_SFLOAT, 0});
      }
      VkPipelineVertexInputStateCreateInfo vi{
          VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
      vi.vertexBindingDescriptionCount = uint32_t(vb.size());
      vi.pVertexBindingDescriptions = vb.data();
      vi.vertexAttributeDescriptionCount = uint32_t(va.size());
      vi.pVertexAttributeDescriptions = va.data();
      VkPipelineInputAssemblyStateCreateInfo ia{
          VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
      ia.topology = VkPrimitiveTopology(s.topology);
      ia.primitiveRestartEnable = s.restart ? VK_TRUE : VK_FALSE;
      VkPipelineViewportStateCreateInfo vp{
          VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
      vp.viewportCount = 1;
      vp.scissorCount = 1;
      VkPipelineRasterizationStateCreateInfo rs{
          VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
      rs.polygonMode = VK_POLYGON_MODE_FILL;
      rs.cullMode = VkCullModeFlags(s.cull_mode);
      rs.frontFace = VkFrontFace(s.front_face);
      rs.lineWidth = 1.0f;
      VkPipelineMultisampleStateCreateInfo ms{
          VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
      ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
      VkPipelineDepthStencilStateCreateInfo ds{
          VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
      ds.depthTestEnable = s.depth_test ? VK_TRUE : VK_FALSE;
      ds.depthWriteEnable = s.depth_write ? VK_TRUE : VK_FALSE;
      ds.depthCompareOp = VkCompareOp(s.depth_compare);
      ds.stencilTestEnable = s.stencil_test ? VK_TRUE : VK_FALSE;
      ds.front = s.stencil_front;
      ds.back = s.stencil_back;
      std::array<VkPipelineColorBlendAttachmentState, 4> blend_atts{};
      for (uint32_t i = 0; i < s.attachment_count; ++i) {
        const auto& b = s.blends[i];
        VkPipelineColorBlendAttachmentState& att = blend_atts[i];
        att.blendEnable = b.enable ? VK_TRUE : VK_FALSE;
        att.srcColorBlendFactor = VkBlendFactor(b.src_color);
        att.dstColorBlendFactor = VkBlendFactor(b.dst_color);
        att.colorBlendOp = VkBlendOp(b.op_color);
        att.srcAlphaBlendFactor = VkBlendFactor(b.src_alpha);
        att.dstAlphaBlendFactor = VkBlendFactor(b.dst_alpha);
        att.alphaBlendOp = VkBlendOp(b.op_alpha);
        att.colorWriteMask = VkColorComponentFlags(b.write_mask);
      }
      VkPipelineColorBlendStateCreateInfo cb{
          VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
      cb.attachmentCount = s.attachment_count;
      cb.pAttachments = blend_atts.data();
      std::memcpy(cb.blendConstants, s.blend_const, 16);
      VkDynamicState dyn[2] = {VK_DYNAMIC_STATE_VIEWPORT,
                               VK_DYNAMIC_STATE_SCISSOR};
      VkPipelineDynamicStateCreateInfo dyn_info{
          VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
      dyn_info.dynamicStateCount = 2;
      dyn_info.pDynamicStates = dyn;
      VkGraphicsPipelineCreateInfo info{
          VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
      info.stageCount = 2;
      info.pStages = stages;
      info.pVertexInputState = &vi;
      info.pInputAssemblyState = &ia;
      info.pViewportState = &vp;
      info.pRasterizationState = &rs;
      info.pMultisampleState = &ms;
      info.pDepthStencilState = &ds;
      info.pColorBlendState = &cb;
      info.pDynamicState = &dyn_info;
      info.layout = pipe_layout;
      info.renderPass = rp;
      info.subpass = 0;
      VkPipeline pipeline = VK_NULL_HANDLE;
      if (vkCreateGraphicsPipelines(device, r50_pipe_cache, 1, &info,
                                    nullptr, &pipeline) != VK_SUCCESS) {
        ++stats.pipelines_skipped;
        continue;
      }
      pipelines[s.pipe_key] = pipeline;
      ++stats.pipelines_created;
      r50_pipe_dirty = true;
    }
    report("pipelines", done, stats.pipelines_total);
    r56_warmup_pipelines = stats.pipelines_created;
    stats.ms = uint64_t(now_ns() - t0) / 1000000ull;
    std::fprintf(stderr,
        "R56_WARMUP phase=done modules=%llu/%llu pipelines=%llu/%llu "
        "skipped=%llu capped=%d warmup_ms=%llu max_ms=%llu\n",
        (unsigned long long)stats.modules_created,
        (unsigned long long)stats.modules_total,
        (unsigned long long)stats.pipelines_created,
        (unsigned long long)stats.pipelines_total,
        (unsigned long long)stats.pipelines_skipped,
        stats.capped ? 1 : 0, (unsigned long long)stats.ms,
        (unsigned long long)max_ms);
    std::fflush(stderr);
    r56_last_stats = stats;
    return stats;
  }

  static int64_t now_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::steady_clock::now().time_since_epoch()).count();
  }
  // Rodada35 RP merge: render pass aberto por command buffer.
  // Rodada43 frente B: mapa por cmd — o primario (draw inline) e o
  // secundario do pipeline de record podem ter RP aberto ao mesmo
  // tempo; um unico slot sobrescreveria o estado do outro.
  struct OpenRp {
    VkRenderPass pass = VK_NULL_HANDLE;
    VkFramebuffer fb = VK_NULL_HANDLE;
    VkExtent2D extent{};
  };
  std::unordered_map<VkCommandBuffer, OpenRp> open_rps;
  uint64_t rp_merged = 0, rp_begun = 0;
  static bool rp_merge_on() {
    static const bool on = [] {
      // Rodada38: default ON (plateau fechado r37 + restore; A/B VM
      // nodump90 steady swap t55-85: merge 47/46 vs sem 36, seq
      // 332/323 vs 317; plateau intermitente ocorre com e sem merge).
      // Begin/end RP por draw = tile flush TBDR no G57 + custo
      // lavapipe. F1_R35_RP_MERGE=0 = legado.
      const char* e = std::getenv("F1_R35_RP_MERGE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  void end_open_rp(VkCommandBuffer cmd) {
    auto it = open_rps.find(cmd);
    if (it != open_rps.end()) {
      vkCmdEndRenderPass(cmd);
      open_rps.erase(it);
    }
  }
  uint64_t vk_tex_hit = 0, vk_tex_admit = 0, vk_tex_bypass = 0,
           vk_tex_evict = 0, vk_tex_log_n = 0;
  // Rodada45 frente B (textura record): censo r44int-def90/r44c-v3on90
  // mostrou o cache VK travado no cap de 64 entradas (71-76MB de
  // 128MB): admit/evict congelam (96/32) porque o working set
  // (~108 conteudos decodificados no backend, 90 entradas/189MB)
  // excede 64 e todas as entradas foram usadas ha <1024 draws, entao
  // tex_cache_make_room retorna false p/ sempre e ~10% dos fetches
  // (bypass ~600/6000) re-upam a textura inteira a cada draw
  // (tex_ms delta ~276-370us/draw na transicao). Bytes nao eram o
  // teto; entradas eram. Default 192 entradas mantendo o teto de
  // 128MB (memoria device nao sobe alem do ja admitido).
  // Rollback: F1_R45_VK_TEX_ENTRIES=64 (legado r44).
  // F1_R45_VK_TEX_MB ajusta o teto de bytes (default 128 legado).
  static size_t vk_tex_max_entries() {
    static const size_t v = [] {
      const char* e = std::getenv("F1_R45_VK_TEX_ENTRIES");
      long n = e ? std::atol(e) : 192;
      if (n < 8) n = 8;
      if (n > 1024) n = 1024;
      return size_t(n);
    }();
    return v;
  }
  static uint64_t vk_tex_max_bytes() {
    static const uint64_t v = [] {
      const char* e = std::getenv("F1_R45_VK_TEX_MB");
      long n = e ? std::atol(e) : 128;
      if (n < 16) n = 16;
      if (n > 1024) n = 1024;
      return uint64_t(n) << 20;
    }();
    return v;
  }
  // F1_R45_TEX_ADMIT1=1: admite ja na 1a aparicao se couber SEM
  // evictar (sem waitIdle); default OFF (admissao 2a legada protege
  // contra frame de video YUV poluindo o cache). A/B decide.
  static bool r45_admit1() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R45_TEX_ADMIT1");
      return e && std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  // Censo por caminho do tex_ms (F1_DIAG_TIMING imprime a cada 6000
  // fetches; contadores sempre, timing so com diag).
  enum TexPath : int {
    kTexAlias = 0, kTexStashUp, kTexStashReuse, kTexVkHit, kTexUpAdmit,
    kTexUpBypassFirst, kTexUpBypassRoom, kTexUpNoKey, kTexOther,
    kTexPathN
  };
  uint64_t r45_tex_total = 0;
  uint64_t r45_tex_n[kTexPathN]{};
  uint64_t r45_tex_ns[kTexPathN]{};
  uint64_t r45_tex_bytes[kTexPathN]{};
  uint64_t r45_bypass_repeat = 0, r45_room_fail_entries = 0,
           r45_room_fail_bytes = 0, r45_room_waits = 0,
           r45_last_room_fail = 0;  // 1=entradas 2=bytes (tudo recente)
  std::unordered_map<uint64_t, uint64_t> r45_bypass_distinct;
  std::unordered_map<uint64_t, uint64_t> r45_content_distinct;
  void r45_tex_maybe_log() {
    if (!diag_timing() || r45_tex_total % 6000 != 0) return;
    auto ms = [&](int i) {
      return (unsigned long long)(r45_tex_ns[i] / 1000000);
    };
    auto mb = [&](int i) {
      return (unsigned long long)(r45_tex_bytes[i] >> 20);
    };
    std::fprintf(stderr,
        "R45_TEX_CENSUS total=%llu alias=%llu/%llums stash_up=%llu/%lluMB/"
        "%llums stash_reuse=%llu/%llums vk_hit=%llu/%llums "
        "admit=%llu/%lluMB/%llums byp_first=%llu/%lluMB/%llums "
        "byp_room=%llu/%lluMB/%llums repeat=%llu distinct_byp=%zu "
        "distinct_content=%zu nokey=%llu/%lluMB/%llums other=%llu/%llums "
        "room_fail_e=%llu room_fail_b=%llu waits=%llu entries=%zu "
        "cacheMB=%llu caps=%zu/%lluMB\n",
        (unsigned long long)r45_tex_total,
        (unsigned long long)r45_tex_n[kTexAlias], ms(kTexAlias),
        (unsigned long long)r45_tex_n[kTexStashUp], mb(kTexStashUp),
        ms(kTexStashUp),
        (unsigned long long)r45_tex_n[kTexStashReuse], ms(kTexStashReuse),
        (unsigned long long)r45_tex_n[kTexVkHit], ms(kTexVkHit),
        (unsigned long long)r45_tex_n[kTexUpAdmit], mb(kTexUpAdmit),
        ms(kTexUpAdmit),
        (unsigned long long)r45_tex_n[kTexUpBypassFirst],
        mb(kTexUpBypassFirst), ms(kTexUpBypassFirst),
        (unsigned long long)r45_tex_n[kTexUpBypassRoom],
        mb(kTexUpBypassRoom), ms(kTexUpBypassRoom),
        (unsigned long long)r45_bypass_repeat, r45_bypass_distinct.size(),
        r45_content_distinct.size(),
        (unsigned long long)r45_tex_n[kTexUpNoKey], mb(kTexUpNoKey),
        ms(kTexUpNoKey),
        (unsigned long long)r45_tex_n[kTexOther], ms(kTexOther),
        (unsigned long long)r45_room_fail_entries,
        (unsigned long long)r45_room_fail_bytes,
        (unsigned long long)r45_room_waits, tex_cache.size(),
        (unsigned long long)(tex_cache_bytes >> 20), vk_tex_max_entries(),
        (unsigned long long)(vk_tex_max_bytes() >> 20));
  }
  static bool tex_cache_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_TEX_CACHE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  void destroy_tex_cache() {
    if (!device) return;
    for (auto& [k, v] : tex_cache) {
      if (v.sampler && !v.sampler_cached)
        vkDestroySampler(device, v.sampler, nullptr);
      if (v.view) vkDestroyImageView(device, v.view, nullptr);
      if (v.image) vkDestroyImage(device, v.image, nullptr);
      if (v.memory) vkFreeMemory(device, v.memory, nullptr);
    }
    tex_cache.clear();
    tex_seen.clear();
    tex_cache_bytes = 0;
  }
  // Rodada31 frente A: alias resolve->textura. Imagem propria por
  // dest (extent do resolve), copia RT->alias gravada no record do
  // 1o draw que amostra a geracao; view/sampler cacheados por
  // (dest, swizzle composto, filtros/clamp). Layout da alias:
  // UNDEFINED -> TRANSFER_DST -> SHADER_READ (fica em SHADER_READ
  // entre geracoes; a copia seguinte parte dele).
  struct HostAlias {
    VkImage src = VK_NULL_HANDLE;
    int32_t src_x = 0, src_y = 0;
    uint32_t width = 0, height = 0;
    VkFormat format = VK_FORMAT_UNDEFINED;
    VkImage image = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    bool pending_copy = false;
    bool ever_copied = false;
  };
  std::unordered_map<uint32_t, HostAlias> host_aliases;
  struct AliasViewSampler { VkImageView view; VkSampler sampler; };
  std::map<uint64_t, AliasViewSampler> alias_views;
  uint64_t alias_copies = 0, alias_samples = 0;
  // Rodada33 frente B: imagem persistente por dest de resolve (stash).
  // Re-upload CPU->imagem so quando a geracao do stash muda; samples da
  // mesma geracao reusam view/sampler sem upload nem alloc. Seguranca
  // vs alias: a geracao so muda no sink_resolve, que flush+drena o
  // batch antes do readback — nenhum batch em voo amostra a imagem
  // quando o re-upload e gravado. LRU cap entradas/bytes
  // (F1_R32B_STASH_ENTRIES/MB, mesmos do stash CPU) com guarda de
  // idade + waitIdle igual ao cache de textura r19.
  struct StashImage {
    VkImage image = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    uint32_t width = 0, height = 0;
    VkFormat format = VK_FORMAT_R8G8B8A8_UNORM;  // r48: BGRA se rb_swapped
    uint64_t uploaded_generation = 0;
    bool ever_uploaded = false;
    uint64_t bytes = 0;
    uint64_t last_used_draw = 0;
    std::map<uint64_t, AliasViewSampler> views;
  };
  std::unordered_map<uint32_t, StashImage> stash_images;
  uint64_t stash_image_bytes = 0;
  uint64_t stash_uploads = 0, stash_reuse = 0, stash_evict = 0,
           stash_recreate = 0;
  static size_t stash_max_entries() {
    static const size_t v = [] {
      const char* e = std::getenv("F1_R32B_STASH_ENTRIES");
      const long n = e ? std::atol(e) : 256;
      return size_t(n < 1 ? 1 : n);
    }();
    return v;
  }
  static uint64_t stash_max_bytes() {
    static const uint64_t v = [] {
      const char* e = std::getenv("F1_R32B_STASH_MB");
      const long n = e ? std::atol(e) : 64;
      return uint64_t(n < 4 ? 4 : n) << 20;
    }();
    return v;
  }
  void destroy_stash_image(StashImage& e) {
    for (auto& [k, v] : e.views) {
      if (v.sampler) vkDestroySampler(device, v.sampler, nullptr);
      if (v.view) vkDestroyImageView(device, v.view, nullptr);
    }
    e.views.clear();
    if (e.image) vkDestroyImage(device, e.image, nullptr);
    if (e.memory) vkFreeMemory(device, e.memory, nullptr);
    e.image = VK_NULL_HANDLE;
    e.memory = VK_NULL_HANDLE;
    e.ever_uploaded = false;
    e.uploaded_generation = 0;
  }
  void destroy_stash_images() {
    if (!device) return;
    for (auto& [k, e] : stash_images) destroy_stash_image(e);
    stash_images.clear();
    stash_image_bytes = 0;
  }
  bool stash_make_room(uint64_t incoming, uint32_t keep_dest) {
    bool waited = false;
    while (stash_images.size() >= stash_max_entries() ||
           stash_image_bytes + incoming > stash_max_bytes()) {
      auto lru = stash_images.end();
      for (auto it = stash_images.begin(); it != stash_images.end(); ++it) {
        if (it->first == keep_dest) continue;
        if (it->second.last_used_draw + 1024 >= draw_counter) continue;
        if (lru == stash_images.end() ||
            it->second.last_used_draw < lru->second.last_used_draw)
          lru = it;
      }
      if (lru == stash_images.end()) return false;
      if (!waited) { vkDeviceWaitIdle(device); waited = true; }
      {  // r55: so sets com view/sampler desta entrada do stash
        uint64_t dead[64];
        size_t dn = 0;
        for (auto& [vk, v] : lru->second.views) {
          if (dn + 2 <= 64) {
            dead[dn++] = uint64_t(v.view);
            dead[dn++] = uint64_t(v.sampler);
          }
        }
        if (dn < lru->second.views.size() * 2)
          desc_cache_invalidate();
        else
          desc_cache_invalidate_handles(dead, dn, true);
      }
      stash_image_bytes -= lru->second.bytes;
      destroy_stash_image(lru->second);
      stash_images.erase(lru);
      ++stash_evict;
    }
    return true;
  }
  void destroy_host_aliases() {
    if (!device) return;
    for (auto& [k, v] : alias_views) {
      if (v.sampler) vkDestroySampler(device, v.sampler, nullptr);
      if (v.view) vkDestroyImageView(device, v.view, nullptr);
    }
    alias_views.clear();
    for (auto& [k, a] : host_aliases) {
      if (a.image) vkDestroyImage(device, a.image, nullptr);
      if (a.memory) vkFreeMemory(device, a.memory, nullptr);
    }
    host_aliases.clear();
  }
  // true se há espaço (evictando LRU velho se preciso) p/ admitir.
  bool tex_cache_make_room(uint64_t incoming_bytes) {
    bool waited = false;
    while (tex_cache.size() >= vk_tex_max_entries() ||
           tex_cache_bytes + incoming_bytes > vk_tex_max_bytes()) {
      auto lru = tex_cache.end();
      for (auto it = tex_cache.begin(); it != tex_cache.end(); ++it) {
        if (it->second.last_used_draw + 1024 >= draw_counter) continue;
        if (lru == tex_cache.end() ||
            it->second.last_used_draw < lru->second.last_used_draw)
          lru = it;
      }
      if (lru == tex_cache.end()) {  // tudo recente: bypass
        r45_last_room_fail =
            tex_cache.size() >= vk_tex_max_entries() ? 1 : 2;
        return false;
      }
      if (!waited) {
        vkDeviceWaitIdle(device);
        waited = true;
        ++r45_room_waits;
      }
      // r56b: sampler cacheado e compartilhado e sobrevive ao
      // evict; invalidar por ele apagaria sets de outras texturas
      // (seguro, mas inutil) -- invalida so pela view.
      if (lru->second.sampler_cached)
        desc_cache_invalidate_handles({uint64_t(lru->second.view)},
                                      true);
      else
        desc_cache_invalidate_handles(
            {uint64_t(lru->second.view), uint64_t(lru->second.sampler)},
            true);  // r55 (era clear total r41)
      if (lru->second.sampler && !lru->second.sampler_cached)
        vkDestroySampler(device, lru->second.sampler, nullptr);
      if (lru->second.view) vkDestroyImageView(device, lru->second.view, nullptr);
      if (lru->second.image) vkDestroyImage(device, lru->second.image, nullptr);
      if (lru->second.memory) vkFreeMemory(device, lru->second.memory, nullptr);
      tex_cache_bytes -= lru->second.bytes;
      tex_cache.erase(lru);
      ++vk_tex_evict;
    }
    return true;
  }
  // Rodada36: VkBuffer persistente por chave de conteudo SSBO do
  // backend. Hit pula o memcpy do buffer inteiro (360KB vf93) p/ o
  // scratch a cada draw. Criacao escreve 1x via mapped host-coherent
  // antes de qualquer uso GPU; eviction LRU so sem uso ha >1024
  // draws + waitIdle (mesma guarda do cache de textura).
  // F1_R36_SSBO=0 desliga junto com o cache do backend.
  struct CachedSsbo {
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    uint64_t bytes = 0;
    uint64_t last_used_draw = 0;
  };
  std::unordered_map<uint64_t, CachedSsbo> ssbo_cache;
  uint64_t ssbo_cache_bytes = 0;
  uint64_t vk_ssbo_hit = 0, vk_ssbo_admit = 0, vk_ssbo_evict = 0;
  static bool ssbo_cache_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R36_SSBO");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  void destroy_ssbo_cache() {
    if (!device) return;
    for (auto& [k, v] : ssbo_cache) {
      if (v.buffer) vkDestroyBuffer(device, v.buffer, nullptr);
      if (v.memory) vkFreeMemory(device, v.memory, nullptr);
    }
    ssbo_cache.clear();
    ssbo_cache_bytes = 0;
  }
  // Retorna buffer persistente ou VK_NULL_HANDLE (fallback scratch).
  VkBuffer ssbo_cache_get(uint64_t key, const void* data,
                          VkDeviceSize size, std::string& error) {
    const int64_t r56_t0 = diag_timing() ? now_ns() : 0;
    auto it = ssbo_cache.find(key);
    if (it != ssbo_cache.end()) {
      it->second.last_used_draw = draw_counter;
      ++vk_ssbo_hit;
      if (r56_t0) r56_ssbo_hit_ns += uint64_t(now_ns() - r56_t0);
      return it->second.buffer;
    }
    struct R56AdmitGuard {
      Impl& im; int64_t t0;
      ~R56AdmitGuard() {
        if (t0) im.r56_ssbo_admit_ns += uint64_t(now_ns() - t0);
      }
    } r56_admit_guard{*this, r56_t0};
    if (size > (64ull << 20)) return VK_NULL_HANDLE;
    // r49b: cap de entradas 32 estrangulava o cache (working set
    // ~104 content_keys, 2MB usados de 64MB; copy_repeat 12k/6k draws,
    // mesmo padrao do tex r45 64->192). Default 256, teto de bytes
    // inalterado; F1_R49_VK_SSBO_ENTRIES=32 = rollback legado.
    static const size_t r49_ssbo_entries = [] {
      const char* e = std::getenv("F1_R49_VK_SSBO_ENTRIES");
      long v = e ? std::atol(e) : 256;
      if (v < 1) v = 1;
      if (v > 4096) v = 4096;
      return size_t(v);
    }();
    while (ssbo_cache.size() >= r49_ssbo_entries ||
           ssbo_cache_bytes + size > (64ull << 20)) {
      auto lru = ssbo_cache.end();
      for (auto i = ssbo_cache.begin(); i != ssbo_cache.end(); ++i) {
        if (i->second.last_used_draw + 1024 >= draw_counter) continue;
        if (lru == ssbo_cache.end() ||
            i->second.last_used_draw < lru->second.last_used_draw)
          lru = i;
      }
      if (lru == ssbo_cache.end()) return VK_NULL_HANDLE;
      vkDeviceWaitIdle(device);
      desc_cache_invalidate_handles({uint64_t(lru->second.buffer)},
                                    true);  // r55
      vkDestroyBuffer(device, lru->second.buffer, nullptr);
      vkFreeMemory(device, lru->second.memory, nullptr);
      ssbo_cache_bytes -= lru->second.bytes;
      ssbo_cache.erase(lru);
      ++vk_ssbo_evict;
    }
    VkBufferCreateInfo info{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    info.size = std::max<VkDeviceSize>(size, 16);
    info.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    VkBuffer buffer = VK_NULL_HANDLE;
    if (!vk_ok(vkCreateBuffer(device, &info, nullptr, &buffer),
               "vkCreateBuffer(ssbo-cache)", error))
      return VK_NULL_HANDLE;
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(device, buffer, &req);
    const uint32_t type = find_memory(
        req.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
            VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    VkDeviceMemory memory = VK_NULL_HANDLE;
    bool ok = type != UINT32_MAX;
    if (ok) {
      VkMemoryAllocateInfo alloc{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
      alloc.allocationSize = req.size;
      alloc.memoryTypeIndex = type;
      ok = vk_ok(vkAllocateMemory(device, &alloc, nullptr, &memory),
                 "vkAllocateMemory(ssbo-cache)", error);
    }
    if (ok)
      ok = vk_ok(vkBindBufferMemory(device, buffer, memory, 0),
                 "vkBindBufferMemory(ssbo-cache)", error);
    if (ok && data && size) {
      void* mapped = nullptr;
      ok = vk_ok(vkMapMemory(device, memory, 0, size, 0, &mapped),
                 "vkMapMemory(ssbo-cache)", error);
      if (ok) {
        std::memcpy(mapped, data, size_t(size));
        vkUnmapMemory(device, memory);
      }
    }
    if (!ok) {
      if (buffer) vkDestroyBuffer(device, buffer, nullptr);
      if (memory) vkFreeMemory(device, memory, nullptr);
      error.clear();  // fallback scratch decide
      return VK_NULL_HANDLE;
    }
    CachedSsbo entry;
    entry.buffer = buffer;
    entry.memory = memory;
    entry.bytes = size;
    entry.last_used_draw = draw_counter;
    ssbo_cache.emplace(key, entry);
    ssbo_cache_bytes += size;
    ++vk_ssbo_admit;
    if ((vk_ssbo_hit + vk_ssbo_admit) % 6000 == 0)
      std::fprintf(stderr,
          "R36_VK_SSBO hit=%llu admit=%llu evict=%llu entries=%zu "
          "MB=%llu\n",
          (unsigned long long)vk_ssbo_hit,
          (unsigned long long)vk_ssbo_admit,
          (unsigned long long)vk_ssbo_evict, ssbo_cache.size(),
          (unsigned long long)(ssbo_cache_bytes >> 20));
    return buffer;
  }
  // Rodada50 frente A: buffer persistente por endereco p/ SSBO lazy
  // (F1_R50_SSBO_LAZY_PERSIST=0 = legado scratch por draw).
  // r49: lazy 615ms/2000 usos/681MB, distinct=103, repeat=1897,
  // bypass_ssbo=1981 (~todo uso lazy quebrava o desc cache) +
  // 681MB atravessando o cursor do scratch. Conteudo e volatil:
  // a copia guest->buffer continua por uso (nao e cache de
  // conteudo); o ganho e handle estavel (desc hit), zero suballoc
  // e, sem endian, leitura direta no mapped (1 copia).
  // Seguranca (snapshot por draw + GPU em voo): entrada por
  // (chave addr/size/endian, slot de scratch) e so 1 atualizacao
  // por epoch do slot. Epoch avanca em scratch_reset_slot, que o
  // chamador so faz pos-fence do slot (batch) ou no inicio do
  // record sem batch (contrato submit+wait) — mesma premissa do
  // reuso do cursor do scratch. Repeticao da mesma chave no
  // mesmo epoch (conteudo pode ter mudado entre draws do batch)
  // cai p/ scratch, preservando o snapshot. Admissao na 2a
  // ocorrencia da chave; cap 512 entradas / F1_R50_SSBO_LAZY_MB
  // (default 64) com evict LRU idade>1024 draws + waitIdle +
  // desc_invalidate (mesma guarda do cache SSBO r36).
  static bool r50_lazy_persist() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R50_SSBO_LAZY_PERSIST");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  // Rodada54 frente B (record ssbo_lazy copy restante/desc).
  // Censo r53int @36k: ssbo_lazy 537ms/1851/630MB (maior item do
  // record fora tex_upload/pipecreate one-off), desc_write 111ms
  // (miss 5966 + bypass 211; hit 29823), desc_key 28ms.
  // Lazy legado: guest->staging 256KB + swap RMW no staging +
  // memcpy staging->mapped = 3 passadas. Fused: guest->staging
  // (chunk env, default 256KB) + swap-copy 4-wide staging->mapped
  // (write-only sequencial, sem RMW no mapped WC do Mali nem
  // passada extra no staging). Microbench VM 340KB: cur 2,7GB/s
  // vs fused4/32KB 3,4GB/s. kNone: reader direto no dst tambem
  // no fallback scratch (era 2 copias). Rollback =0 cada.
  static bool r54_lazy_fused() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R54_LAZY_FUSED");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r54_desc_memo() {
    // r54int: medido neutro na frente B -> opt-in (F1_R54_DESC_MEMO=1),
    // nao default ON sem A/B limpo.
    static const bool on = [] {
      const char* e = std::getenv("F1_R54_DESC_MEMO");
      return e && std::strcmp(e, "1") == 0;
    }();
    return on;
  }
  // Rodada55 frente B (desc miss/inval): censo r55 @24k draws
  // hit20716 miss3090 inval39 entries40 -- cada evict (tex17+ssbo24)
  // limpava o cache inteiro e os sets alocados nunca voltavam ao pool
  // (cap 1024; lavapipe mascara, Mali esgotaria -> bypass permanente).
  // Seletivo: apaga so entradas cuja chave contem um handle que morre
  // (todos os handles referenciados estao na chave por construcao;
  // colisao com palavra de tamanho/binding so apaga a mais, nunca a
  // menos) e recicla o set p/ miss do mesmo layout_key. Set apagado
  // sem GPU drenada (retired) vai p/ quarentena e so recicla apos um
  // inval drenado (waitIdle). Rollback F1_R55_DESC_SELECTIVE=0.
  static bool r55_desc_selective() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R55_DESC_SELECTIVE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r54_ssbo_smallmap() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R54_SSBO_SMALLMAP");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  uint64_t r54_fused_n = 0, r54_fused_B = 0, r54_none_direct_n = 0,
           r54_desc_memo_hit = 0, r54_desc_memo_miss = 0,
           r54_ssbo_dedup_hit = 0;
  // Rodada56 frente B (record ssbo/tex upload restante). Censo
  // r55int steady/6k draws: lazy 18ms/144 usos/49MB (2 passadas:
  // reader guest->staging + swap-copy staging->mapped), tex_upload
  // 516ms one-off flat pos-18k (221 uploads admit+byp_first),
  // ssbo_cache flat pos-burst de evict. Borrow: swap-copy direto
  // guest->mapped (1 passada, write-only no mapped WC do Mali,
  // leitura guest 1x). Rollback F1_R56_LAZY_BORROW=0 = staging
  // legado exato. Tex fast: sampler cacheado por parametros (handle
  // estavel ajuda desc hit; evict nao destroi sampler cacheado) +
  // view unica com swizzle no make_image (sem create/destroy de
  // view identidade). Rollback F1_R56_TEX_FAST=0 = legado.
  static bool r56_lazy_borrow() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R56_LAZY_BORROW");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r56_tex_fast() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R56_TEX_FAST");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  GuestBorrowReader ssbo_borrow;
  uint64_t r56_borrow_n = 0, r56_borrow_B = 0, r56_borrow_fb = 0,
           r56_borrow_gen_stale = 0, r56_lazy_reader_ns = 0,
           r56_lazy_swap_ns = 0, r56_tex_make_ns = 0,
           r56_tex_stage_ns = 0, r56_tex_record_ns = 0,
           r56_tex_sampler_ns = 0, r56_sampler_hit = 0,
           r56_sampler_miss = 0, r56_ssbo_hit_ns = 0,
           r56_ssbo_admit_ns = 0;
  std::unordered_map<uint64_t, VkSampler> r56_sampler_cache;
  void destroy_r56_samplers() {
    if (!device) return;
    for (auto& [k, v] : r56_sampler_cache)
      if (v) vkDestroySampler(device, v, nullptr);
    r56_sampler_cache.clear();
  }
  // Swap-copy fundido staging->dst, 4x uint64 por iteracao (ILP;
  // semantica identica a r50_swap_dwords + memcpy). dst e
  // write-only sequencial: seguro em mapped WC/uncached.
  static void r54_swap_copy(uint32_t* d, const uint32_t* s, uint32_t n,
                            Endian e) {
    auto sw = [e](uint64_t v) -> uint64_t {
      if (e == Endian::k8in16)
        return ((v & 0x00FF00FF00FF00FFull) << 8) |
               ((v & 0xFF00FF00FF00FF00ull) >> 8);
      if (e == Endian::k8in32)
        return ((v & 0x000000FF000000FFull) << 24) |
               ((v & 0x0000FF000000FF00ull) << 8) |
               ((v >> 8) & 0x0000FF000000FF00ull) |
               ((v >> 24) & 0x000000FF000000FFull);
      return ((v & 0x0000FFFF0000FFFFull) << 16) |
             ((v >> 16) & 0x0000FFFF0000FFFFull);  // k16in32
    };
    uint32_t i = 0;
    for (; i + 8 <= n; i += 8) {
      uint64_t a, b, c, f;
      std::memcpy(&a, s + i, 8); std::memcpy(&b, s + i + 2, 8);
      std::memcpy(&c, s + i + 4, 8); std::memcpy(&f, s + i + 6, 8);
      a = sw(a); b = sw(b); c = sw(c); f = sw(f);
      std::memcpy(d + i, &a, 8); std::memcpy(d + i + 2, &b, 8);
      std::memcpy(d + i + 4, &c, 8); std::memcpy(d + i + 6, &f, 8);
    }
    for (; i + 2 <= n; i += 2) {
      uint64_t v; std::memcpy(&v, s + i, 8); v = sw(v);
      std::memcpy(d + i, &v, 8);
    }
    if (i < n) d[i] = gpu_swap32(s[i], e);
  }
  static bool r50_swap_fast() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R50_SSBO_SWAP_FAST");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  // Swap endian 2 dwords/iteracao SWAR, switch fora do loop. O
  // legado chamava gpu_swap32 (outra TU, sem LTO) por dword:
  // 170M calls/90s no caminho lazy. Semantica identica a
  // gpu_swap32 (state.cpp) p/ os 3 modos + none.
  static void r50_swap_dwords(uint32_t* d, uint32_t n, Endian e) {
    uint32_t i = 0;
    if (e == Endian::k8in16) {
      for (; i + 2 <= n; i += 2) {
        uint64_t v; std::memcpy(&v, d + i, 8);
        v = ((v & 0x00FF00FF00FF00FFull) << 8) |
            ((v & 0xFF00FF00FF00FF00ull) >> 8);
        std::memcpy(d + i, &v, 8);
      }
    } else if (e == Endian::k8in32) {
      for (; i + 2 <= n; i += 2) {
        uint64_t v; std::memcpy(&v, d + i, 8);
        v = ((v & 0x000000FF000000FFull) << 24) |
            ((v & 0x0000FF000000FF00ull) << 8) |
            ((v >> 8) & 0x0000FF000000FF00ull) |
            ((v >> 24) & 0x000000FF000000FFull);
        std::memcpy(d + i, &v, 8);
      }
    } else if (e == Endian::k16in32) {
      for (; i + 2 <= n; i += 2) {
        uint64_t v; std::memcpy(&v, d + i, 8);
        v = ((v & 0x0000FFFF0000FFFFull) << 16) |
            ((v >> 16) & 0x0000FFFF0000FFFFull);
        std::memcpy(d + i, &v, 8);
      }
    } else {
      return;
    }
    if (i < n) d[i] = gpu_swap32(d[i], e);
  }
  struct LazySsbo {
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    void* mapped = nullptr;
    uint64_t bytes = 0;
    uint64_t epoch_used = UINT64_MAX;
    uint64_t last_used_draw = 0;
  };
  struct LazyKey {
    uint64_t key; uint32_t slot;
    bool operator==(const LazyKey& o) const {
      return key == o.key && slot == o.slot;
    }
  };
  struct LazyKeyHash {
    size_t operator()(const LazyKey& k) const {
      uint64_t h = k.key ^ (uint64_t(k.slot + 1) * 0x9E3779B97F4A7C15ull);
      h ^= h >> 33; h *= 0xFF51AFD7ED558CCDull; h ^= h >> 33;
      return size_t(h);
    }
  };
  std::unordered_map<LazyKey, LazySsbo, LazyKeyHash> lazy_ssbo;
  std::unordered_map<uint64_t, uint32_t> lazy_seen;
  uint64_t lazy_ssbo_bytes = 0;
  uint64_t slot_epoch[8] = {};  // kScratchSlots (definido abaixo)
  void destroy_lazy_ssbo() {
    if (!device) return;
    for (auto& [k, v] : lazy_ssbo) {
      if (v.mapped) vkUnmapMemory(device, v.memory);
      if (v.buffer) vkDestroyBuffer(device, v.buffer, nullptr);
      if (v.memory) vkFreeMemory(device, v.memory, nullptr);
    }
    lazy_ssbo.clear();
    lazy_ssbo_bytes = 0;
  }
  // Buffer pronto p/ atualizar neste epoch, ou nullptr (fallback
  // scratch: 1a ocorrencia, repeat no epoch, sem vaga/alloc).
  LazySsbo* lazy_persist_get(uint64_t key, uint32_t slot,
                             VkDeviceSize size) {
    if (size > (8ull << 20)) { ++r50_lazy_fallback; return nullptr; }
    const LazyKey lk{key, slot & 7u};
    auto it = lazy_ssbo.find(lk);
    if (it != lazy_ssbo.end()) {
      if (it->second.epoch_used == slot_epoch[lk.slot]) {
        ++r50_lazy_epoch_repeat;
        return nullptr;
      }
      it->second.last_used_draw = draw_counter;
      return &it->second;
    }
    if (lazy_seen.size() >= 4096 && !lazy_seen.count(key))
      lazy_seen.clear();
    if (++lazy_seen[key] < 2) { ++r50_lazy_first_skip; return nullptr; }
    static const uint64_t cap_bytes = [] {
      const char* e = std::getenv("F1_R50_SSBO_LAZY_MB");
      long v = e ? std::atol(e) : 64;
      if (v < 4) v = 4;
      if (v > 256) v = 256;
      return uint64_t(v) << 20;
    }();
    while (lazy_ssbo.size() >= 512 || lazy_ssbo_bytes + size > cap_bytes) {
      auto lru = lazy_ssbo.end();
      for (auto i = lazy_ssbo.begin(); i != lazy_ssbo.end(); ++i) {
        if (i->second.last_used_draw + 1024 >= draw_counter) continue;
        if (lru == lazy_ssbo.end() ||
            i->second.last_used_draw < lru->second.last_used_draw)
          lru = i;
      }
      if (lru == lazy_ssbo.end()) { ++r50_lazy_fallback; return nullptr; }
      vkDeviceWaitIdle(device);
      desc_cache_invalidate_handles({uint64_t(lru->second.buffer)},
                                    true);  // r55
      if (lru->second.mapped) vkUnmapMemory(device, lru->second.memory);
      vkDestroyBuffer(device, lru->second.buffer, nullptr);
      vkFreeMemory(device, lru->second.memory, nullptr);
      lazy_ssbo_bytes -= lru->second.bytes;
      lazy_ssbo.erase(lru);
      ++r50_lazy_evict;
    }
    VkBufferCreateInfo info{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    info.size = std::max<VkDeviceSize>(size, 16);
    info.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    VkBuffer buffer = VK_NULL_HANDLE;
    std::string error;
    if (!vk_ok(vkCreateBuffer(device, &info, nullptr, &buffer),
               "vkCreateBuffer(ssbo-lazy-persist)", error)) {
      ++r50_lazy_fallback; return nullptr;
    }
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(device, buffer, &req);
    const uint32_t type = find_memory(
        req.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
            VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    VkDeviceMemory memory = VK_NULL_HANDLE;
    void* mapped = nullptr;
    bool ok = type != UINT32_MAX;
    if (ok) {
      VkMemoryAllocateInfo alloc{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
      alloc.allocationSize = req.size;
      alloc.memoryTypeIndex = type;
      ok = vk_ok(vkAllocateMemory(device, &alloc, nullptr, &memory),
                 "vkAllocateMemory(ssbo-lazy-persist)", error);
    }
    if (ok)
      ok = vk_ok(vkBindBufferMemory(device, buffer, memory, 0),
                 "vkBindBufferMemory(ssbo-lazy-persist)", error);
    if (ok)
      ok = vk_ok(vkMapMemory(device, memory, 0, info.size, 0, &mapped),
                 "vkMapMemory(ssbo-lazy-persist)", error);
    if (!ok) {
      if (buffer) vkDestroyBuffer(device, buffer, nullptr);
      if (memory) vkFreeMemory(device, memory, nullptr);
      ++r50_lazy_fallback;
      return nullptr;
    }
    LazySsbo entry;
    entry.buffer = buffer;
    entry.memory = memory;
    entry.mapped = mapped;
    entry.bytes = size;
    entry.last_used_draw = draw_counter;
    auto inserted = lazy_ssbo.emplace(lk, entry);
    lazy_ssbo_bytes += size;
    ++r50_lazy_admit;
    return &inserted.first->second;
  }

  // Rodada51 frente B (record vtx/ubo/upload restantes + RSS caps).
  // Censo r50int @36k record: vtxup 69ms/1071MB, idxup 16ms/272MB,
  // ubo 22ms/281MB (8KB/draw sempre), ssbo_lazy 472ms/619MB (r50a
  // ja persistente), tex_upload 868ms one-off, pipecreate 1438ms
  // one-off. Working set decodificado no backend e minusculo
  // (attr 92 entradas/2MB, index 30/~0MB) mas sem chave de conteudo
  // o record re-upava tudo p/ o scratch a cada draw (cursor +
  // flush + banda write-combined no device). Agora backend emite
  // vertex_keys/index_key (identidade dos caches attr/index) e o
  // record mantem VkBuffer persistente por chave, mesmo desenho
  // do cache SSBO r36/r49: admissao na emissao da chave (backend
  // ja gateou 2a ocorrencia), evict LRU idade>1024 draws +
  // waitIdle (vertex/index nao entram em descriptor set, sem
  // desc_invalidate). Caps RSS: F1_R51_VTXIDX_ENTRIES (256) e
  // F1_R51_VTXIDX_MB (16, compartilhado vtx+idx; entrada > cap/4
  // bypassa p/ nao expulsar o working set). Rollback:
  // F1_R51_VTXIDX_CACHE=0 (upload scratch legado exato).
  static bool r51_vtxidx_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R51_VTXIDX_CACHE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r51_ubo_sparse_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R51_UBO_SPARSE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  // r52b: scratch 224-256MB (r51b census) = cap por slot dobrando
  // (4->8->16->32MB) x slots tocados, sem teto; cursor maximo por
  // batch ~29MB (scratch_max_mb r51int) e UBO consumindo 8KB/draw
  // no cursor mesmo com sparse (~60 vec4 escritos). Tres cortes:
  // (a) range/cursor do UBO por maior slot usado (quantizado 1KB,
  //     bool_loop/dynamic = cheio), (b) grow fino (+25%/need*1,25
  //     arredondado 1MB em vez de dobrar), (c) teto por slot
  //     (default 32MB): acima dele o suballoc vira buffer overflow
  //     exato transiente (retired, liberado no reset pos-fence),
  //     nao crescimento permanente do slot. Rollbacks:
  //     F1_R52_UBO_RANGE=0, F1_R52_SCRATCH_GROW=0 (dobra legado),
  //     F1_R52_SCRATCH_CEIL_MB=0 (sem teto).
  static bool r52_ubo_range_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R52_UBO_RANGE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r52_scratch_grow_fine() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R52_SCRATCH_GROW");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static VkDeviceSize r52_scratch_ceil() {
    static const VkDeviceSize ceil = [] {
      const char* e = std::getenv("F1_R52_SCRATCH_CEIL_MB");
      long v = e ? std::atol(e) : 32;
      if (v < 0) v = 0;
      if (v > 1024) v = 1024;
      return VkDeviceSize(v) << 20;
    }();
    return ceil;
  }
  uint64_t r52_ubo_range_B = 0, r52_ubo_range_n = 0,
           r52_ubo_full_n = 0, r52_overflow_n = 0,
           r52_overflow_B = 0, r52_grows_fine = 0;
  struct CachedBuf {
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    uint64_t bytes = 0;
    uint64_t last_used_draw = 0;
  };
  std::unordered_map<uint64_t, CachedBuf> r51_buf_cache;
  uint64_t r51_buf_bytes = 0;
  uint64_t r51_vtx_hit = 0, r51_vtx_admit = 0, r51_vtx_bypass = 0,
           r51_idx_hit = 0, r51_idx_admit = 0, r51_idx_bypass = 0,
           r51_buf_evict = 0, r51_saved_B = 0, r51_copied_B = 0,
           r51_ubo_vec4 = 0, r51_ubo_full = 0, r51_ubo_sparse_n = 0;
  void destroy_r51_buf_cache() {
    if (!device) return;
    for (auto& [k, v] : r51_buf_cache) {
      if (v.buffer) vkDestroyBuffer(device, v.buffer, nullptr);
      if (v.memory) vkFreeMemory(device, v.memory, nullptr);
    }
    r51_buf_cache.clear();
    r51_buf_bytes = 0;
  }
  // Buffer persistente por chave ou VK_NULL_HANDLE (fallback scratch).
  VkBuffer r51_buf_get(uint64_t key, VkBufferUsageFlags usage,
                       const void* data, VkDeviceSize size, bool is_index) {
    auto it = r51_buf_cache.find(key);
    if (it != r51_buf_cache.end() && it->second.bytes == size) {
      it->second.last_used_draw = draw_counter;
      if (is_index) ++r51_idx_hit; else ++r51_vtx_hit;
      r51_saved_B += size;
      return it->second.buffer;
    }
    static const size_t cap_entries = [] {
      const char* e = std::getenv("F1_R51_VTXIDX_ENTRIES");
      long v = e ? std::atol(e) : 256;
      if (v < 8) v = 8;
      if (v > 4096) v = 4096;
      return size_t(v);
    }();
    static const uint64_t cap_bytes = [] {
      const char* e = std::getenv("F1_R51_VTXIDX_MB");
      long v = e ? std::atol(e) : 16;
      if (v < 1) v = 1;
      if (v > 256) v = 256;
      return uint64_t(v) << 20;
    }();
    if (size == 0 || size > cap_bytes / 4) {
      if (is_index) ++r51_idx_bypass; else ++r51_vtx_bypass;
      return VK_NULL_HANDLE;
    }
    bool waited = false;
    while (r51_buf_cache.size() >= cap_entries ||
           r51_buf_bytes + size > cap_bytes) {
      auto lru = r51_buf_cache.end();
      for (auto i = r51_buf_cache.begin(); i != r51_buf_cache.end(); ++i) {
        if (i->second.last_used_draw + 1024 >= draw_counter) continue;
        if (lru == r51_buf_cache.end() ||
            i->second.last_used_draw < lru->second.last_used_draw)
          lru = i;
      }
      if (lru == r51_buf_cache.end()) {
        if (is_index) ++r51_idx_bypass; else ++r51_vtx_bypass;
        return VK_NULL_HANDLE;
      }
      if (!waited) { vkDeviceWaitIdle(device); waited = true; }
      vkDestroyBuffer(device, lru->second.buffer, nullptr);
      vkFreeMemory(device, lru->second.memory, nullptr);
      r51_buf_bytes -= lru->second.bytes;
      r51_buf_cache.erase(lru);
      ++r51_buf_evict;
    }
    VkBufferCreateInfo info{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    info.size = std::max<VkDeviceSize>(size, 16);
    info.usage = usage;
    info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    VkBuffer buffer = VK_NULL_HANDLE;
    std::string error;
    if (!vk_ok(vkCreateBuffer(device, &info, nullptr, &buffer),
               "vkCreateBuffer(r51-vtxidx)", error)) {
      if (is_index) ++r51_idx_bypass; else ++r51_vtx_bypass;
      return VK_NULL_HANDLE;
    }
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(device, buffer, &req);
    const uint32_t type = find_memory(
        req.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
            VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    VkDeviceMemory memory = VK_NULL_HANDLE;
    bool ok = type != UINT32_MAX;
    if (ok) {
      VkMemoryAllocateInfo alloc{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
      alloc.allocationSize = req.size;
      alloc.memoryTypeIndex = type;
      ok = vk_ok(vkAllocateMemory(device, &alloc, nullptr, &memory),
                 "vkAllocateMemory(r51-vtxidx)", error);
    }
    if (ok)
      ok = vk_ok(vkBindBufferMemory(device, buffer, memory, 0),
                 "vkBindBufferMemory(r51-vtxidx)", error);
    if (ok && data && size) {
      void* mapped = nullptr;
      ok = vk_ok(vkMapMemory(device, memory, 0, size, 0, &mapped),
                 "vkMapMemory(r51-vtxidx)", error);
      if (ok) {
        std::memcpy(mapped, data, size_t(size));
        vkUnmapMemory(device, memory);
      }
    }
    if (!ok) {
      if (buffer) vkDestroyBuffer(device, buffer, nullptr);
      if (memory) vkFreeMemory(device, memory, nullptr);
      if (is_index) ++r51_idx_bypass; else ++r51_vtx_bypass;
      return VK_NULL_HANDLE;
    }
    CachedBuf entry;
    entry.buffer = buffer;
    entry.memory = memory;
    entry.bytes = size;
    entry.last_used_draw = draw_counter;
    r51_buf_cache[key] = entry;
    r51_buf_bytes += size;
    r51_copied_B += size;
    if (is_index) ++r51_idx_admit; else ++r51_vtx_admit;
    return buffer;
  }
  // Rodada41: cache persistente de descriptor set (flag default OFF,
  // F1_R41_DESC_CACHE=1 liga; sem prova, nao promover). Motivo: desc
  // 14,6us/draw r40 = 1 vkAllocateDescriptorSets + 1
  // vkUpdateDescriptorSets (1+tex+ssbo writes) por draw, mesmo com
  // textura/SSBO cacheados identicos — set fresco (pool resetado por
  // slot) tem conteudo indefinido, entao pular write exige reusar o
  // set. O UBO muda de offset a cada draw (suballoc no scratch):
  // binding 0 vira UNIFORM_BUFFER_DYNAMIC (base 0, range=ubo_size,
  // offset dinamico=ubo_buf.off no bind; suballoc alinha 256) e o
  // conteudo do set (buffer UBO + view/sampler + SSBO) fica
  // cacheavel por tupla exata. Hit = sem alloc/update, so bind.
  // So entra draw com handles persistentes (tex de cache/alias/
  // stash, SSBO do cache r36); handle volátil (upload por draw,
  // SSBO no scratch) faz bypass p/ o caminho legado. Invalidação =
  // limpar o mapa (sets esquecidos vazam no pool, nunca reusados;
  // destruir pool exigiria drenar todos os slots) em qualquer
  // destruicao de handle referenciado: evict tex/ssbo/stash,
  // recreate alias/stash, retired do scratch. Cap de entradas +
  // pool finito: cheio = bypass permanente ate shutdown (sem
  // eviction de set, que poderia estar em voo).
  static bool desc_cache_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R41_DESC_CACHE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  // attach() confirma minUniformBufferOffsetAlignment <= 256
  // (alinhamento do suballoc); sem isso o offset dinamico seria
  // invalido e o caminho legado vale mesmo com a flag ligada.
  bool ubo_dyn_align_ok = false;
  bool desc_dyn() const { return desc_cache_on() && ubo_dyn_align_ok; }
  struct DescKeyHash {
    using is_transparent = void;
    size_t operator()(std::string_view sv) const {
      uint64_t h = 1469598103934665603ull;
      for (size_t i = 0; i + 8 <= sv.size(); i += 8) {
        uint64_t w;
        std::memcpy(&w, sv.data() + i, 8);
        h = (h ^ w) * 1099511628211ull;
      }
      return size_t(h);
    }
    size_t operator()(const std::string& s) const {
      return (*this)(std::string_view(s));
    }
  };
  // Chave = palavras uint64 serializadas (comparacao exata da tupla;
  // hash so distribui). Lookup por string_view sobre buffer
  // thread_local reusado: sem alloc no hit.
  std::unordered_map<std::string, VkDescriptorSet, DescKeyHash,
                     std::equal_to<>>
      desc_cache;
  VkDescriptorPool desc_cache_pool = VK_NULL_HANDLE;
  bool desc_cache_full = false;
  uint64_t desc_hit = 0, desc_miss = 0, desc_bypass_tex = 0,
           desc_bypass_ssbo = 0, desc_bypass_full = 0,
           desc_invalidations = 0;
  static constexpr size_t kDescCacheMaxEntries = 1024;
  // r54b: memo de 1 entrada (ultima chave->set cacheado). Draws
  // consecutivos repetem a tupla (hit 83% r53int); memo pula hash
  // FNV + unordered_map<string>. Invalida junto do cache (mesma
  // guarda ABA de handle destruido).
  uint64_t r54_memo_key[3 + 32 * 3 + 64 * 4] = {};
  size_t r54_memo_n = 0;
  VkDescriptorSet r54_memo_set = VK_NULL_HANDLE;
  uint64_t r55_desc_sel_calls = 0, r55_desc_sel_erased = 0,
           r55_desc_reused = 0;
  struct R55FreeSet {
    uint64_t layout_key;
    VkDescriptorSet set;
  };
  std::vector<R55FreeSet> r55_desc_free, r55_desc_quarantine;
  void desc_cache_invalidate() {
    r54_memo_set = VK_NULL_HANDLE;
    r54_memo_n = 0;
    if (desc_cache.empty()) return;
    if (r55_desc_selective()) {
      for (auto& [k, set] : desc_cache) {
        uint64_t lk = 0;
        if (k.size() >= sizeof(lk)) std::memcpy(&lk, k.data(), sizeof(lk));
        r55_desc_quarantine.push_back({lk, set});
      }
    }
    desc_cache.clear();
    ++desc_invalidations;
  }
  // r55: invalida so entradas que referenciam um dos handles mortos.
  // drained=true: chamador ja fez vkDeviceWaitIdle (evict/recreate) --
  // sets apagados reciclam ja e a quarentena e promovida. drained=
  // false (retired): sets vao p/ quarentena (update de set possivel-
  // mente em voo seria UB; mesma premissa do destroy do buffer).
  void desc_cache_invalidate_handles(const uint64_t* handles, size_t n,
                                     bool drained) {
    if (!r55_desc_selective()) {
      desc_cache_invalidate();
      return;
    }
    ++r55_desc_sel_calls;
    if (drained && !r55_desc_quarantine.empty()) {
      r55_desc_free.insert(r55_desc_free.end(),
                           r55_desc_quarantine.begin(),
                           r55_desc_quarantine.end());
      r55_desc_quarantine.clear();
    }
    r54_memo_set = VK_NULL_HANDLE;
    r54_memo_n = 0;
    if (desc_cache.empty() || n == 0) return;
    size_t erased = 0;
    for (auto it = desc_cache.begin(); it != desc_cache.end();) {
      const size_t words = it->first.size() / sizeof(uint64_t);
      // chave e string (SSO sem garantia de alinhamento 8): memcpy.
      uint64_t kw[3 + 32 * 3 + 64 * 4];
      const size_t wn = words < sizeof(kw) / sizeof(kw[0])
                            ? words
                            : sizeof(kw) / sizeof(kw[0]);
      std::memcpy(kw, it->first.data(), wn * sizeof(uint64_t));
      bool dead = false;
      for (size_t i = 0; i < wn && !dead; ++i)
        for (size_t h = 0; h < n; ++h)
          if (handles[h] != 0 && kw[i] == handles[h]) {
            dead = true;
            break;
          }
      if (!dead) {
        ++it;
        continue;
      }
      const uint64_t lk = wn ? kw[0] : 0;
      (drained ? r55_desc_free : r55_desc_quarantine)
          .push_back({lk, it->second});
      it = desc_cache.erase(it);
      ++erased;
    }
    r55_desc_sel_erased += erased;
    if (erased) ++desc_invalidations;
  }
  void desc_cache_invalidate_handles(
      std::initializer_list<uint64_t> handles, bool drained) {
    desc_cache_invalidate_handles(handles.begin(), handles.size(),
                                  drained);
  }
  // So com GPU drenada (shutdown/~Impl apos waitIdle).
  void destroy_desc_cache() {
    if (device && desc_cache_pool)
      vkDestroyDescriptorPool(device, desc_cache_pool, nullptr);
    desc_cache_pool = VK_NULL_HANDLE;
    desc_cache.clear();
    r55_desc_free.clear();
    r55_desc_quarantine.clear();
    r54_memo_set = VK_NULL_HANDLE;
    r54_memo_n = 0;
    desc_cache_full = false;
  }
  void tex_cache_maybe_log() {
    if (++vk_tex_log_n % 6000 != 0) return;
    std::fprintf(stderr,
        "VK_TEX_CACHE hit=%llu admit=%llu bypass=%llu entries=%zu MB=%llu "
        "evict=%llu\n",
        (unsigned long long)vk_tex_hit, (unsigned long long)vk_tex_admit,
        (unsigned long long)vk_tex_bypass, tex_cache.size(),
        (unsigned long long)(tex_cache_bytes >> 20),
        (unsigned long long)vk_tex_evict);
  }
  // Rodada43 frente B: pipeline prepare||record (F1_R43_RECORD_PIPE=1,
  // default OFF = rollback p/ record sincrono na worker thread).
  //
  // Problema: prepare (backend) e record (aqui) rodam seriais na GPU
  // worker; nenhum dos dois e thread-safe p/ N threads (caches, scratch
  // slots, descriptor pool, open RP, alias/stash). Subset seguro:
  // UMA thread de record dedicada + fila limitada de snapshots
  // (PreparedDraw copiado por valor: vertex/indices/alu/texturas sem
  // cache; decoded/ssbo sao shared_ptr imutaveis, custo ~0). Todo o
  // estado do Impl continua single-thread (so a thread de record toca
  // caches/scratch/pool); a worker so enfileira e faz barreiras.
  //
  // A thread de record grava em command buffers SECUNDARIOS por
  // segmento (draws consecutivos do mesmo primario/slot, RP merge
  // preservado dentro do segmento). Gravar direto no primario seria
  // corrida: a integracao grava barrier de transicao inicial no
  // primario entre draws (sink) sem passar pelo renderer. O execute
  // dos secundarios acontece na worker em end_open_render_pass (ponto
  // que flush_batch ja chama antes de vkEnd/submit): barreira =
  // enfileira close + drena a fila + fecha RP inline do primario +
  // vkCmdExecuteCommands. Barrier de transicao gravada no primario
  // executa antes do segmento inteiro: e UNDEFINED->TRANSFER_SRC de
  // superficie recem-criada (primeiro uso; evict faz flush antes de
  // destruir), entao antecipar nao muda semantica.
  //
  // DrawResources dos jobs ficam no renderer por slot de scratch e
  // sao destruidos em reset_scratch_slot/flush_scratch (chamados pela
  // integracao apos a fence do slot/drain) — o `res` do chamador vai
  // vazio no caminho async. Erro de record async nao volta p/ o sink
  // (draw ja contado): contado + logado (primeiros 5), segmento segue
  // (uploads parciais viajam, mesma semantica do record sincrono).
  //
  // Excluidos do async (inline apos drenar+executar, ordem preservada):
  //  - ssbo_sources lazy validos: o record leria guest atrasado ate
  //    profundidade da fila (guest pode reusar o buffer);
  //  - snapshot grande (textura sem cache >1MB ou vertex+indices
  //    >4MB): copia custaria mais que o record economizado.
  // set_host_alias vira job FIFO (ordem vs draws preservada); todos
  // os outros metodos publicos sao barreira (drenam a fila) — em
  // particular set_active_scratch_slot, que garante active_slot ==
  // slot do job enquanto a thread grava.
  // Pool secundario: attach nao recebe queue family; usa a 1a familia
  // grafica (lavapipe/Mali: unica). Se o owner submeter numa familia
  // grafica diferente, execute e invalido — por isso default OFF.
  //
  // Rodada45 frente C (F1_R45_PIPE_NOBARRIER=1, so com o pipe ligado;
  // =0 rollback p/ barreiras r43): o drain medio era 565us/attempt
  // porque a barreira caia a cada ~5 draws (resolve com writeback
  // flushava o batch; lazy SSBO gravava inline; set_active/reset/
  // scratch_used drenavam por batch). Cortes:
  //  - lazy SSBO: snapshot guest na worker no enqueue (endian aplicado,
  //    dedup por fonte) em vez de inline+close+drain; o record le o
  //    snapshot, nao o guest atrasado. Falha de leitura = inline legado.
  //  - set_active_scratch_slot: so bookkeeping da worker (worker_slot);
  //    a thread de record poe active_slot=job.slot antes de gravar.
  //  - reset_scratch_slot: job FIFO kResetSlot (reap+reset na thread
  //    de record, em ordem vs draws do slot; fence do slot ja esperada
  //    pelo chamador, contrato igual ao legado).
  //  - scratch_used_bytes: cursor atomico por slot (aprox. p/ guarda
  //    de 96MB), sem drain. create_host_mrt/rt: sem drain (so aloca
  //    objeto novo; destroy continua drenando: jobs snapshotam handles).
  //  - record_resolve_copy: copia do resolve como job FIFO kCopy no
  //    segmento (resolve coalescido no batch, ver draw_integration).
  // Restam drenando: end_open_render_pass (execute+submit), inline
  // grande, destroy_*, host_alias_pending_src, flush_scratch/shutdown.
  static bool pipe_nobarrier() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R45_PIPE_NOBARRIER");
      return e && std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool pipe_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R43_RECORD_PIPE");
      return e && std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static uint32_t pipe_depth() {
    static const uint32_t depth = [] {
      const char* e = std::getenv("F1_R43_RECORD_PIPE_DEPTH");
      long v = e ? std::atol(e) : 64;
      if (v < 4) v = 4;
      if (v > 128) v = 128;
      return uint32_t(v);
    }();
    return depth;
  }
  static constexpr uint64_t kPipeMaxQueuedBytes = 48ull << 20;
  struct PipeJob {
    enum Kind { kDraw, kAlias, kClose, kCopy, kResetSlot } kind = kDraw;
    VkCommandBuffer primary = VK_NULL_HANDLE;
    HostMultiRenderTarget mrt{};
    uint32_t attachment_count = 0;
    PreparedDraw draw;  // snapshot por valor
    std::array<BlendState, 4> blends{};
    bool clear = false;
    uint32_t clear_mask = 0;
    std::array<float, 4> clear_color{};
    float clear_depth = 1.0f;
    uint32_t slot = 0;
    uint64_t bytes = 0;
    uint32_t alias_dest = 0;
    VkImage alias_src = VK_NULL_HANDLE;
    int32_t alias_x = 0, alias_y = 0;
    uint32_t alias_w = 0, alias_h = 0;
    VkFormat alias_format = VK_FORMAT_UNDEFINED;
    // kCopy (r45): copia RT->buffer do resolve coalescido.
    VkImage copy_src = VK_NULL_HANDLE;
    int32_t copy_x = 0, copy_y = 0;
    uint32_t copy_w = 0, copy_h = 0;
    VkBuffer copy_dst = VK_NULL_HANDLE;
  };
  struct PipeSeg {
    VkCommandBuffer primary = VK_NULL_HANDLE;
    VkCommandBuffer secondary = VK_NULL_HANDLE;
    uint32_t slot = 0;
  };
  VulkanDrawRenderer* owner = nullptr;
  VkCommandPool pipe_pool = VK_NULL_HANDLE;
  uint32_t pipe_family = UINT32_MAX;
  std::thread pipe_thread;
  std::mutex pipe_mu;
  std::condition_variable pipe_cv_work, pipe_cv_space, pipe_cv_done;
  std::deque<PipeJob> pipe_queue;
  std::atomic<uint64_t> pipe_submitted{0}, pipe_completed{0};
  uint64_t pipe_queued_bytes = 0;  // pipe_mu
  bool pipe_started = false, pipe_stop_flag = false;
  std::atomic<bool> pipe_broken{false};
  std::atomic<bool> pipe_seg_open{false};
  // Segmento em gravacao: so a thread de record toca.
  VkCommandBuffer seg_cmd = VK_NULL_HANDLE, seg_primary = VK_NULL_HANDLE;
  uint32_t seg_slot = 0;
  std::vector<PipeSeg> pipe_pending;   // pipe_mu; aguardando execute
  std::vector<PipeSeg> pipe_executed;  // pipe_mu; liberar pos-fence
  // r45: slot pretendido pela worker (set_active sem drain) e cursor
  // do scratch por slot publicado pela thread de record.
  uint32_t worker_slot = 0;
  std::array<std::atomic<uint64_t>, 8> pipe_cursor{};
  std::array<std::vector<DrawResources>, 8> pipe_resources;
  // Diag: worker escreve copy/wait/drain/inline; thread escreve
  // record/errors/segments (atomicos).
  uint64_t pipe_jobs = 0, pipe_attempts = 0, pipe_inline_lazy = 0,
           pipe_inline_big = 0,
           pipe_copy_ns = 0, pipe_queue_wait_ns = 0, pipe_drain_ns = 0,
           pipe_drains = 0, pipe_depth_max = 0, pipe_bytes_max = 0,
           pipe_executed_n = 0, pipe_pending_other = 0,
           pipe_discarded = 0, pipe_lazy_snap_n = 0,
           pipe_lazy_snap_bytes = 0, pipe_lazy_snap_ns = 0,
           pipe_copy_jobs = 0, pipe_reset_jobs = 0;
  // r45: atribuicao dos drains que esperaram (por chamador).
  enum DrainSite : int {
    kDrainEndOpen = 0, kDrainInline, kDrainSetActive, kDrainReset,
    kDrainScratchUsed, kDrainAliasQuery, kDrainCreate, kDrainDestroy,
    kDrainFlushScratch, kDrainOther, kDrainSiteN
  };
  uint64_t pipe_drain_by[kDrainSiteN]{};
  std::atomic<uint64_t> pipe_record_ns{0}, pipe_errors{0},
      pipe_segments{0}, pipe_slot_mismatch{0};

  void apply_host_alias(uint32_t dest, VkImage src, int32_t src_x,
                        int32_t src_y, uint32_t width, uint32_t height,
                        VkFormat format);
  bool pipe_ready() const {
    return pipe_on() && pipe_pool && !pipe_broken.load();
  }
  void pipe_create_pool() {
    if (!pipe_on() || !physical || !device || pipe_pool) return;
    uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &count, nullptr);
    std::vector<VkQueueFamilyProperties> fams(count);
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &count, fams.data());
    for (uint32_t i = 0; i < count; ++i)
      if (fams[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
        pipe_family = i;
        break;
      }
    VkCommandPoolCreateInfo info{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
    info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    info.queueFamilyIndex = pipe_family;
    if (pipe_family == UINT32_MAX ||
        vkCreateCommandPool(device, &info, nullptr, &pipe_pool) !=
            VK_SUCCESS) {
      pipe_pool = VK_NULL_HANDLE;
      pipe_broken = true;
      std::fprintf(stderr,
                   "R43_RECORD_PIPE off: sem pool secundario (family=%u)\n",
                   pipe_family);
      return;
    }
    pipe_broken = false;
    std::fprintf(stderr, "R43_RECORD_PIPE on family=%u depth=%u\n",
                 pipe_family, pipe_depth());
  }
  void pipe_ensure_thread() {
    if (pipe_started || pipe_broken.load()) return;
    pipe_stop_flag = false;
    pipe_thread = std::thread([this] { pipe_loop(); });
    pipe_started = true;
  }
  // Worker: enfileira com backpressure (profundidade + bytes).
  void pipe_enqueue(PipeJob&& job) {
    const int64_t t0 = diag_timing() ? now_ns() : 0;
    {
      std::unique_lock lk(pipe_mu);
      pipe_cv_space.wait(lk, [&] {
        return pipe_queue.empty() ||
               (pipe_queue.size() < pipe_depth() &&
                pipe_queued_bytes + job.bytes <= kPipeMaxQueuedBytes);
      });
      pipe_queued_bytes += job.bytes;
      pipe_queue.push_back(std::move(job));
      pipe_submitted.fetch_add(1);
      if (pipe_queue.size() > pipe_depth_max)
        pipe_depth_max = pipe_queue.size();
      if (pipe_queued_bytes > pipe_bytes_max)
        pipe_bytes_max = pipe_queued_bytes;
    }
    pipe_cv_work.notify_one();
    if (t0) pipe_queue_wait_ns += uint64_t(now_ns() - t0);
  }
  // Barreira da worker: espera todos os jobs enfileirados gravarem.
  // Conta so drains que esperaram de fato (fila nao vazia na entrada).
  void pipe_drain(DrainSite site = kDrainOther) {
    if (!pipe_started) return;
    const int64_t t0 = diag_timing() ? now_ns() : 0;
    {
      std::unique_lock lk(pipe_mu);
      if (pipe_completed.load() >= pipe_submitted.load()) return;
      pipe_cv_done.wait(lk, [&] {
        return pipe_completed.load() >= pipe_submitted.load();
      });
    }
    ++pipe_drains;
    ++pipe_drain_by[site];
    if (t0) pipe_drain_ns += uint64_t(now_ns() - t0);
  }
  // Pede fechamento do segmento aberto (FIFO) e drena. Depois disso
  // pipe_pending tem o(s) secundario(s) prontos p/ execute.
  void pipe_close_and_drain(VkCommandBuffer primary,
                            DrainSite site = kDrainEndOpen) {
    if (!pipe_started) return;
    if (pipe_seg_open.load() ||
        pipe_submitted.load() != pipe_completed.load()) {
      PipeJob job;
      job.kind = PipeJob::kClose;
      job.primary = primary;
      pipe_enqueue(std::move(job));
    }
    pipe_drain(site);
  }
  // Worker, pos-drain: executa secundarios pendentes deste primario.
  // Fecha RP inline aberto do primario antes (execute fora de RP).
  uint32_t pipe_execute_pending(VkCommandBuffer primary) {
    std::vector<PipeSeg> mine;
    {
      std::lock_guard lk(pipe_mu);
      for (auto it = pipe_pending.begin(); it != pipe_pending.end();) {
        if (it->primary == primary) {
          mine.push_back(*it);
          it = pipe_pending.erase(it);
        } else {
          ++pipe_pending_other;
          ++it;
        }
      }
    }
    if (mine.empty()) return 0;
    end_open_rp(primary);
    std::vector<VkCommandBuffer> cmds;
    cmds.reserve(mine.size());
    for (auto& s : mine) cmds.push_back(s.secondary);
    vkCmdExecuteCommands(primary, uint32_t(cmds.size()), cmds.data());
    pipe_executed_n += mine.size();
    {
      std::lock_guard lk(pipe_mu);
      for (auto& s : mine) pipe_executed.push_back(s);
    }
    return uint32_t(mine.size());
  }
  // Worker, pos-drain e pos-fence do slot (ou drain total): libera
  // secundarios executados e destroi DrawResources retidos.
  // slot_filter <0 = todos.
  void pipe_reap(int slot_filter) {
    if (!device) return;
    std::vector<PipeSeg> mine;
    {
      std::lock_guard lk(pipe_mu);
      for (auto it = pipe_executed.begin(); it != pipe_executed.end();) {
        if (slot_filter < 0 || int(it->slot) == slot_filter) {
          mine.push_back(*it);
          it = pipe_executed.erase(it);
        } else {
          ++it;
        }
      }
    }
    for (auto& s : mine)
      if (pipe_pool)
        vkFreeCommandBuffers(device, pipe_pool, 1, &s.secondary);
    for (uint32_t s = 0; s < pipe_resources.size(); ++s) {
      if (slot_filter >= 0 && int(s) != slot_filter) continue;
      for (auto& r : pipe_resources[s]) r.destroy(device);
      pipe_resources[s].clear();
    }
  }
  // Descarta secundarios nunca executados (flush_scratch/shutdown):
  // draws perdidos = bug de contrato do chamador, contado.
  void pipe_discard_pending() {
    std::vector<PipeSeg> pending;
    {
      std::lock_guard lk(pipe_mu);
      pending.swap(pipe_pending);
    }
    for (auto& s : pending) {
      ++pipe_discarded;
      if (device && pipe_pool)
        vkFreeCommandBuffers(device, pipe_pool, 1, &s.secondary);
    }
    if (!pending.empty())
      std::fprintf(stderr,
                   "R43_RECORD_PIPE discarded=%zu segmentos sem execute\n",
                   pending.size());
  }
  void pipe_stop() {
    if (pipe_started) {
      pipe_drain();
      {
        std::lock_guard lk(pipe_mu);
        pipe_stop_flag = true;
      }
      pipe_cv_work.notify_all();
      if (pipe_thread.joinable()) pipe_thread.join();
      pipe_started = false;
    }
    if (!device) return;
    vkDeviceWaitIdle(device);
    pipe_discard_pending();
    pipe_reap(-1);
    if (pipe_pool) vkDestroyCommandPool(device, pipe_pool, nullptr);
    pipe_pool = VK_NULL_HANDLE;
  }
  void pipe_maybe_log() {
    if (!diag_timing() || pipe_attempts == 0 || pipe_attempts % 3000 != 0)
      return;
    std::fprintf(
        stderr,
        "DIAG_TIMING_PIPE jobs=%llu attempts=%llu inline_lazy=%llu "
        "inline_big=%llu "
        "copy_ms=%llu queue_wait_ms=%llu drain_ms=%llu drains=%llu "
        "record_ms=%llu errors=%llu segments=%llu executed=%llu "
        "depth_max=%llu bytes_max_kb=%llu slot_mismatch=%llu "
        "lazy_snap=%llu/%lluMB/%llums copy_jobs=%llu reset_jobs=%llu "
        "drains_by=endopen:%llu,inline:%llu,setactive:%llu,reset:%llu,"
        "scratch:%llu,aliasq:%llu,create:%llu,destroy:%llu,flush:%llu,"
        "other:%llu\n",
        (unsigned long long)pipe_jobs,
        (unsigned long long)pipe_attempts,
        (unsigned long long)pipe_inline_lazy,
        (unsigned long long)pipe_inline_big,
        (unsigned long long)(pipe_copy_ns / 1000000),
        (unsigned long long)(pipe_queue_wait_ns / 1000000),
        (unsigned long long)(pipe_drain_ns / 1000000),
        (unsigned long long)pipe_drains,
        (unsigned long long)(pipe_record_ns.load() / 1000000),
        (unsigned long long)pipe_errors.load(),
        (unsigned long long)pipe_segments.load(),
        (unsigned long long)pipe_executed_n,
        (unsigned long long)pipe_depth_max,
        (unsigned long long)(pipe_bytes_max >> 10),
        (unsigned long long)pipe_slot_mismatch.load(),
        (unsigned long long)pipe_lazy_snap_n,
        (unsigned long long)(pipe_lazy_snap_bytes >> 20),
        (unsigned long long)(pipe_lazy_snap_ns / 1000000),
        (unsigned long long)pipe_copy_jobs,
        (unsigned long long)pipe_reset_jobs,
        (unsigned long long)pipe_drain_by[kDrainEndOpen],
        (unsigned long long)pipe_drain_by[kDrainInline],
        (unsigned long long)pipe_drain_by[kDrainSetActive],
        (unsigned long long)pipe_drain_by[kDrainReset],
        (unsigned long long)pipe_drain_by[kDrainScratchUsed],
        (unsigned long long)pipe_drain_by[kDrainAliasQuery],
        (unsigned long long)pipe_drain_by[kDrainCreate],
        (unsigned long long)pipe_drain_by[kDrainDestroy],
        (unsigned long long)pipe_drain_by[kDrainFlushScratch],
        (unsigned long long)pipe_drain_by[kDrainOther]);
  }
  // --- thread de record (unica que toca caches/scratch/pool) ---
  void pipe_close_segment() {
    if (!seg_cmd) return;
    end_open_rp(seg_cmd);
    VkResult r = vkEndCommandBuffer(seg_cmd);
    if (r != VK_SUCCESS) {
      ++pipe_errors;
      std::fprintf(stderr, "R43_RECORD_PIPE vkEndCommandBuffer(sec)=%d\n",
                   int(r));
    }
    {
      std::lock_guard lk(pipe_mu);
      pipe_pending.push_back({seg_primary, seg_cmd, seg_slot});
    }
    seg_cmd = VK_NULL_HANDLE;
    seg_primary = VK_NULL_HANDLE;
    pipe_seg_open = false;
  }
  bool pipe_open_segment(VkCommandBuffer primary, uint32_t slot) {
    VkCommandBufferAllocateInfo alloc{
        VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
    alloc.commandPool = pipe_pool;
    alloc.level = VK_COMMAND_BUFFER_LEVEL_SECONDARY;
    alloc.commandBufferCount = 1;
    VkCommandBuffer sec = VK_NULL_HANDLE;
    if (vkAllocateCommandBuffers(device, &alloc, &sec) != VK_SUCCESS)
      return false;
    VkCommandBufferInheritanceInfo inherit{
        VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO};
    VkCommandBufferBeginInfo begin{
        VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    begin.pInheritanceInfo = &inherit;  // fora de RP: uploads+RP proprios
    if (vkBeginCommandBuffer(sec, &begin) != VK_SUCCESS) {
      vkFreeCommandBuffers(device, pipe_pool, 1, &sec);
      return false;
    }
    seg_cmd = sec;
    seg_primary = primary;
    seg_slot = slot;
    pipe_seg_open = true;
    ++pipe_segments;
    return true;
  }
  // r45: copia RT->buffer na ordem do cmd (secundario ou primario):
  // fecha RP aberto, barrier attachment->transfer, copia, barrier
  // transfer->attachment p/ o proximo RP (loadOp LOAD) ler o RT.
  void record_copy_into(VkCommandBuffer cmd, VkImage src, int32_t src_x,
                        int32_t src_y, uint32_t width, uint32_t height,
                        VkBuffer dst) {
    end_open_rp(cmd);
    VkImageMemoryBarrier barrier{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
    barrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    barrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.image = src;
    barrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    barrier.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                            VK_ACCESS_TRANSFER_READ_BIT;
    barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
    vkCmdPipelineBarrier(
        cmd,
        VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
            VK_PIPELINE_STAGE_TRANSFER_BIT,
        VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, nullptr, 0, nullptr, 1,
        &barrier);
    VkBufferImageCopy copy{};
    copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    copy.imageOffset = {src_x, src_y, 0};
    copy.imageExtent = {width, height, 1};
    vkCmdCopyImageToBuffer(cmd, src,
                           VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dst, 1,
                           &copy);
    barrier.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
    barrier.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                            VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
                            VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT |
                            VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
    vkCmdPipelineBarrier(
        cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
        VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
            VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
        0, 0, nullptr, 0, nullptr, 1, &barrier);
  }
  void pipe_process(PipeJob& job) {
    if (job.kind == PipeJob::kResetSlot) {
      // r45: reap+reset na thread de record, em ordem FIFO vs draws
      // do slot (fence do slot ja esperada pelo chamador).
      pipe_reap(int(job.slot % kScratchSlots));
      if (scratch_on())
        scratch_reset_slot(scratch_slots[job.slot % kScratchSlots]);
      pipe_cursor[job.slot % kScratchSlots].store(0);
      return;
    }
    if (job.kind == PipeJob::kAlias) {
      apply_host_alias(job.alias_dest, job.alias_src, job.alias_x,
                       job.alias_y, job.alias_w, job.alias_h,
                       job.alias_format);
      return;
    }
    if (job.kind == PipeJob::kClose) {
      pipe_close_segment();
      return;
    }
    if (pipe_broken.load()) {
      ++pipe_errors;
      return;
    }
    if (!seg_cmd || seg_primary != job.primary || seg_slot != job.slot) {
      pipe_close_segment();
      if (!pipe_open_segment(job.primary, job.slot)) {
        pipe_broken = true;
        ++pipe_errors;
        std::fprintf(stderr,
                     "R43_RECORD_PIPE off: allocate/begin secundario "
                     "falhou; draws seguintes inline\n");
        return;
      }
    }
    if (job.kind == PipeJob::kCopy) {
      record_copy_into(seg_cmd, job.copy_src, job.copy_x, job.copy_y,
                       job.copy_w, job.copy_h, job.copy_dst);
      return;
    }
    // r45: slot do job e autoritativo (set_active nao drena mais).
    if (pipe_nobarrier())
      active_slot = job.slot % kScratchSlots;
    else if (active_slot % kScratchSlots != job.slot % kScratchSlots)
      ++pipe_slot_mismatch;  // invariante da barreira em set_active
    DrawResources res;
    std::string error;
    const int64_t t0 = diag_timing() ? now_ns() : 0;
    const bool ok = owner->record_draw_impl(
        seg_cmd, job.mrt.render_passes[job.attachment_count - 1],
        uint64_t(job.mrt.color_format) |
            (uint64_t(job.mrt.depth_format) << 32),
        job.mrt.framebuffers[job.attachment_count - 1], job.mrt.extent,
        job.attachment_count, job.blends, job.draw, job.clear,
        job.clear_mask, job.clear_color, job.clear_depth, res, error);
    if (t0) pipe_record_ns += uint64_t(now_ns() - t0);
    if (!ok) {
      if (++pipe_errors <= 5)
        std::fprintf(stderr, "R43_RECORD_PIPE_ERROR %s\n", error.c_str());
    }
    pipe_resources[job.slot % pipe_resources.size()].push_back(
        std::move(res));
    pipe_cursor[job.slot % kScratchSlots].store(
        uint64_t(scratch_slots[job.slot % kScratchSlots].cursor));
  }
  void pipe_loop() {
    for (;;) {
      PipeJob job;
      {
        std::unique_lock lk(pipe_mu);
        pipe_cv_work.wait(lk, [&] {
          return pipe_stop_flag || !pipe_queue.empty();
        });
        if (pipe_queue.empty()) {
          if (pipe_stop_flag) return;
          continue;
        }
        job = std::move(pipe_queue.front());
        pipe_queue.pop_front();
        pipe_queued_bytes -= job.bytes;
      }
      pipe_cv_space.notify_all();
      pipe_process(job);
      {
        std::lock_guard lk(pipe_mu);
        pipe_completed.fetch_add(1);
      }
      pipe_cv_done.notify_all();
    }
  }
  ~Impl() {
    pipe_stop();
    if (!device) return;
    vkDeviceWaitIdle(device);
    destroy_desc_cache();
    destroy_scratch();
    destroy_tex_cache();
    destroy_ssbo_cache();
    destroy_lazy_ssbo();  // r50a
    destroy_r56_samplers();  // r56b
    destroy_r51_buf_cache();  // r51b
    destroy_stash_images();
    r50_pipe_cache_destroy();
    for (auto& [k, v] : pipelines) vkDestroyPipeline(device, v, nullptr);
    for (auto& [k, v] : layouts) vkDestroyPipelineLayout(device, v, nullptr);
    for (auto& [k, v] : layouts_dyn) vkDestroyPipelineLayout(device, v, nullptr);
    for (auto& [k, v] : set_layouts) vkDestroyDescriptorSetLayout(device, v, nullptr);
    for (auto& [k, v] : set_layouts_dyn) vkDestroyDescriptorSetLayout(device, v, nullptr);
    for (auto& [k, v] : modules) vkDestroyShaderModule(device, v, nullptr);
  }
  uint32_t find_memory(uint32_t type_bits, VkMemoryPropertyFlags want) {
    for (uint32_t i = 0; i < mem_props.memoryTypeCount; ++i)
      if ((type_bits & (1u << i)) &&
          (mem_props.memoryTypes[i].propertyFlags & want) == want)
        return i;
    return UINT32_MAX;
  }
  bool make_buffer(VkDeviceSize size, VkBufferUsageFlags usage,
                   const void* data, DrawResources& res, VkBuffer& out_buf,
                   std::string& error) {
    VkBufferCreateInfo info{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    info.size = std::max<VkDeviceSize>(size, 16);
    info.usage = usage;
    info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    if (!vk_ok(vkCreateBuffer(device, &info, nullptr, &out_buf),
               "vkCreateBuffer", error))
      return false;
    res.buffers.push_back(out_buf);
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(device, out_buf, &req);
    const uint32_t type = find_memory(
        req.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    if (type == UINT32_MAX) { error = "sem memoria host-visible/coherent"; return false; }
    VkMemoryAllocateInfo alloc{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    alloc.allocationSize = req.size;
    alloc.memoryTypeIndex = type;
    VkDeviceMemory mem;
    if (!vk_ok(vkAllocateMemory(device, &alloc, nullptr, &mem),
               "vkAllocateMemory(buffer)", error))
      return false;
    res.memories.push_back(mem);
    if (!vk_ok(vkBindBufferMemory(device, out_buf, mem, 0), "vkBindBufferMemory",
               error))
      return false;
    if (data && size) {
      void* mapped;
      if (!vk_ok(vkMapMemory(device, mem, 0, size, 0, &mapped), "vkMapMemory",
                 error))
        return false;
      std::memcpy(mapped, data, size_t(size));
      vkUnmapMemory(device, mem);
    }
    return true;
  }
  // Rodada20 frente B: scratch persistente subalocado p/ UBO/vertex/
  // index/SSBO/staging + descriptor pool persistente com reset.
  // Contrato: o sink (draw_integration) faz submit+wait por draw, entao
  // reusar o mesmo buffer/pool a cada record e seguro; chamador que
  // grave varios draws sem submeter NAO pode usar (F1_SCRATCH_RING=0
  // volta ao caminho legado alloc/pool por draw, A/B mesmo binario).
  // Censo r19 final2: record 259us/draw + submit_wait 218us/draw, com
  // vkCreateBuffer/vkAllocateMemory/vkMapMemory/pool por draw.
  static bool scratch_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_SCRATCH_RING");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  struct SubAlloc {
    VkBuffer buf = VK_NULL_HANDLE;
    VkDeviceSize off = 0;
    // Rodada23: ponteiro host mapeado (so scratch); SSBO lazy le o
    // guest direto aqui. Legado (alloc por draw) = nullptr.
    void* mapped = nullptr;
  };
  uint32_t batch_capacity_sets = 128;
  ReadGuestBytes ssbo_reader;
  struct RetiredScratch {
    VkBuffer buf;
    VkDeviceMemory mem;
    void* mapped;
    VkDeviceSize cap = 0;  // r52b census
  };
  // Rodada23 integrador: scratch+pool por slot (max 8 batches em voo).
  struct ScratchSlot {
    VkBuffer buf = VK_NULL_HANDLE;
    VkDeviceMemory mem = VK_NULL_HANDLE;
    void* mapped = nullptr;
    VkDeviceSize cap = 0, cursor = 0;
    VkDeviceSize cursor_peak = 0;  // r52b census
    VkDescriptorPool pool = VK_NULL_HANDLE;
    uint32_t pool_max_sets = 0;
    // Rodada41: sets alocados do pool do slot desde o ultimo reset;
    // com o cache de descriptor set ligado, ciclo so com hits nao
    // aloca nada e o vkResetDescriptorPool pode ser pulado.
    uint32_t desc_allocs = 0;
    std::vector<RetiredScratch> retired;
  };
  static constexpr uint32_t kScratchSlots = 8;
  ScratchSlot scratch_slots[kScratchSlots];
  uint32_t active_slot = 0;
  ScratchSlot& slot() { return scratch_slots[active_slot % kScratchSlots]; }
  // Buffers aposentados por crescimento no meio de um record: binds ja
  // gravados apontam p/ eles; destruidos no inicio do proximo record
  // (sink ja esperou o submit anterior).
  // Rodada23: guarda o mapped junto — com batches async em voo, o
  // buffer aposentado ainda pode estar sendo lido pela GPU; unmap/
  // destroy so no flush_scratch apos o chamador drenar as fences.
  bool batch_mode = false;
  uint64_t scratch_grows = 0, scratch_allocs = 0;
  void scratch_destroy_retired(ScratchSlot& sl) {
    // Rodada41: buffer retired pode ser o UBO de sets cacheados.
    // r55: seletivo por buffer, sem drain garantido -> quarentena.
    if (!sl.retired.empty()) {
      uint64_t dead[64];
      size_t dn = 0;
      for (auto& r : sl.retired)
        if (dn < 64) dead[dn++] = uint64_t(r.buf);
      if (dn < sl.retired.size())
        desc_cache_invalidate();
      else
        desc_cache_invalidate_handles(dead, dn, false);
    }
    for (auto& r : sl.retired) {
      if (r.mapped) vkUnmapMemory(device, r.mem);
      if (r.buf) vkDestroyBuffer(device, r.buf, nullptr);
      if (r.mem) vkFreeMemory(device, r.mem, nullptr);
    }
    sl.retired.clear();
  }
  void scratch_reset_slot(ScratchSlot& sl) {
    // r50a: novo epoch do slot (pos-fence/contrato do cursor):
    // buffers lazy persistentes deste slot podem ser atualizados.
    slot_epoch[uint32_t(&sl - scratch_slots) & 7u]++;
    scratch_destroy_retired(sl);
    sl.cursor = 0;
    if (sl.pool && (!desc_cache_on() || sl.desc_allocs > 0))
      vkResetDescriptorPool(device, sl.pool, 0);
    sl.desc_allocs = 0;
  }
  void destroy_scratch() {
    if (!device) return;
    for (auto& sl : scratch_slots) {
      scratch_destroy_retired(sl);
      if (sl.pool) vkDestroyDescriptorPool(device, sl.pool, nullptr);
      sl.pool = VK_NULL_HANDLE;
      sl.pool_max_sets = 0;
      if (sl.mapped) vkUnmapMemory(device, sl.mem);
      sl.mapped = nullptr;
      if (sl.buf) vkDestroyBuffer(device, sl.buf, nullptr);
      if (sl.mem) vkFreeMemory(device, sl.mem, nullptr);
      sl.buf = VK_NULL_HANDLE; sl.mem = VK_NULL_HANDLE;
      sl.cap = sl.cursor = 0;
    }
  }
  // r52b: buffer host-visible/coherent mapeado avulso (overflow).
  bool make_mapped_buffer(VkDeviceSize size, VkBuffer& buf,
                          VkDeviceMemory& mem, void*& mapped,
                          std::string& error) {
    VkBufferCreateInfo info{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    info.size = size;
    info.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT |
                 VK_BUFFER_USAGE_VERTEX_BUFFER_BIT |
                 VK_BUFFER_USAGE_INDEX_BUFFER_BIT |
                 VK_BUFFER_USAGE_STORAGE_BUFFER_BIT |
                 VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    if (!vk_ok(vkCreateBuffer(device, &info, nullptr, &buf),
               "vkCreateBuffer(scratch-overflow)", error))
      return false;
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(device, buf, &req);
    const uint32_t type = find_memory(
        req.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
            VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    if (type == UINT32_MAX) {
      vkDestroyBuffer(device, buf, nullptr);
      error = "scratch-overflow: sem memoria host-visible/coherent";
      return false;
    }
    VkMemoryAllocateInfo alloc{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    alloc.allocationSize = req.size;
    alloc.memoryTypeIndex = type;
    if (!vk_ok(vkAllocateMemory(device, &alloc, nullptr, &mem),
               "vkAllocateMemory(scratch-overflow)", error)) {
      vkDestroyBuffer(device, buf, nullptr);
      return false;
    }
    if (!vk_ok(vkBindBufferMemory(device, buf, mem, 0),
               "vkBindBufferMemory(scratch-overflow)", error)) {
      vkDestroyBuffer(device, buf, nullptr);
      vkFreeMemory(device, mem, nullptr);
      return false;
    }
    if (!vk_ok(vkMapMemory(device, mem, 0, size, 0, &mapped),
               "vkMapMemory(scratch-overflow)", error)) {
      vkDestroyBuffer(device, buf, nullptr);
      vkFreeMemory(device, mem, nullptr);
      return false;
    }
    return true;
  }
  bool scratch_grow(VkDeviceSize need, std::string& error) {
    ScratchSlot& sl = slot();
    VkDeviceSize cap = sl.cap ? sl.cap : (4ull << 20);
    if (r52_scratch_grow_fine()) {
      // r52b: dobrar desperdicava ate 2x/slot (cap 176MB p/ cursor
      // ~29MB). Cresce p/ need*1,25 (headroom p/ resto do batch,
      // cursor reinicia no grow) ou +25% do cap, arredondado a
      // 1MB; teto por slot limita o permanente.
      const VkDeviceSize want_cap = std::max<VkDeviceSize>(
          need + need / 4, cap + cap / 4);
      cap = (want_cap + (1ull << 20) - 1) & ~VkDeviceSize((1ull << 20) - 1);
      const VkDeviceSize ceil = r52_scratch_ceil();
      if (ceil && cap > ceil) cap = ceil;
      ++r52_grows_fine;
    } else {
      while (cap < need) cap *= 2;
    }
    VkBufferCreateInfo info{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    info.size = cap;
    info.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT |
                 VK_BUFFER_USAGE_VERTEX_BUFFER_BIT |
                 VK_BUFFER_USAGE_INDEX_BUFFER_BIT |
                 VK_BUFFER_USAGE_STORAGE_BUFFER_BIT |
                 VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    VkBuffer buf;
    if (!vk_ok(vkCreateBuffer(device, &info, nullptr, &buf),
               "vkCreateBuffer(scratch)", error))
      return false;
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(device, buf, &req);
    const uint32_t type = find_memory(
        req.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
            VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    if (type == UINT32_MAX) {
      vkDestroyBuffer(device, buf, nullptr);
      error = "scratch: sem memoria host-visible/coherent";
      return false;
    }
    VkMemoryAllocateInfo alloc{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    alloc.allocationSize = req.size;
    alloc.memoryTypeIndex = type;
    VkDeviceMemory mem;
    if (!vk_ok(vkAllocateMemory(device, &alloc, nullptr, &mem),
               "vkAllocateMemory(scratch)", error)) {
      vkDestroyBuffer(device, buf, nullptr);
      return false;
    }
    if (!vk_ok(vkBindBufferMemory(device, buf, mem, 0),
               "vkBindBufferMemory(scratch)", error)) {
      vkDestroyBuffer(device, buf, nullptr);
      vkFreeMemory(device, mem, nullptr);
      return false;
    }
    void* mapped = nullptr;
    if (!vk_ok(vkMapMemory(device, mem, 0, cap, 0, &mapped),
               "vkMapMemory(scratch)", error)) {
      vkDestroyBuffer(device, buf, nullptr);
      vkFreeMemory(device, mem, nullptr);
      return false;
    }
    if (sl.buf)
      sl.retired.push_back({sl.buf, sl.mem, sl.mapped, sl.cap});
    sl.buf = buf; sl.mem = mem; sl.mapped = mapped;
    sl.cap = cap; sl.cursor = 0;
    ++scratch_grows;
    return true;
  }
  // Subaloca size bytes alinhados a 256 (cobre minUniform/StorageBuffer
  // OffsetAlignment) e copia data. Sem scratch: caminho legado.
  bool suballoc(VkDeviceSize size, VkBufferUsageFlags usage,
                const void* data, DrawResources& res, SubAlloc& out,
                std::string& error) {
    if (!scratch_on()) {
      VkBuffer buf;
      if (!make_buffer(size, usage, data, res, buf, error)) return false;
      out = {buf, 0};
      return true;
    }
    ScratchSlot& sl = slot();
    const VkDeviceSize want = std::max<VkDeviceSize>(size, 16);
    const VkDeviceSize off = (sl.cursor + 255) & ~VkDeviceSize(255);
    if (!sl.buf || off + want > sl.cap) {
      // r52b teto: slot ja no teto (ou alloc unico > teto) nao
      // cresce permanente — buffer overflow exato, aposentado no
      // slot e liberado no reset pos-fence (desc cache invalida
      // junto, mesmo contrato do retired de grow). Batch gigante
      // isolado nao infla o RSS residente dos proximos.
      const VkDeviceSize ceil = r52_scratch_ceil();
      if (ceil && sl.buf && sl.cap >= ceil) {
        VkBuffer buf;
        VkDeviceMemory mem;
        void* mapped = nullptr;
        if (!make_mapped_buffer(want, buf, mem, mapped, error))
          return false;
        if (data && size)
          std::memcpy(mapped, data, size_t(size));
        sl.retired.push_back({buf, mem, mapped, want});
        ++r52_overflow_n;
        r52_overflow_B += want;
        ++scratch_allocs;
        out = {buf, 0, mapped};
        return true;
      }
      if (!scratch_grow(off + want, error)) return false;
      return suballoc(size, usage, data, res, out, error);
    }
    if (data && size)
      std::memcpy(static_cast<uint8_t*>(sl.mapped) + off, data,
                  size_t(size));
    sl.cursor = off + want;
    if (sl.cursor > sl.cursor_peak) sl.cursor_peak = sl.cursor;
    ++scratch_allocs;
    out = {sl.buf, off, static_cast<uint8_t*>(sl.mapped) + off};
    return true;
  }
  bool make_image(uint32_t w, uint32_t h, VkFormat format,
                  VkImageUsageFlags usage, VkMemoryPropertyFlags mem_want,
                  VkImage& image, VkDeviceMemory& mem, VkImageView& view,
                  VkImageAspectFlags aspect, std::string& error,
                  uint32_t mip_levels = 1,
                  VkComponentMapping components = {}) {
    VkImageCreateInfo info{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    info.imageType = VK_IMAGE_TYPE_2D;
    info.format = format;
    info.extent = {w, h, 1};
    info.mipLevels = mip_levels;
    info.arrayLayers = 1;
    info.samples = VK_SAMPLE_COUNT_1_BIT;
    info.tiling = VK_IMAGE_TILING_OPTIMAL;
    info.usage = usage;
    info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    if (!vk_ok(vkCreateImage(device, &info, nullptr, &image), "vkCreateImage",
               error))
      return false;
    VkMemoryRequirements req;
    vkGetImageMemoryRequirements(device, image, &req);
    uint32_t type = find_memory(req.memoryTypeBits, mem_want);
    if (type == UINT32_MAX)
      type = find_memory(req.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT);
    if (type == UINT32_MAX) { error = "sem memoria p/ imagem"; return false; }
    VkMemoryAllocateInfo alloc{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    alloc.allocationSize = req.size;
    alloc.memoryTypeIndex = type;
    if (!vk_ok(vkAllocateMemory(device, &alloc, nullptr, &mem),
               "vkAllocateMemory(image)", error))
      return false;
    if (!vk_ok(vkBindImageMemory(device, image, mem, 0), "vkBindImageMemory",
               error))
      return false;
    VkImageViewCreateInfo vinfo{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    vinfo.image = image;
    vinfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vinfo.format = format;
    vinfo.subresourceRange = {aspect, 0, mip_levels, 0, 1};
    vinfo.components = components;  // r56b: {} = identidade
    // Swizzle da textura é aplicado via view quando necessário (record_draw
    // recria view com swizzle no legado; r56 passa components aqui).
    return vk_ok(vkCreateImageView(device, &vinfo, nullptr, &view),
                 "vkCreateImageView", error);
  }
};

VulkanDrawRenderer::VulkanDrawRenderer() : impl_(std::make_unique<Impl>()) {
  impl_->owner = this;
}
VulkanDrawRenderer::~VulkanDrawRenderer() {
  if (impl_) impl_->pipe_stop();
}

bool VulkanDrawRenderer::attach(VkPhysicalDevice physical, VkDevice device,
                                std::string& error) {
  if (!physical || !device) { error = "attach: device nulo"; return false; }
  VkPhysicalDeviceProperties props;
  vkGetPhysicalDeviceProperties(physical, &props);
  if (props.apiVersion < VK_API_VERSION_1_1) {
    error = "device Vulkan < 1.1 (SPIR-V 1.3/viewport negativo exigem 1.1)";
    return false;
  }
  impl_->physical = physical;
  impl_->device = device;
  // Rodada41: offset dinamico do UBO = offset do suballoc (multiplo
  // de 256); so habilita o cache de descriptor set se o device
  // aceitar esse alinhamento.
  impl_->ubo_dyn_align_ok =
      props.limits.minUniformBufferOffsetAlignment <= 256;
  if (Impl::desc_cache_on() && !impl_->ubo_dyn_align_ok)
    std::fprintf(stderr,
                 "R41_DESC_CACHE off: minUniformBufferOffsetAlignment=%u "
                 "> 256\n",
                 (unsigned)props.limits.minUniformBufferOffsetAlignment);
  vkGetPhysicalDeviceMemoryProperties(physical, &impl_->mem_props);
  impl_->r50_props = props;
  impl_->r50_pipe_cache_init();
  // Rodada56 warmup: pre-traduzido ja vem do cache de traducao (load
  // eager no DrawBackend); aqui pre-compila modulos+pipelines antes
  // do guest e antes da thread de record existir (sem race nos mapas).
  if (shader_warmup_enabled()) impl_->r56_warmup({});
  impl_->pipe_create_pool();  // r43 frente B; no-op com flag OFF
  return true;
}

VulkanDrawRenderer::ShaderWarmupStats VulkanDrawRenderer::warmup_shaders(
    const WarmupProgress& progress) {
  if (!shader_warmup_enabled() || !impl_->device) return {};
  return impl_->r56_warmup(progress);
}

void VulkanDrawRenderer::shutdown() {
  auto& im = *impl_;
  im.open_rps.clear();
  if (!im.device) return;
  im.pipe_drain();
  vkDeviceWaitIdle(im.device);
  im.pipe_stop();  // join + libera secundarios/recursos do pipe
  im.destroy_desc_cache();
  im.destroy_tex_cache();
  im.destroy_ssbo_cache();
  im.destroy_lazy_ssbo();  // r50a
  im.destroy_r51_buf_cache();  // r51b
  im.destroy_host_aliases();
  im.destroy_stash_images();
  im.r56_spec_flush();  // r56: specs aprendidas nesta sessao
  im.r50_pipe_cache_destroy();
  for (auto& [k, v] : im.r56_dummy_rps)
    vkDestroyRenderPass(im.device, v, nullptr);
  im.r56_dummy_rps.clear();
  for (auto& [k, v] : im.pipelines) vkDestroyPipeline(im.device, v, nullptr);
  for (auto& [k, v] : im.layouts) vkDestroyPipelineLayout(im.device, v, nullptr);
  for (auto& [k, v] : im.layouts_dyn) vkDestroyPipelineLayout(im.device, v, nullptr);
  for (auto& [k, v] : im.set_layouts)
    vkDestroyDescriptorSetLayout(im.device, v, nullptr);
  for (auto& [k, v] : im.set_layouts_dyn)
    vkDestroyDescriptorSetLayout(im.device, v, nullptr);
  for (auto& [k, v] : im.modules) vkDestroyShaderModule(im.device, v, nullptr);
  im.pipelines.clear();
  im.layouts.clear();
  im.layouts_dyn.clear();
  im.set_layouts.clear();
  im.set_layouts_dyn.clear();
  im.modules.clear();
  im.device = VK_NULL_HANDLE;
  im.physical = VK_NULL_HANDLE;
}

void VulkanDrawRenderer::set_host_alias(uint32_t dest, VkImage src,
                                        int32_t src_x, int32_t src_y,
                                        uint32_t width, uint32_t height,
                                        VkFormat format) {
  auto& im = *impl_;
  // r43 frente B: com o pipe ativo o alias entra na fila FIFO p/
  // aplicar na thread de record, na ordem vs draws enfileirados.
  if (im.pipe_started && !im.pipe_broken.load()) {
    Impl::PipeJob job;
    job.kind = Impl::PipeJob::kAlias;
    job.alias_dest = dest;
    job.alias_src = src;
    job.alias_x = src_x;
    job.alias_y = src_y;
    job.alias_w = width;
    job.alias_h = height;
    job.alias_format = format;
    im.pipe_enqueue(std::move(job));
    return;
  }
  im.apply_host_alias(dest, src, src_x, src_y, width, height, format);
}

void VulkanDrawRenderer::Impl::apply_host_alias(uint32_t dest, VkImage src,
                                                int32_t src_x, int32_t src_y,
                                                uint32_t width,
                                                uint32_t height,
                                                VkFormat format) {
  auto& im = *this;
  auto& a = im.host_aliases[dest];
  // Extent/formato mudaram: imagem alias velha nao serve. Destruir
  // aqui exige GPU drenada p/ batches em voo que amostram a alias;
  // geometria por dest e estavel no titulo (censo r31a), entao so
  // recria com waitIdle no caso raro.
  if (a.image && (a.width != width || a.height != height ||
                  a.format != format)) {
    std::fprintf(stderr,
                 "R31A_ALIAS_RECREATE dest=0x%08x %ux%u fmt=%d -> "
                 "%ux%u fmt=%d\n",
                 dest, a.width, a.height, int(a.format), width, height,
                 int(format));
    vkDeviceWaitIdle(im.device);
    {  // r55: so sets com view/sampler das alias_views deste dest
      uint64_t dead[64];
      size_t dn = 0;
      bool overflow = false;
      for (auto& [k, v] : im.alias_views) {
        if (uint32_t(k >> 32) != dest) continue;
        if (dn + 2 > 64) { overflow = true; break; }
        dead[dn++] = uint64_t(v.view);
        dead[dn++] = uint64_t(v.sampler);
      }
      if (overflow)
        im.desc_cache_invalidate();
      else
        im.desc_cache_invalidate_handles(dead, dn, true);
    }
    for (auto it = im.alias_views.begin(); it != im.alias_views.end();) {
      if (uint32_t(it->first >> 32) == dest) {
        vkDestroySampler(im.device, it->second.sampler, nullptr);
        vkDestroyImageView(im.device, it->second.view, nullptr);
        it = im.alias_views.erase(it);
      } else ++it;
    }
    vkDestroyImage(im.device, a.image, nullptr);
    vkFreeMemory(im.device, a.memory, nullptr);
    a.image = VK_NULL_HANDLE;
    a.memory = VK_NULL_HANDLE;
    a.ever_copied = false;
  }
  a.src = src;
  a.src_x = src_x;
  a.src_y = src_y;
  a.width = width;
  a.height = height;
  a.format = format;
  a.pending_copy = true;
}

bool VulkanDrawRenderer::host_alias_pending_src(VkImage src) const {
  if (!src) return false;
  impl_->pipe_drain(Impl::kDrainAliasQuery);  // alias jobs aplicados
  for (const auto& [dest, a] : impl_->host_aliases)
    if (a.pending_copy && a.src == src) return true;
  return false;
}

bool VulkanDrawRenderer::create_host_rt(uint32_t width, uint32_t height,
                                        VkFormat color_format,
                                        VkFormat depth_format,
                                        HostRenderTarget& out,
                                        std::string& error) {
  auto& im = *impl_;
  // r45: criar objeto novo nao toca estado do record; sem drain.
  if (!Impl::pipe_nobarrier()) im.pipe_drain(Impl::kDrainCreate);
  out = HostRenderTarget{};
  out.extent = {width, height};
  out.color_format = color_format;
  out.depth_format = depth_format;
  if (!im.make_image(width, height, color_format,
                     VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                         VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
                         VK_IMAGE_USAGE_SAMPLED_BIT,
                     VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, out.color_image,
                     out.color_memory, out.color_view, VK_IMAGE_ASPECT_COLOR_BIT,
                     error))
    return false;
  const bool has_stencil = depth_format == VK_FORMAT_D24_UNORM_S8_UINT ||
                           depth_format == VK_FORMAT_D32_SFLOAT_S8_UINT;
  if (!im.make_image(width, height, depth_format,
                     VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
                     VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, out.depth_image,
                     out.depth_memory, out.depth_view,
                     VK_IMAGE_ASPECT_DEPTH_BIT |
                         (has_stencil ? VK_IMAGE_ASPECT_STENCIL_BIT : 0),
                     error))
    return false;
  VkAttachmentDescription atts[2]{};
  atts[0].format = color_format;
  atts[0].samples = VK_SAMPLE_COUNT_1_BIT;
  atts[0].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
  atts[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
  atts[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
  atts[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
  // initialLayout = finalLayout: draws do mesmo frame acumulam no RT
  // (loadOp LOAD). Primeira utilização exige barrier UNDEFINED->TRANSFER_SRC
  // do chamador (ver DrawIntegration/render_smoke_test).
  atts[0].initialLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
  atts[0].finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
  atts[1].format = depth_format;
  atts[1].samples = VK_SAMPLE_COUNT_1_BIT;
  atts[1].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
  atts[1].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
  atts[1].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
  atts[1].stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;
  atts[1].initialLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
  atts[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
  VkAttachmentReference color_ref{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
  VkAttachmentReference depth_ref{1, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL};
  VkSubpassDescription subpass{};
  subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
  subpass.colorAttachmentCount = 1;
  subpass.pColorAttachments = &color_ref;
  subpass.pDepthStencilAttachment = &depth_ref;
  VkSubpassDependency dep{};
  dep.srcSubpass = VK_SUBPASS_EXTERNAL;
  dep.dstSubpass = 0;
  dep.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                     VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
                     VK_PIPELINE_STAGE_TRANSFER_BIT;
  dep.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                     VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
  dep.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                      VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT |
                      VK_ACCESS_TRANSFER_READ_BIT;
  dep.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                      VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT |
                      VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
                      VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
  VkRenderPassCreateInfo rp{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
  rp.attachmentCount = 2;
  rp.pAttachments = atts;
  rp.subpassCount = 1;
  rp.pSubpasses = &subpass;
  rp.dependencyCount = 1;
  rp.pDependencies = &dep;
  if (!vk_ok(vkCreateRenderPass(im.device, &rp, nullptr, &out.render_pass),
             "vkCreateRenderPass", error))
    return false;
  VkImageView views[2] = {out.color_view, out.depth_view};
  VkFramebufferCreateInfo fb{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
  fb.renderPass = out.render_pass;
  fb.attachmentCount = 2;
  fb.pAttachments = views;
  fb.width = width;
  fb.height = height;
  fb.layers = 1;
  return vk_ok(vkCreateFramebuffer(im.device, &fb, nullptr, &out.framebuffer),
               "vkCreateFramebuffer", error);
}

void VulkanDrawRenderer::destroy_host_rt(HostRenderTarget& rt) {
  impl_->pipe_drain(Impl::kDrainDestroy);
  VkDevice d = impl_->device;
  if (!d) return;
  if (rt.framebuffer) vkDestroyFramebuffer(d, rt.framebuffer, nullptr);
  if (rt.render_pass) vkDestroyRenderPass(d, rt.render_pass, nullptr);
  if (rt.color_view) vkDestroyImageView(d, rt.color_view, nullptr);
  if (rt.depth_view) vkDestroyImageView(d, rt.depth_view, nullptr);
  if (rt.color_image) vkDestroyImage(d, rt.color_image, nullptr);
  if (rt.depth_image) vkDestroyImage(d, rt.depth_image, nullptr);
  if (rt.color_memory) vkFreeMemory(d, rt.color_memory, nullptr);
  if (rt.depth_memory) vkFreeMemory(d, rt.depth_memory, nullptr);
  rt = HostRenderTarget{};
}

bool VulkanDrawRenderer::create_host_mrt(uint32_t width, uint32_t height,
                                         VkFormat color_format,
                                         VkFormat depth_format,
                                         uint32_t color_target_count,
                                         HostMultiRenderTarget& out,
                                         std::string& error) {
  auto& im = *impl_;
  if (!Impl::pipe_nobarrier()) im.pipe_drain(Impl::kDrainCreate);
  out = HostMultiRenderTarget{};
  if (color_target_count == 0 ||
      color_target_count > HostMultiRenderTarget::kMaxColorTargets) {
    error = "create_host_mrt: color_target_count fora de 1..4";
    return false;
  }
  out.extent = {width, height};
  out.color_format = color_format;
  out.depth_format = depth_format;
  out.color_target_count = color_target_count;
  for (uint32_t i = 0; i < color_target_count; ++i) {
    if (!im.make_image(width, height, color_format,
                       VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                           VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
                           VK_IMAGE_USAGE_SAMPLED_BIT,
                       VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, out.color_images[i],
                       out.color_memories[i], out.color_views[i],
                       VK_IMAGE_ASPECT_COLOR_BIT, error))
      return false;
  }
  const bool has_stencil = depth_format == VK_FORMAT_D24_UNORM_S8_UINT ||
                           depth_format == VK_FORMAT_D32_SFLOAT_S8_UINT;
  if (!im.make_image(width, height, depth_format,
                     VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
                     VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, out.depth_image,
                     out.depth_memory, out.depth_view,
                     VK_IMAGE_ASPECT_DEPTH_BIT |
                         (has_stencil ? VK_IMAGE_ASPECT_STENCIL_BIT : 0),
                     error))
    return false;
  // Render pass/framebuffer por contagem: draw de 1 target não carrega nem
  // grava os auxiliares (custo TBDR no Mali), draw MRT usa o seu.
  for (uint32_t count = 1; count <= color_target_count; ++count) {
    std::array<VkAttachmentDescription, 5> atts{};
    for (uint32_t i = 0; i < count; ++i) {
      atts[i].format = color_format;
      atts[i].samples = VK_SAMPLE_COUNT_1_BIT;
      atts[i].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
      atts[i].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
      atts[i].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
      atts[i].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
      atts[i].initialLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
      atts[i].finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    }
    VkAttachmentDescription& depth_att = atts[count];
    depth_att.format = depth_format;
    depth_att.samples = VK_SAMPLE_COUNT_1_BIT;
    depth_att.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    depth_att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    depth_att.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    depth_att.stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;
    depth_att.initialLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    depth_att.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    std::array<VkAttachmentReference, 4> color_refs{};
    for (uint32_t i = 0; i < count; ++i)
      color_refs[i] = {i, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    VkAttachmentReference depth_ref{
        count, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL};
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = count;
    subpass.pColorAttachments = color_refs.data();
    subpass.pDepthStencilAttachment = &depth_ref;
    VkSubpassDependency dep{};
    dep.srcSubpass = VK_SUBPASS_EXTERNAL;
    dep.dstSubpass = 0;
    dep.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                       VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
                       VK_PIPELINE_STAGE_TRANSFER_BIT;
    dep.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                       VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
    dep.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT |
                        VK_ACCESS_TRANSFER_READ_BIT;
    dep.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT |
                        VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
                        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
    VkRenderPassCreateInfo rp{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
    rp.attachmentCount = count + 1;
    rp.pAttachments = atts.data();
    rp.subpassCount = 1;
    rp.pSubpasses = &subpass;
    rp.dependencyCount = 1;
    rp.pDependencies = &dep;
    if (!vk_ok(vkCreateRenderPass(im.device, &rp, nullptr,
                                  &out.render_passes[count - 1]),
               "vkCreateRenderPass(mrt)", error))
      return false;
    std::array<VkImageView, 5> views{};
    for (uint32_t i = 0; i < count; ++i) views[i] = out.color_views[i];
    views[count] = out.depth_view;
    VkFramebufferCreateInfo fb{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
    fb.renderPass = out.render_passes[count - 1];
    fb.attachmentCount = count + 1;
    fb.pAttachments = views.data();
    fb.width = width;
    fb.height = height;
    fb.layers = 1;
    if (!vk_ok(vkCreateFramebuffer(im.device, &fb, nullptr,
                                   &out.framebuffers[count - 1]),
               "vkCreateFramebuffer(mrt)", error))
      return false;
  }
  return true;
}

void VulkanDrawRenderer::destroy_host_mrt(HostMultiRenderTarget& mrt) {
  impl_->pipe_drain(Impl::kDrainDestroy);
  VkDevice d = impl_->device;
  if (!d) return;
  for (VkFramebuffer fb : mrt.framebuffers)
    if (fb) vkDestroyFramebuffer(d, fb, nullptr);
  for (VkRenderPass rp : mrt.render_passes)
    if (rp) vkDestroyRenderPass(d, rp, nullptr);
  for (VkImageView v : mrt.color_views)
    if (v) vkDestroyImageView(d, v, nullptr);
  if (mrt.depth_view) vkDestroyImageView(d, mrt.depth_view, nullptr);
  for (VkImage image : mrt.color_images)
    if (image) vkDestroyImage(d, image, nullptr);
  if (mrt.depth_image) vkDestroyImage(d, mrt.depth_image, nullptr);
  for (VkDeviceMemory m : mrt.color_memories)
    if (m) vkFreeMemory(d, m, nullptr);
  if (mrt.depth_memory) vkFreeMemory(d, mrt.depth_memory, nullptr);
  mrt = HostMultiRenderTarget{};
}

void VulkanDrawRenderer::set_batch_mode(bool on) {
  impl_->pipe_drain();
  impl_->batch_mode = on;
}

void VulkanDrawRenderer::set_batch_capacity(uint32_t max_sets_hint) {
  impl_->pipe_drain();
  if (max_sets_hint > impl_->batch_capacity_sets)
    impl_->batch_capacity_sets = max_sets_hint;
}

uint64_t VulkanDrawRenderer::scratch_used_bytes() const {
  auto& im = *impl_;
  // r45: cursor atomico publicado pela thread de record (aprox. o
  // suficiente p/ a guarda de crescimento do chamador), sem drain.
  if (Impl::pipe_nobarrier() && im.pipe_started)
    return im.pipe_cursor[im.worker_slot % Impl::kScratchSlots].load();
  im.pipe_drain(Impl::kDrainScratchUsed);
  return uint64_t(im.slot().cursor);
}

void VulkanDrawRenderer::set_active_scratch_slot(uint32_t slot) {
  auto& im = *impl_;
  im.worker_slot = slot % Impl::kScratchSlots;
  // r45: sem barreira — job carrega o slot e a thread de record poe
  // active_slot=job.slot; caminho inline sincroniza apos o drain.
  if (Impl::pipe_nobarrier() && im.pipe_started) return;
  im.pipe_drain(Impl::kDrainSetActive);
  im.active_slot = im.worker_slot;
}

void VulkanDrawRenderer::reset_scratch_slot(uint32_t slot) {
  auto& im = *impl_;
  if (!im.device) return;
  // Pos-fence do slot (contrato do chamador): libera secundarios e
  // DrawResources retidos do pipe p/ este slot.
  // r45: job FIFO — reap+reset na thread de record em ordem vs draws
  // enfileirados do slot, sem esperar a fila inteira drenar.
  if (Impl::pipe_nobarrier() && im.pipe_started &&
      !im.pipe_broken.load()) {
    Impl::PipeJob job;
    job.kind = Impl::PipeJob::kResetSlot;
    job.slot = slot % Impl::kScratchSlots;
    im.pipe_enqueue(std::move(job));
    ++im.pipe_reset_jobs;
    return;
  }
  im.pipe_drain(Impl::kDrainReset);
  im.pipe_reap(int(slot % Impl::kScratchSlots));
  if (!Impl::scratch_on()) return;
  im.scratch_reset_slot(im.scratch_slots[slot % Impl::kScratchSlots]);
  im.pipe_cursor[slot % Impl::kScratchSlots].store(0);
}

void VulkanDrawRenderer::set_ssbo_reader(ReadGuestBytes reader) {
  impl_->pipe_drain();
  impl_->ssbo_reader = std::move(reader);
}

void VulkanDrawRenderer::set_ssbo_borrow(GuestBorrowReader borrow) {
  impl_->pipe_drain();
  impl_->ssbo_borrow = borrow;
}

void VulkanDrawRenderer::flush_scratch() {
  auto& im = *impl_;
  if (!im.device) return;
  // Chamador drenou as fences: libera tudo do pipe (secundarios
  // executados + recursos retidos; pendentes sem execute = descarte
  // contado, nao deveria acontecer no contrato flush->submit).
  im.pipe_drain(Impl::kDrainFlushScratch);
  im.pipe_discard_pending();
  im.pipe_reap(-1);
  if (!Impl::scratch_on()) return;
  for (auto& sl : im.scratch_slots) im.scratch_reset_slot(sl);
  for (auto& c : im.pipe_cursor) c.store(0);
  // Teto de seguranca dos caches de pipeline/modulo (flush so e
  // chamado com GPU drenada/fence esperada): variante nova sem
  // limite = leak de codigo nativo compilado no driver.
  if (im.pipelines.size() > 4096 || im.modules.size() > 1024) {
    for (auto& [k, v] : im.pipelines) vkDestroyPipeline(im.device, v, nullptr);
    im.pipelines.clear();
    for (auto& [k, v] : im.modules) vkDestroyShaderModule(im.device, v, nullptr);
    im.modules.clear();
  }
}

bool VulkanDrawRenderer::record_draw(
    VkCommandBuffer cmd, VkRenderPass render_pass, VkFramebuffer framebuffer,
    VkExtent2D extent, VkFormat color_format, VkFormat depth_format,
    const PreparedDraw& draw, bool clear,
    const std::array<float, 4>& clear_color, float clear_depth,
    DrawResources& res, std::string& error) {
  if (impl_->pipe_started) {
    impl_->pipe_close_and_drain(cmd, Impl::kDrainInline);
    impl_->pipe_execute_pending(cmd);
    impl_->active_slot = impl_->worker_slot;
  }
  std::array<BlendState, 4> blends{};
  blends[0] = draw.state.blend;
  return record_draw_impl(
      cmd, render_pass,
      uint64_t(color_format) | (uint64_t(depth_format) << 32), framebuffer,
      extent, 1, blends,
                          draw, clear, 0x1, clear_color, clear_depth, res,
                          error);
}

void VulkanDrawRenderer::end_open_render_pass(VkCommandBuffer cmd) {
  if (!impl_) return;
  // r43 frente B: ponto de barreira do pipe — drena a fila, executa
  // os secundarios do segmento neste primario (flush_batch chama
  // antes de vkEnd/submit) e fecha RP inline aberto.
  if (impl_->pipe_started) {
    impl_->pipe_close_and_drain(cmd);
    impl_->pipe_execute_pending(cmd);
  }
  impl_->end_open_rp(cmd);
}

bool VulkanDrawRenderer::record_resolve_copy(
    VkCommandBuffer cmd, VkImage src, int32_t src_x, int32_t src_y,
    uint32_t width, uint32_t height, VkBuffer dst) {
  auto& im = *impl_;
  if (!im.device || !cmd || !src || !dst || !width || !height)
    return false;
  // Pipe ativo: copia entra na fila FIFO e a thread de record grava
  // no segmento, na ordem vs draws enfileirados — sem flush/drain.
  if (im.pipe_started && !im.pipe_broken.load()) {
    Impl::PipeJob job;
    job.kind = Impl::PipeJob::kCopy;
    job.primary = cmd;
    job.slot = im.worker_slot;
    job.copy_src = src;
    job.copy_x = src_x;
    job.copy_y = src_y;
    job.copy_w = width;
    job.copy_h = height;
    job.copy_dst = dst;
    im.pipe_enqueue(std::move(job));
    ++im.pipe_copy_jobs;
    return true;
  }
  if (im.pipe_started) {  // pipe quebrado: drena+executa, copia inline
    im.pipe_close_and_drain(cmd, Impl::kDrainInline);
    im.pipe_execute_pending(cmd);
    im.active_slot = im.worker_slot;
  }
  im.record_copy_into(cmd, src, src_x, src_y, width, height, dst);
  return true;
}

bool VulkanDrawRenderer::record_draw_mrt(
    VkCommandBuffer cmd, const HostMultiRenderTarget& mrt,
    uint32_t attachment_count, const PreparedDraw& draw,
    const std::array<BlendState, 4>& blends, bool clear, uint32_t clear_mask,
    const std::array<float, 4>& clear_color, float clear_depth,
    DrawResources& res, std::string& error) {
  if (attachment_count == 0 || attachment_count > mrt.color_target_count) {
    error = "record_draw_mrt: attachment_count fora dos targets criados";
    return false;
  }
  auto& im = *impl_;
  if (im.pipe_ready() && im.batch_mode) {
    ++im.pipe_attempts;
    im.pipe_maybe_log();
    bool lazy = false;
    uint64_t lazy_bytes = 0;
    for (const auto& src : draw.ssbo_sources)
      if (src.valid) {
        lazy = true;
        lazy_bytes += uint64_t(src.size_dwords) * 4ull;
      }
    // r45: lazy vira snapshot na worker (abaixo) em vez de barreira
    // inline; teto igual ao snapshot grande (copia > record salvo).
    static const uint64_t lazy_snap_cap = [] {
      const char* e = std::getenv("F1_R45_LAZY_SNAP_KB");
      long v = e ? std::atol(e) : 4096;
      if (v < 0) v = 0;
      return uint64_t(v) << 10;
    }();
    const bool lazy_snap = lazy && Impl::pipe_nobarrier() &&
                           im.ssbo_reader && lazy_bytes <= lazy_snap_cap;
    uint64_t deep_bytes = 0, vert_bytes = draw.indices.size() * 4ull;
    // r53b: conta a fonte efetiva (shared conta igual p/ o teto do
    // pipe; a copia do snapshot em si vira shared_ptr).
    for (size_t loc = 0; loc < draw.vertex_data.size(); ++loc)
      vert_bytes += vertex_attribute_data(draw, loc).size() *
                    sizeof(std::array<float, 4>);
    for (const auto& tex : draw.textures) {
      deep_bytes += tex.rgba.size();
      for (const auto& lvl : tex.mip_levels) deep_bytes += lvl.rgba.size();
    }
    if (lazy && !lazy_snap) {
      ++im.pipe_inline_lazy;
    } else if (deep_bytes > (1ull << 20) || vert_bytes > (4ull << 20)) {
      ++im.pipe_inline_big;
    } else {
      im.pipe_ensure_thread();
      if (!im.pipe_broken.load()) {
        Impl::PipeJob job;
        job.primary = cmd;
        job.mrt = mrt;
        job.attachment_count = attachment_count;
        job.blends = blends;
        job.clear = clear;
        job.clear_mask = clear_mask;
        job.clear_color = clear_color;
        job.clear_depth = clear_depth;
        job.slot = im.worker_slot;
        job.bytes = vert_bytes + deep_bytes + lazy_bytes +
                    sizeof(draw.alu_constants);
        const int64_t t0 = Impl::diag_timing() ? Impl::now_ns() : 0;
        job.draw = draw;  // snapshot por valor (shared_ptr p/ decoded/ssbo)
        if (t0) im.pipe_copy_ns += uint64_t(Impl::now_ns() - t0);
        bool snap_ok = true;
        if (lazy_snap) {
          // Snapshot guest AGORA (mesma thread/instante do record
          // inline legado): endian aplicado, dedup por fonte; o
          // record le ssbo_data, nunca o guest atrasado da fila.
          const int64_t ts0 = Impl::diag_timing() ? Impl::now_ns() : 0;
          std::map<uint64_t,
                   std::shared_ptr<const std::vector<uint32_t>>>
              snapped;
          if (job.draw.ssbo_data.size() < job.draw.ssbo_sources.size())
            job.draw.ssbo_data.resize(job.draw.ssbo_sources.size());
          for (size_t i = 0; i < job.draw.ssbo_sources.size() && snap_ok;
               ++i) {
            auto& src = job.draw.ssbo_sources[i];
            if (!src.valid) continue;
            const uint64_t key =
                (uint64_t(src.guest_address) << 32) |
                (uint64_t(src.size_dwords) << 2) |
                uint64_t(uint32_t(src.endian) & 3);
            auto it = snapped.find(key);
            if (it == snapped.end()) {
              auto data = std::make_shared<std::vector<uint32_t>>(
                  src.size_dwords);
              snap_ok = im.ssbo_reader(
                  src.guest_address & 0x1FFFFFFFu,
                  std::span<std::byte>(
                      reinterpret_cast<std::byte*>(data->data()),
                      uint64_t(src.size_dwords) * 4ull));
              if (snap_ok && src.endian != Endian::kNone)
                for (auto& d : *data) d = gpu_swap32(d, src.endian);
              it = snapped.emplace(key, std::move(data)).first;
            }
            if (snap_ok) {
              job.draw.ssbo_data[i] = it->second;
              src.valid = false;
            }
          }
          if (ts0)
            im.pipe_lazy_snap_ns += uint64_t(Impl::now_ns() - ts0);
          if (snap_ok) {
            ++im.pipe_lazy_snap_n;
            im.pipe_lazy_snap_bytes += lazy_bytes;
          } else {
            ++im.pipe_inline_lazy;  // leitura falhou: inline legado
          }
        }
        if (snap_ok) {
          im.pipe_enqueue(std::move(job));
          ++im.pipe_jobs;
          res = DrawResources{};  // recursos retidos no renderer por slot
          return true;
        }
      }
    }
  }
  if (im.pipe_started) {
    // Inline (lazy/grande/pipe quebrado): drena+executa antes p/
    // preservar a ordem dos draws no primario.
    im.pipe_close_and_drain(cmd, Impl::kDrainInline);
    im.pipe_execute_pending(cmd);
    im.active_slot = im.worker_slot;
  }
  return record_draw_impl(
      cmd, mrt.render_passes[attachment_count - 1],
      uint64_t(mrt.color_format) | (uint64_t(mrt.depth_format) << 32),
      mrt.framebuffers[attachment_count - 1], mrt.extent,
                          attachment_count, blends, draw, clear, clear_mask,
                          clear_color, clear_depth, res, error);
}

bool VulkanDrawRenderer::record_draw_impl(
    VkCommandBuffer cmd, VkRenderPass render_pass, uint64_t rp_signature,
    VkFramebuffer framebuffer,
    VkExtent2D extent, uint32_t attachment_count,
    const std::array<BlendState, 4>& blends, const PreparedDraw& draw,
    bool clear, uint32_t clear_mask,
    const std::array<float, 4>& clear_color, float clear_depth,
    DrawResources& res, std::string& error) {
  auto& im = *impl_;
  if (!im.device) { error = "record_draw sem attach"; return false; }
  ++im.draw_counter;
  const int64_t rt0 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if ((Impl::diag_flags() & 64) && im.draw_counter % 10000 == 0) {
    uint64_t cap = 0, retired = 0;
    for (auto& sl : im.scratch_slots) {
      cap += sl.cap;
      for (auto& r : sl.retired) (void)r, retired += 1;
    }
    std::fprintf(stderr,
        "DIAG_MEM draws=%llu pipelines=%zu modules=%zu layouts=%zu "
        "set_layouts=%zu tex_cache=%zu tex_seen=%zu scratch_cap_mb=%llu "
        "retired=%llu grows=%llu allocs=%llu\n",
        (unsigned long long)im.draw_counter, im.pipelines.size(),
        im.modules.size(), im.layouts.size(), im.set_layouts.size(),
        im.tex_cache.size(), im.tex_seen.size(),
        (unsigned long long)(cap >> 20), (unsigned long long)retired,
        (unsigned long long)im.scratch_grows,
        (unsigned long long)im.scratch_allocs);
  }
  if (Impl::scratch_on() && !im.batch_mode) {
    im.scratch_reset_slot(im.slot());
  }
  const DrawState& st = draw.state;
  if (draw.pixel_shader.color_export_mask >> attachment_count) {
    error = "PS exporta oC" +
            std::to_string(31 - __builtin_clz(draw.pixel_shader.color_export_mask)) +
            " mas render pass tem " + std::to_string(attachment_count) +
            " color attachment(s) (MRT requer record_draw_mrt)";
    return false;
  }

  // Rodada38: buffer de indices reusado entre draws (record roda na
  // thread worker; capacidade fica no maior draw visto).
  static thread_local std::vector<uint32_t> indices;
  indices.clear();
  VkPrimitiveTopology topology;
  bool restart = false;
  // Rectangle list gera vértice sintético: vertex_data efetivo é cópia
  // expandida; demais primitivas usam o vertex_data do draw direto.
  std::vector<std::vector<std::array<float, 4>>> rect_vertex_data;
  // r53b: spans da fonte efetiva por loc (shared sem copia; rect
  // list aponta p/ a copia expandida).
  std::vector<std::span<const std::array<float, 4>>> vertex_spans;
  vertex_spans.reserve(draw.vertex_data.size());
  for (size_t loc = 0; loc < draw.vertex_data.size(); ++loc)
    vertex_spans.push_back(vertex_attribute_data(draw, loc));
  if (draw.packet.prim_type == 8 &&
      !draw.vertex_shader.ssbo_fetches.empty()) {
    // Vertice sintetico do rectangle list nao tem indice guest:
    // gl_VertexIndex dele nao corresponde ao r0.x do hardware.
    error = "rectangle list com vfetch calculado (SSBO) nao suportado";
    return false;
  }
  if (draw.packet.prim_type == 8) {
    topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    if (!expand_rectangle_list(draw, rect_vertex_data, indices, error))
      return false;
    vertex_spans.clear();
    for (const auto& loc : rect_vertex_data) vertex_spans.emplace_back(loc);
  } else if (!expand_primitives(draw.packet, st, draw.indices, indices,
                                topology, restart, error)) {
    return false;
  }

  const int64_t rt1 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if (rt0) im.rt_expand_ns += uint64_t(rt1 - rt0);
  // --- módulos/pipeline (cache por hash de ucode+estado+topologia+RT formats)
  // Alpha test vira variante do módulo PS (discard injetado); a chave do
  // cache inclui func/ref p/ não reusar módulo sem/com teste errado.
  const bool alpha_test = st.raster.alpha_test && st.raster.alpha_func != 7 &&
                          !((Impl::diag_flags() & 32) && draw.sequence >= 250);
  // Rodada23 integrador: alpha_ref via push constant; variante de
  // modulo/pipeline so por func (antes: por valor float do fade,
  // leak de pipelines ate OOM).
  const uint64_t alpha_key = alpha_test ? st.raster.alpha_func : 0;
  auto get_module = [&](const TranslatedShader& sh, uint64_t variant_key,
                        const std::vector<uint32_t>* spirv_override,
                        VkShaderModule& mod) {
    const uint64_t key =
        sh.ucode_hash ^ (uint64_t(sh.stage) << 63) ^ (variant_key * 1099511628211ull);
    auto it = im.modules.find(key);
    if (it != im.modules.end()) { mod = it->second; return true; }
    const std::vector<uint32_t>& spirv = spirv_override ? *spirv_override : *sh.spirv;
    VkShaderModuleCreateInfo info{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
    info.codeSize = spirv.size() * 4;
    info.pCode = spirv.data();
    if (!vk_ok(vkCreateShaderModule(im.device, &info, nullptr, &mod),
               "vkCreateShaderModule", error))
      return false;
    im.modules[key] = mod; ++im.r49_module_miss;
    return true;
  };
  VkShaderModule vs_mod, ps_mod;
  std::vector<uint32_t> ps_spirv_alpha;
  const std::vector<uint32_t>* ps_override = nullptr;
  // Rodada35: alpha SPIRV so no miss do modulo (antes copiava/
  // reescrevia o SPIRV inteiro todo draw com alpha_test).
  if (alpha_test) {
    const uint64_t key = draw.pixel_shader.ucode_hash ^
        (uint64_t(draw.pixel_shader.stage) << 63) ^
        (alpha_key * 1099511628211ull);
    if (!im.modules.count(key)) {
      if (!apply_alpha_test_spirv(*draw.pixel_shader.spirv,
                                  st.raster.alpha_func, ps_spirv_alpha,
                                  error))
        return false;
      ps_override = &ps_spirv_alpha;
    }
  }
  if (!get_module(draw.vertex_shader, 0, nullptr, vs_mod) ||
      !get_module(draw.pixel_shader, alpha_key, ps_override, ps_mod))
    return false;

  const int64_t r49_tp1 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if (rt0) im.r49_module_ns += uint64_t(r49_tp1 - rt1);
  // descriptor set layout: binding 0 UBO + 1+tf texturas + 33+slot SSBO
  // Rodada41: com F1_R41_DESC_CACHE=1 o binding 0 e dinamico em
  // todos os draws (layouts/pipelines variantes proprios; o set
  // cacheado e o fresco compartilham o mesmo layout).
  const bool desc_dyn = im.desc_dyn();
  uint64_t layout_key = 0;
  for (const auto& t : draw.textures) layout_key |= 1ull << (t.binding % 63);
  for (const auto& u : draw.vertex_shader.ssbo_fetches)
    layout_key |= 1ull << (u.binding % 63);
  auto& set_layout_map = desc_dyn ? im.set_layouts_dyn : im.set_layouts;
  VkDescriptorSetLayout set_layout;
  auto slit = set_layout_map.find(layout_key);
  if (slit != set_layout_map.end()) {
    set_layout = slit->second;
  } else {
    std::vector<VkDescriptorSetLayoutBinding> bindings;
    bindings.push_back({0,
                        desc_dyn ? VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC
                                 : VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                        1,
                        VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                        nullptr});
    for (const auto& t : draw.textures)
      bindings.push_back({t.binding, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                          1,
                          VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                          nullptr});
    for (const auto& u : draw.vertex_shader.ssbo_fetches)
      bindings.push_back({u.binding, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1,
                          VK_SHADER_STAGE_VERTEX_BIT, nullptr});
    VkDescriptorSetLayoutCreateInfo info{
        VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    info.bindingCount = uint32_t(bindings.size());
    info.pBindings = bindings.data();
    if (!vk_ok(vkCreateDescriptorSetLayout(im.device, &info, nullptr,
                                           &set_layout),
               "vkCreateDescriptorSetLayout", error))
      return false;
    set_layout_map[layout_key] = set_layout; ++im.r49_layout_miss;
  }
  auto& pipe_layout_map = desc_dyn ? im.layouts_dyn : im.layouts;
  VkPipelineLayout pipe_layout;
  auto plit = pipe_layout_map.find(layout_key);
  if (plit != pipe_layout_map.end()) {
    pipe_layout = plit->second;
  } else {
    VkPushConstantRange pc_range{VK_SHADER_STAGE_FRAGMENT_BIT, 0, 4};
    VkPipelineLayoutCreateInfo info{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    info.setLayoutCount = 1;
    info.pSetLayouts = &set_layout;
    info.pushConstantRangeCount = 1;
    info.pPushConstantRanges = &pc_range;
    if (!vk_ok(vkCreatePipelineLayout(im.device, &info, nullptr, &pipe_layout),
               "vkCreatePipelineLayout", error))
      return false;
    pipe_layout_map[layout_key] = pipe_layout;
  }

  const int64_t r49_tp2 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if (rt0) im.r49_layout_ns += uint64_t(r49_tp2 - r49_tp1);
  uint64_t pipe_key = draw.vertex_shader.ucode_hash * 1099511628211ull ^
                      draw.pixel_shader.ucode_hash ^
                      (uint64_t(topology) << 40) ^ (uint64_t(restart) << 41) ^
                      (uint64_t(st.blend.enable) << 42) ^
                      (uint64_t(st.depth_stencil.depth_test) << 43) ^
                      (uint64_t(st.depth_stencil.depth_write) << 44) ^
                      (uint64_t(st.depth_stencil.stencil_test) << 45) ^
                      (uint64_t(st.raster.cull_front) << 46) ^
                      (uint64_t(st.raster.cull_back) << 47) ^
                      (uint64_t(st.raster.front_cw) << 48) ^
                      rp_signature;
  // Rodada23 integrador: pipe_key usava o PONTEIRO do VkRenderPass;
  // superficies aux recriadas (LRU cap12) geravam render pass novo
  // p/ o mesmo estado = pipeline novo por superficie, leak ate OOM
  // (pipelines +470/10k draws pos-video). Compatibilidade de render
  // pass p/ pipeline = formatos/contagem de attachments (assinatura
  // acima + attachment_count misturado abaixo).
  // Estado fino entra no hash via mistura dos registradores relevantes:
  auto mix = [&](uint64_t v) { pipe_key = (pipe_key ^ v) * 1099511628211ull; };
  if (desc_dyn) mix(0x52343144ull);  // r41: pipeline c/ layout dinamico
  mix(attachment_count);
  mix(alpha_key);
  for (uint32_t i = 0; i < attachment_count; ++i) {
    const BlendState& b = blends[i];
    mix(b.src_color | (uint64_t(b.dst_color) << 8) |
        (uint64_t(b.op_color) << 16) | (uint64_t(b.src_alpha) << 24) |
        (uint64_t(b.dst_alpha) << 32) | (uint64_t(b.op_alpha) << 40) |
        (uint64_t(b.write_mask) << 48) | (uint64_t(b.enable) << 56));
  }
  mix(st.depth_stencil.depth_func | (uint64_t(st.depth_stencil.stencil_func) << 8) |
      (uint64_t(st.depth_stencil.stencil_fail) << 16) |
      (uint64_t(st.depth_stencil.stencil_zpass) << 24) |
      (uint64_t(st.depth_stencil.stencil_zfail) << 32));
  // Rodada28: estado de pipeline que faltava na chave (reuso com
  // stencil ref/mask/backface, blend constants ou frontFace de
  // viewport Y positivo errados p/ o mesmo shader+estado fino).
  {
    const auto& ds = st.depth_stencil;
    mix(uint64_t(ds.stencil_backface) |
        (uint64_t(ds.stencil_func_bf) << 8) |
        (uint64_t(ds.stencil_fail_bf) << 16) |
        (uint64_t(ds.stencil_zpass_bf) << 24) |
        (uint64_t(ds.stencil_zfail_bf) << 32) |
        (uint64_t(ds.stencil_ref) << 40) |
        (uint64_t(ds.stencil_mask) << 48) |
        (uint64_t(ds.stencil_write_mask) << 56));
    mix(uint64_t(ds.stencil_ref_bf) | (uint64_t(ds.stencil_mask_bf) << 8) |
        (uint64_t(ds.stencil_write_mask_bf) << 16) |
        (uint64_t(st.viewport.height < 0) << 24));
    uint32_t bc[4];
    std::memcpy(bc, st.blend.constant.data(), 16);
    mix(uint64_t(bc[0]) | (uint64_t(bc[1]) << 32));
    mix(uint64_t(bc[2]) | (uint64_t(bc[3]) << 32));
    for (const auto& use : draw.vertex_shader.vertex_fetches)
      mix(0xA77u + use.location);
    mix(layout_key);
    if (draw.sequence >= 250) {
      const uint64_t diag = Impl::diag_flags() & 31;
      mix(0xD1A6u + diag);
    }
  }
  mix(draw.vertex_shader.vertex_fetches.size());
  mix(draw.vertex_shader.ssbo_fetches.size() + 0x5353424full);

  const int64_t r49_tp3 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if (rt0) im.r49_pipekey_ns += uint64_t(r49_tp3 - r49_tp2);
  VkPipeline pipeline;
  auto pit = im.pipelines.find(pipe_key);
  if (pit != im.pipelines.end()) {
    pipeline = pit->second;
  } else {
    VkPipelineShaderStageCreateInfo stages[2]{};
    stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    stages[0].module = vs_mod;
    stages[0].pName = "main";
    stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stages[1].module = ps_mod;
    stages[1].pName = "main";

    std::vector<VkVertexInputBindingDescription> vb;
    std::vector<VkVertexInputAttributeDescription> va;
    for (const auto& use : draw.vertex_shader.vertex_fetches) {
      vb.push_back({use.location, 16, VK_VERTEX_INPUT_RATE_VERTEX});
      va.push_back({use.location, use.location,
                    VK_FORMAT_R32G32B32A32_SFLOAT, 0});
    }
    VkPipelineVertexInputStateCreateInfo vi{
        VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    vi.vertexBindingDescriptionCount = uint32_t(vb.size());
    vi.pVertexBindingDescriptions = vb.data();
    vi.vertexAttributeDescriptionCount = uint32_t(va.size());
    vi.pVertexAttributeDescriptions = va.data();

    VkPipelineInputAssemblyStateCreateInfo ia{
        VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    ia.topology = topology;
    ia.primitiveRestartEnable = restart ? VK_TRUE : VK_FALSE;

    VkPipelineViewportStateCreateInfo vp{
        VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    vp.viewportCount = 1;
    vp.scissorCount = 1;

    VkPipelineRasterizationStateCreateInfo rs{
        VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    rs.polygonMode = VK_POLYGON_MODE_FILL;
    rs.cullMode = ((Impl::diag_flags() & 1) && draw.sequence >= 250) ? VK_CULL_MODE_NONE
                  : (st.raster.cull_front && st.raster.cull_back)
                      ? VK_CULL_MODE_FRONT_AND_BACK
                  : st.raster.cull_front ? VK_CULL_MODE_FRONT_BIT
                  : st.raster.cull_back  ? VK_CULL_MODE_BACK_BIT
                                         : VK_CULL_MODE_NONE;
    // Guest front CW (D3D) com viewport Y negativo inverte winding no
    // framebuffer; Vulkan frontFace é em framebuffer space.
    const bool y_flipped = st.viewport.height < 0;
    const bool front_cw_fb = st.raster.front_cw != y_flipped;
    rs.frontFace = front_cw_fb ? VK_FRONT_FACE_CLOCKWISE
                               : VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rs.lineWidth = 1.0f;

    VkPipelineMultisampleStateCreateInfo ms{
        VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineDepthStencilStateCreateInfo ds{
        VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    // Diag rodada18 frente B: F1_DIAG_NO_DEPTH=1 desliga o depth test
    // p/ discriminar quad de video YUV que nao altera o RT (depth
    // func=6 GREATER_EQUAL, z=1, clear nosso=1.0).
    ds.depthTestEnable =
        (st.depth_stencil.depth_test && !((Impl::diag_flags() & 16) && draw.sequence >= 250))
            ? VK_TRUE
            : VK_FALSE;
    ds.depthWriteEnable = st.depth_stencil.depth_write ? VK_TRUE : VK_FALSE;
    ds.depthCompareOp = compare_op(st.depth_stencil.depth_func);
    ds.stencilTestEnable =
        (st.depth_stencil.stencil_test && !((Impl::diag_flags() & 2) && draw.sequence >= 250))
            ? VK_TRUE
            : VK_FALSE;
    auto stencil_state = [&](bool bf) {
      VkStencilOpState s{};
      s.failOp = stencil_op(bf ? st.depth_stencil.stencil_fail_bf
                                : st.depth_stencil.stencil_fail);
      s.passOp = stencil_op(bf ? st.depth_stencil.stencil_zpass_bf
                                : st.depth_stencil.stencil_zpass);
      s.depthFailOp = stencil_op(bf ? st.depth_stencil.stencil_zfail_bf
                                     : st.depth_stencil.stencil_zfail);
      s.compareOp = compare_op(bf ? st.depth_stencil.stencil_func_bf
                                   : st.depth_stencil.stencil_func);
      s.compareMask = bf ? st.depth_stencil.stencil_mask_bf
                         : st.depth_stencil.stencil_mask;
      s.writeMask = bf ? st.depth_stencil.stencil_write_mask_bf
                       : st.depth_stencil.stencil_write_mask;
      s.reference = bf ? st.depth_stencil.stencil_ref_bf
                       : st.depth_stencil.stencil_ref;
      return s;
    };
    ds.front = stencil_state(false);
    ds.back = stencil_state(st.depth_stencil.stencil_backface);

    bool ok = true;
    std::array<VkPipelineColorBlendAttachmentState, 4> blend_atts{};
    for (uint32_t i = 0; i < attachment_count; ++i) {
      const BlendState& b = blends[i];
      VkPipelineColorBlendAttachmentState& att = blend_atts[i];
      att.blendEnable =
          (b.enable && !((Impl::diag_flags() & 4) && draw.sequence >= 250)) ? VK_TRUE : VK_FALSE;
      att.srcColorBlendFactor = blend_factor(b.src_color, ok);
      att.dstColorBlendFactor = blend_factor(b.dst_color, ok);
      att.colorBlendOp = blend_op(b.op_color, ok);
      att.srcAlphaBlendFactor = blend_factor(b.src_alpha, ok);
      att.dstAlphaBlendFactor = blend_factor(b.dst_alpha, ok);
      att.alphaBlendOp = blend_op(b.op_alpha, ok);
      att.colorWriteMask =
          ((Impl::diag_flags() & 8) && draw.sequence >= 250) ? 0xFu : b.write_mask;
    }
    if (!ok) { error = "blend factor/op Xenos desconhecido"; return false; }
    VkPipelineColorBlendStateCreateInfo cb{
        VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    cb.attachmentCount = attachment_count;
    cb.pAttachments = blend_atts.data();
    std::memcpy(cb.blendConstants, st.blend.constant.data(), 16);

    VkDynamicState dyn[2] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo dyn_info{
        VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    dyn_info.dynamicStateCount = 2;
    dyn_info.pDynamicStates = dyn;

    VkGraphicsPipelineCreateInfo info{
        VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    info.stageCount = 2;
    info.pStages = stages;
    info.pVertexInputState = &vi;
    info.pInputAssemblyState = &ia;
    info.pViewportState = &vp;
    info.pRasterizationState = &rs;
    info.pMultisampleState = &ms;
    info.pDepthStencilState = &ds;
    info.pColorBlendState = &cb;
    info.pDynamicState = &dyn_info;
    info.layout = pipe_layout;
    info.renderPass = render_pass;
    info.subpass = 0;
    if (!vk_ok(vkCreateGraphicsPipelines(im.device, im.r50_pipe_cache, 1,
                                         &info, nullptr, &pipeline),
               "vkCreateGraphicsPipelines", error))
      return false;
    im.pipelines[pipe_key] = pipeline; ++im.r49_pipe_miss;
    im.r50_pipe_dirty = true;
    if (im.r49_pipe_miss % 16 == 0) im.r50_pipe_save_pending = true;
    // Rodada56: grava a spec p/ pre-compilar no proximo warmup.
    // Estado final ja resolvido (diag flags/viewport sign incluidos
    // nos valores Vk abaixo); pipe_key exato deste record.
    if (Impl::r56_recording()) {
      Impl::R56PipeSpec spec;
      spec.pipe_key = pipe_key;
      spec.vs_hash = draw.vertex_shader.ucode_hash;
      spec.ps_hash = draw.pixel_shader.ucode_hash;
      spec.layout_key = layout_key;
      spec.alpha_key = uint32_t(alpha_key);
      spec.topology = uint32_t(topology);
      spec.restart = restart ? 1 : 0;
      spec.attachment_count = attachment_count;
      spec.color_format = uint32_t(rp_signature);
      spec.depth_format = uint32_t(rp_signature >> 32);
      spec.desc_dyn = desc_dyn ? 1 : 0;
      spec.cull_mode = uint32_t(rs.cullMode);
      spec.front_face = uint32_t(rs.frontFace);
      spec.depth_test = ds.depthTestEnable ? 1 : 0;
      spec.depth_write = ds.depthWriteEnable ? 1 : 0;
      spec.depth_compare = uint32_t(ds.depthCompareOp);
      spec.stencil_test = ds.stencilTestEnable ? 1 : 0;
      spec.stencil_front = ds.front;
      spec.stencil_back = ds.back;
      for (uint32_t i = 0; i < attachment_count && i < 4; ++i) {
        const VkPipelineColorBlendAttachmentState& att = blend_atts[i];
        Impl::R56PipeSpec::Blend& b = spec.blends[i];
        b.enable = att.blendEnable ? 1 : 0;
        b.src_color = uint32_t(att.srcColorBlendFactor);
        b.dst_color = uint32_t(att.dstColorBlendFactor);
        b.op_color = uint32_t(att.colorBlendOp);
        b.src_alpha = uint32_t(att.srcAlphaBlendFactor);
        b.dst_alpha = uint32_t(att.dstAlphaBlendFactor);
        b.op_alpha = uint32_t(att.alphaBlendOp);
        b.write_mask = uint32_t(att.colorWriteMask);
      }
      std::memcpy(spec.blend_const, cb.blendConstants, 16);
      for (const auto& use : draw.vertex_shader.vertex_fetches)
        spec.vtx_locations.push_back(use.location);
      for (const auto& t : draw.textures)
        spec.bindings.push_back(
            {t.binding,
             uint32_t(VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER),
             uint32_t(VK_SHADER_STAGE_VERTEX_BIT |
                      VK_SHADER_STAGE_FRAGMENT_BIT)});
      for (const auto& u : draw.vertex_shader.ssbo_fetches)
        spec.bindings.push_back(
            {u.binding, uint32_t(VK_DESCRIPTOR_TYPE_STORAGE_BUFFER),
             uint32_t(VK_SHADER_STAGE_VERTEX_BIT)});
      im.r56_spec_record(spec);
    }
  }

  const int64_t rt2 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if (rt0) { im.rt_pipe_ns += uint64_t(rt2 - rt1);
    im.r49_pipecreate_ns += uint64_t(rt2 - r49_tp3); }
  // r50: save fora do pipecreate_ms (custo proprio em save_ms).
  if (im.r50_pipe_save_pending) {
    im.r50_pipe_save_pending = false;
    im.r50_pipe_cache_save("periodic16");
    im.r56_spec_flush();  // r56: junto do save periodico (kill nao perde)
  }
  // --- uploads
  // UBO: c[512] (VS+PS) sempre; +160 B de bool_loop[40] (offset 8192) quando
  // algum shader do draw usa b#/i# (v194 wiring — sem isso b#/i# liam
  // fora do buffer/zero no caminho integrado).
  const bool uses_bool_loop = draw.vertex_shader.uses_bool_loop_constants ||
                              draw.pixel_shader.uses_bool_loop_constants;
  VkDeviceSize ubo_size =
      sizeof(draw.alu_constants) +
      (uses_bool_loop ? sizeof(draw.bool_loop_constants) : 0);
  Impl::SubAlloc ubo_buf;
  // Rodada21 frente B: copia direto p/ o scratch mapeado (sem vector
  // intermediario de 8KB + segunda copia por draw). F1_RECORD_DIRECT=0
  // volta ao caminho com ubo_data (A/B mesmo binario).
  static const bool record_direct = [] {
    const char* e = std::getenv("F1_RECORD_DIRECT");
    return !e || std::strcmp(e, "0") != 0;
  }();
  if (record_direct && Impl::scratch_on()) {
    // r52b UBO range: mascara de usados calculada ANTES do suballoc
    // p/ encolher cursor+range do descriptor ao maior slot lido
    // (quantizado 1KB p/ nao explodir a chave do desc cache, que ja
    // inclui ubo_size). bool_loop (offset 8192) ou banco dinamico
    // = range cheio do banco. Mesma premissa do sparse r51b: slot
    // fora da mascara nao e lido (dynamic cobre indexacao aL).
    uint64_t r52_used[8]{};
    uint32_t r52_used_n = 0;
    for (int w = 0; w < 4; ++w) {
      r52_used[w] = draw.vertex_shader.alu_const_dynamic
                        ? ~0ull : draw.vertex_shader.alu_const_used[w];
      r52_used[4 + w] = draw.pixel_shader.alu_const_dynamic
                            ? ~0ull : draw.pixel_shader.alu_const_used[w];
      r52_used_n += uint32_t(__builtin_popcountll(r52_used[w]) +
                             __builtin_popcountll(r52_used[4 + w]));
    }
    if (Impl::r52_ubo_range_on() && !uses_bool_loop) {
      int max_slot = -1;
      for (int w = 7; w >= 0; --w) {
        if (r52_used[w]) {
          max_slot = w * 64 + 63 - __builtin_clzll(r52_used[w]);
          break;
        }
      }
      VkDeviceSize range = VkDeviceSize(max_slot + 1) * 16;
      range = (range + 1023) & ~VkDeviceSize(1023);
      if (range < 256) range = 256;
      if (range < ubo_size) ubo_size = range;
    }
    if (rt0) {
      im.r52_ubo_range_B += ubo_size;
      ++im.r52_ubo_range_n;
      if (ubo_size >= sizeof(draw.alu_constants)) ++im.r52_ubo_full_n;
    }
    if (!im.suballoc(ubo_size, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, nullptr,
                     res, ubo_buf, error))
      return false;
    uint8_t* dst = static_cast<uint8_t*>(ubo_buf.mapped);
    // r51b UBO sparse: escreve so os vec4 que VS/PS leem
    // (alu_const_used do translator; dinamico = banco inteiro do
    // stage) em runs consecutivos. Mesma premissa do fill r44c no
    // backend: slot nao usado nao e lido pelo shader (stale no
    // scratch e irrelevante). Censo r50: ~18 vec4 usados/draw de
    // 512 (const_used_vec4 2,49M/~138k prepare) = 288B vs 8KB.
    // >384 vec4 usados = memcpy cheio (runs nao compensam).
    // Rollback F1_R51_UBO_SPARSE=0 = memcpy legado exato.
    bool r51_sparse_done = false;
    if (Impl::r51_ubo_sparse_on()) {
      const uint64_t* used = r52_used;  // r52b: mascara ja calculada
      const uint32_t used_n = r52_used_n;
      if (used_n <= 384) {
        for (uint32_t w = 0; w < 8; ++w) {
          uint64_t bits = used[w];
          while (bits) {
            const uint32_t first = uint32_t(__builtin_ctzll(bits));
            uint32_t run = 1;
            while (first + run < 64 && (bits >> (first + run)) & 1ull)
              ++run;
            const uint32_t slot = w * 64 + first;
            std::memcpy(dst + slot * 16,
                        &draw.alu_constants[slot], run * 16);
            bits &= ~(((run == 64) ? ~0ull : ((1ull << run) - 1)) << first);
          }
        }
        r51_sparse_done = true;
        if (rt0) { im.r51_ubo_vec4 += used_n; ++im.r51_ubo_sparse_n; }
      }
    }
    if (!r51_sparse_done) {
      std::memcpy(dst, draw.alu_constants,
                  size_t(std::min<VkDeviceSize>(
                      ubo_size, sizeof(draw.alu_constants))));
      if (rt0) ++im.r51_ubo_full;
    }
    if (uses_bool_loop)
      std::memcpy(dst + sizeof(draw.alu_constants),
                  draw.bool_loop_constants.data(),
                  sizeof(draw.bool_loop_constants));
  } else {
    std::vector<uint8_t> ubo_data(static_cast<size_t>(ubo_size));
    std::memcpy(ubo_data.data(), draw.alu_constants,
                sizeof(draw.alu_constants));
    if (uses_bool_loop)
      std::memcpy(ubo_data.data() + sizeof(draw.alu_constants),
                  draw.bool_loop_constants.data(),
                  sizeof(draw.bool_loop_constants));
    if (!im.suballoc(ubo_size, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                     ubo_data.data(), res, ubo_buf, error))
      return false;
  }
  const int64_t r49_tu1 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if (rt0) { im.r49_ubo_ns += uint64_t(r49_tu1 - rt2); im.r49_ubo_B += ubo_size; }
  std::vector<Impl::SubAlloc> vertex_buffers;
  for (size_t loc = 0; loc < vertex_spans.size(); ++loc) {
    Impl::SubAlloc buf;
    const auto data = vertex_spans[loc];  // r53b span efetivo
    // r51b: buffer persistente por vertex_key (fora de rect list,
    // que expande vertex_data e invalida a chave).
    const uint64_t r51_key =
        (Impl::r51_vtxidx_on() && draw.packet.prim_type != 8 &&
         loc < draw.vertex_keys.size())
            ? draw.vertex_keys[loc] : 0;
    VkBuffer r51_cached = VK_NULL_HANDLE;
    if (r51_key && !data.empty())
      r51_cached = im.r51_buf_get(r51_key ^ 0x52353156ull,
                                  VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                                  data.data(), data.size() * 16, false);
    if (r51_cached) {
      buf = {r51_cached, 0, nullptr};
    } else if (!im.suballoc(data.size() * 16,
                            VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                            data.data(), res, buf, error)) {
      return false;
    }
    vertex_buffers.push_back(buf);
  }
  const int64_t r49_tu2 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if (rt0) { im.r49_vtxup_ns += uint64_t(r49_tu2 - r49_tu1);
    for (const auto& d : vertex_spans) im.r49_vtx_B += d.size()*16; }
  std::vector<Impl::SubAlloc> ssbo_buffers;
  std::vector<uint8_t> ssbo_persistent;  // r41, paralelo a ssbo_buffers
  std::vector<VkDeviceSize> ssbo_sizes;
  if (draw.ssbo_data.size() != draw.vertex_shader.ssbo_fetches.size()) {
    error = "ssbo_data nao paralelo aos ssbo_fetches do VS";
    return false;
  }
  {
    // Slots com o mesmo shared_ptr (dedup do backend) ou mesma fonte
    // lazy (addr/size/endian) sobem 1x so.
    // Rodada41: persistent = buffer do cache SSBO r36 (handle estavel
    // entre draws); suballoc no scratch = volatil (offset novo).
    struct UploadedSsbo { Impl::SubAlloc buf; bool persistent; };
    // r54b: dedup por array pequeno (slots ~2,3/draw; std::map
    // alocava no por slot unico em todo draw). >16 unicos cai no
    // map legado (raro; ssbo_fetches <= 64).
    struct UploadedEntry { uint64_t key; UploadedSsbo val; };
    UploadedEntry uploaded_buf[16];
    size_t uploaded_n = 0;
    std::map<uint64_t, UploadedSsbo> uploaded;
    for (size_t i = 0; i < draw.ssbo_data.size(); ++i) {
      const auto& data_ptr = draw.ssbo_data[i];
      const PreparedDraw::SsboSource src =
          i < draw.ssbo_sources.size() ? draw.ssbo_sources[i]
                                       : PreparedDraw::SsboSource{};
      const bool lazy = !data_ptr && src.valid;
      if (!lazy && (!data_ptr || data_ptr->empty())) {
        error = "vfetch SSBO com buffer vazio";
        return false;
      }
      const uint32_t size_dw =
          lazy ? src.size_dwords : uint32_t(data_ptr->size());
      const uint64_t key =
          lazy ? ((uint64_t(src.guest_address) << 32) |
                  (uint64_t(src.size_dwords) << 2) |
                  uint64_t(uint32_t(src.endian) & 3))
               : uint64_t(reinterpret_cast<uintptr_t>(data_ptr.get()));
      if (rt0) ++im.r49_ssbo_slots;
      UploadedSsbo* up_hit = nullptr;
      if (Impl::r54_ssbo_smallmap()) {
        for (size_t u = 0; u < uploaded_n; ++u)
          if (uploaded_buf[u].key == key) { up_hit = &uploaded_buf[u].val; break; }
        if (!up_hit && uploaded_n >= 16) {
          auto mit = uploaded.find(key);
          if (mit != uploaded.end()) up_hit = &mit->second;
        }
        if (up_hit && rt0) ++im.r54_ssbo_dedup_hit;
      } else {
        auto mit = uploaded.find(key);
        if (mit != uploaded.end()) up_hit = &mit->second;
      }
      if (!up_hit) {
        const int64_t r49_ts0 = Impl::diag_timing() ? Impl::now_ns() : 0;
        Impl::SubAlloc buf;
        const uint64_t content_key =
            i < draw.ssbo_keys.size() ? draw.ssbo_keys[i] : 0;
        if (!lazy && content_key && Impl::ssbo_cache_on()) {
          std::string cache_error;
          const VkBuffer cached = im.ssbo_cache_get(
              content_key, data_ptr->data(), size_dw * 4ull,
              cache_error);
          if (cached) { buf = {cached, 0, nullptr}; ++im.r49_ssbo_cache_hit; }
        }
        if (buf.buf) {
          // hit/admissao no cache persistente: sem upload
        } else if (!lazy) {
          if (!im.suballoc(size_dw * 4ull,
                           VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                           data_ptr->data(), res, buf, error))
            return false;
        } else if (Impl::scratch_on()) {
          // Rodada23: guest -> scratch mapeado direto + endian
          // in-place (1 copia; era read+swap no prepare e memcpy
          // aqui). Falha de leitura = erro de record nomeado.
          if (!im.ssbo_reader) {
            error = "vfetch SSBO lazy sem reader injetado";
            return false;
          }
          // r50a: buffer persistente por (chave,slot), 1 update por
          // epoch; nullptr = fallback scratch legado abaixo.
          Impl::LazySsbo* r50_lazy = nullptr;
          if (Impl::r50_lazy_persist())
            r50_lazy = im.lazy_persist_get(key, im.active_slot,
                                           size_dw * 4ull);
          if (!r50_lazy &&
              !im.suballoc(size_dw * 4ull,
                           VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, nullptr,
                           res, buf, error))
            return false;
          // Staging cacheado em chunks: swap in-place direto no
          // scratch mapeado faz read-modify-write em memoria
          // host-visible (write-combined no lavapipe: record
          // 26->92us/draw no A/B VM r23b). Ler+swap no staging e
          // memcpy write-only p/ o scratch volta ao custo legado
          // sem alloc/snapshot de 360KB por draw no prepare.
          static thread_local std::vector<uint32_t> staging;
          // r54b: chunk fused parametrizavel (default 256KB =
          // mesmo n. de chamadas ao reader guest do legado;
          // 32KB mediu pior in situ: 8x lookup fisico->guest
          // come o ganho do microbench). Legado 256KB.
          static const uint32_t r54_chunk_dw = [] {
            const char* e = std::getenv("F1_R54_LAZY_CHUNK_KB");
            long kb = e ? std::atol(e) : 256;
            if (kb < 16) kb = 16;
            if (kb > 1024) kb = 1024;
            return uint32_t(kb) * 256u;
          }();
          const uint32_t kChunkDw =
              Impl::r54_lazy_fused() ? r54_chunk_dw : 65536u;
          if (staging.size() < kChunkDw) staging.resize(kChunkDw);
          uint8_t* dst = r50_lazy
              ? static_cast<uint8_t*>(r50_lazy->mapped)
              : static_cast<uint8_t*>(buf.mapped);
          // r56b: borrow direto guest->mapped (1 passada). So
          // endian != kNone (kNone ja le direto no dst = 1 copia) e
          // tamanho >= 64KB (resolve_interval nao paga em slot
          // pequeno). Generation mudou durante a copia => descarta
          // e refaz pelo staging legado abaixo.
          bool r56_borrow_done = false;
          if (Impl::r56_lazy_borrow() && im.ssbo_borrow.borrow &&
              src.endian != Endian::kNone && size_dw >= 16384) {
            uint64_t r56_gen = 0;
            const int64_t r56_bt0 = rt0 ? Impl::now_ns() : 0;
            const uint8_t* r56_src = im.ssbo_borrow.borrow(
                im.ssbo_borrow.ctx,
                src.guest_address & 0x1FFFFFFFu, size_dw * 4ull,
                &r56_gen);
            if (rt0)
              im.r56_lazy_reader_ns +=
                  uint64_t(Impl::now_ns() - r56_bt0);
            if (!r56_src) {
              if (rt0) ++im.r56_borrow_fb;
            } else {
              const int64_t r56_st0 = rt0 ? Impl::now_ns() : 0;
              Impl::r54_swap_copy(
                  reinterpret_cast<uint32_t*>(dst),
                  reinterpret_cast<const uint32_t*>(r56_src), size_dw,
                  src.endian);
              if (rt0)
                im.r56_lazy_swap_ns +=
                    uint64_t(Impl::now_ns() - r56_st0);
              if (!im.ssbo_borrow.still_valid ||
                  im.ssbo_borrow.still_valid(im.ssbo_borrow.ctx,
                                             r56_gen)) {
                r56_borrow_done = true;
                if (rt0) {
                  ++im.r56_borrow_n;
                  im.r56_borrow_B += size_dw * 4ull;
                  ++im.r54_fused_n;
                  im.r54_fused_B += size_dw * 4ull;
                  ++im.r50_swap_fast_n;
                  im.r50_swap_fast_B += size_dw * 4ull;
                }
              } else if (rt0) {
                ++im.r56_borrow_gen_stale;
              }
            }
          }
          if (r56_borrow_done) {
            // snapshot completo no dst (borrow)
          } else if (src.endian == Endian::kNone &&
              (r50_lazy || Impl::r54_lazy_fused())) {
            if (rt0 && !r50_lazy) ++im.r54_none_direct_n;
            // Sem endian: leitura direta no mapped (1 copia).
            if (!im.ssbo_reader(
                    src.guest_address & 0x1FFFFFFFu,
                    std::span<std::byte>(
                        reinterpret_cast<std::byte*>(dst),
                        size_dw * 4ull))) {
              error = "vfetch SSBO: leitura guest fora de range (addr=0x" +
                      std::to_string(src.guest_address) + ")";
              return false;
            }
          } else {
            for (uint32_t done = 0; done < size_dw;) {
              const uint32_t n = std::min(kChunkDw, size_dw - done);
              const int64_t r56_rt0 = rt0 ? Impl::now_ns() : 0;
              const bool r56_read_ok = im.ssbo_reader(
                      (src.guest_address + done * 4u) & 0x1FFFFFFFu,
                      std::span<std::byte>(
                          reinterpret_cast<std::byte*>(staging.data()),
                          n * 4ull));
              if (rt0)
                im.r56_lazy_reader_ns +=
                    uint64_t(Impl::now_ns() - r56_rt0);
              if (!r56_read_ok) {
                error = "vfetch SSBO: leitura guest fora de range (addr=0x" +
                        std::to_string(src.guest_address) + ")";
                return false;
              }
              const int64_t r56_st0 = rt0 ? Impl::now_ns() : 0;
              if (Impl::r54_lazy_fused() &&
                  src.endian != Endian::kNone) {
                // r54b: swap-copy fundido staging->dst (sem RMW
                // no staging, sem memcpy extra).
                Impl::r54_swap_copy(
                    reinterpret_cast<uint32_t*>(dst + done * 4ull),
                    staging.data(), n, src.endian);
                if (rt0) { ++im.r54_fused_n;
                           im.r54_fused_B += n * 4ull;
                           ++im.r50_swap_fast_n;
                           im.r50_swap_fast_B += n * 4ull; }
              } else {
                if (src.endian != Endian::kNone) {
                  if (Impl::r50_swap_fast()) {
                    Impl::r50_swap_dwords(staging.data(), n, src.endian);
                    if (rt0) { ++im.r50_swap_fast_n;
                               im.r50_swap_fast_B += n * 4ull; }
                  } else {
                    for (uint32_t d = 0; d < n; ++d)
                      staging[d] = gpu_swap32(staging[d], src.endian);
                  }
                }
                std::memcpy(dst + done * 4ull, staging.data(), n * 4ull);
              }
              if (rt0)
                im.r56_lazy_swap_ns +=
                    uint64_t(Impl::now_ns() - r56_st0);
              done += n;
            }
          }
          if (r50_lazy) {
            r50_lazy->epoch_used =
                im.slot_epoch[im.active_slot & 7u];
            buf = {r50_lazy->buffer, 0, nullptr};  // persistente r41
            if (rt0) { ++im.r50_lazy_persist_n;
                       im.r50_lazy_persist_B += size_dw * 4ull; }
          }
        } else {
          // Scratch desligado (A/B legado): snapshot temporario.
          std::vector<uint32_t> tmp(size_dw);
          if (!im.ssbo_reader ||
              !im.ssbo_reader(
                  src.guest_address & 0x1FFFFFFFu,
                  std::span<std::byte>(
                      reinterpret_cast<std::byte*>(tmp.data()),
                      size_dw * 4ull))) {
            error = "vfetch SSBO lazy sem reader/leitura guest";
            return false;
          }
          if (src.endian != Endian::kNone)
            for (auto& d : tmp) d = gpu_swap32(d, src.endian);
          if (!im.suballoc(size_dw * 4ull,
                           VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, tmp.data(),
                           res, buf, error))
            return false;
        }
        // buf.buf aqui so veio do cache r36 (suballoc preenche
        // buf.mapped no scratch; legado sem scratch tambem e
        // volatil: buffer do res, destruido apos a fence).
        const bool persistent = buf.buf && !buf.mapped &&
                                Impl::scratch_on();
        if (Impl::r54_ssbo_smallmap() && uploaded_n < 16) {
          uploaded_buf[uploaded_n] = {key, UploadedSsbo{buf, persistent}};
          up_hit = &uploaded_buf[uploaded_n].val;
          ++uploaded_n;
        } else {
          up_hit = &uploaded.emplace(key, UploadedSsbo{buf, persistent})
                        .first->second;
        }
        if (rt0) { const uint64_t r49_el = uint64_t(Impl::now_ns()-r49_ts0);
          if (lazy) { im.r49_ssbo_lazy_ns += r49_el; ++im.r49_ssbo_lazy_n; im.r49_ssbo_lazy_B += size_dw*4ull; }
          else if (persistent) { im.r49_ssbo_cache_ns += r49_el; ++im.r49_ssbo_cache_n; }
          else { im.r49_ssbo_copy_ns += r49_el; ++im.r49_ssbo_copy_n; im.r49_ssbo_copy_B += size_dw*4ull; }
          if (lazy) { const uint64_t lk=(uint64_t(src.guest_address)<<32)|size_dw;
            if (im.r49_lazy_seen[lk]++) ++im.r49_lazy_repeat; }
          else if (content_key) { if (im.r49_ssbo_keys_seen[content_key]++) ++im.r49_copy_repeat; } }
      }
      ssbo_buffers.push_back(up_hit->buf);
      ssbo_persistent.push_back(up_hit->persistent ? 1 : 0);
      ssbo_sizes.push_back(size_dw * 4ull);
    }
  }
  const int64_t r49_tu3 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if (rt0) { im.r49_ssboup_ns += uint64_t(r49_tu3 - r49_tu2);
    for (auto s : ssbo_sizes) im.r49_ssbo_B += s; }
  Impl::SubAlloc index_buf;
  {
    // r51b: index_key so vale se indices expandidos == decodificados
    // (sem quad list prim13, sem rect prim8, sem reescrita restart).
    const uint32_t r51_reset = st.raster.multi_prim_ib_enable
                                   ? st.multi_prim_reset_index
                                   : UINT32_MAX;
    const bool r51_idx_ok =
        Impl::r51_vtxidx_on() && draw.index_key &&
        draw.packet.source_select == 0 && draw.packet.prim_type != 8 &&
        draw.packet.prim_type != 13 &&
        !(restart && r51_reset != UINT32_MAX) &&
        indices.size() == draw.indices.size() && !indices.empty();
    VkBuffer r51_cached = VK_NULL_HANDLE;
    if (r51_idx_ok)
      r51_cached = im.r51_buf_get(draw.index_key ^ 0x52353149ull,
                                  VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
                                  indices.data(), indices.size() * 4, true);
    if (r51_cached) {
      index_buf = {r51_cached, 0, nullptr};
    } else if (!indices.empty() &&
               !im.suballoc(indices.size() * 4,
                            VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
                            indices.data(), res, index_buf, error)) {
      return false;
    }
  }

  const int64_t rt3 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if (rt0) { im.rt_upload_ns += uint64_t(rt3 - rt2);
    im.r49_idxup_ns += uint64_t(rt3 - r49_tu3);
    im.r49_idx_B += indices.size()*4; }
  // persistent (r41): view/sampler de cache/alias/stash (handle
  // estavel entre draws); upload por draw = volatil (res destroi).
  struct TexRes {
    VkImageView view; VkSampler sampler; uint32_t binding;
    bool persistent;
  };
  // Rodada40: array fixo (tf<=32) sem alloc por draw.
  TexRes tex_res_buf[32];
  size_t tex_res_n = 0;
  struct TexResVec {
    TexRes* buf; size_t& n;
    void push_back(TexRes t) { if (n < 32) buf[n++] = t; }
    size_t size() const { return n; }
    TexRes& operator[](size_t i) { return buf[i]; }
    const TexRes& operator[](size_t i) const { return buf[i]; }
    TexRes* begin() { return buf; } TexRes* end() { return buf + n; }
    const TexRes* begin() const { return buf; }
    const TexRes* end() const { return buf + n; }
  } tex_res{tex_res_buf, tex_res_n};
  for (const auto& tex : draw.textures) {
    // Rodada45: censo por caminho (guard acumula no continue/return).
    const int64_t r45_t0 = Impl::diag_timing() ? Impl::now_ns() : 0;
    int r45_path = Impl::kTexOther;
    uint64_t r45_bytes = 0;
    struct R45TexGuard {
      Impl& im;
      int64_t t0;
      int& path;
      uint64_t& bytes;
      ~R45TexGuard() {
        ++im.r45_tex_total;
        ++im.r45_tex_n[path];
        im.r45_tex_bytes[path] += bytes;
        if (t0)
          im.r45_tex_ns[path] += uint64_t(Impl::now_ns() - t0);
        im.r45_tex_maybe_log();
      }
    } r45_guard{im, r45_t0, r45_path, r45_bytes};
    if (rt0) ++im.r49_tex_n;
    if (tex.host_alias_key) r45_path = Impl::kTexAlias;
    // Rodada31 frente A: textura alias de resolve. Copia pendente
    // gravada aqui (apos os draws anteriores do batch, antes do
    // renderpass que amostra): sem fence, sem CPU. Fonte em
    // TRANSFER_SRC (contrato pos-renderpass), alias -> SHADER_READ.
    if (tex.host_alias_key) {
      auto ait = im.host_aliases.find(tex.host_alias_key);
      if (ait == im.host_aliases.end() || !ait->second.src) {
        error = "host alias sem fonte registrada dest=0x" +
                std::to_string(tex.host_alias_key);
        return false;
      }
      auto& a = ait->second;
      if (!a.image) {
        VkImageView dummy = VK_NULL_HANDLE;
        if (!im.make_image(a.width, a.height, a.format,
                           VK_IMAGE_USAGE_SAMPLED_BIT |
                               VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                           VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, a.image,
                           a.memory, dummy, VK_IMAGE_ASPECT_COLOR_BIT,
                           error))
          return false;
        vkDestroyImageView(im.device, dummy, nullptr);
      }
      if (a.pending_copy) {
        im.end_open_rp(cmd);  // transfer fora de render pass
        VkImageMemoryBarrier barrier{
            VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
        barrier.oldLayout = a.ever_copied
                                ? VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
                                : VK_IMAGE_LAYOUT_UNDEFINED;
        barrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.image = a.image;
        barrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        barrier.srcAccessMask =
            a.ever_copied ? VK_ACCESS_SHADER_READ_BIT : 0;
        barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        vkCmdPipelineBarrier(
            cmd,
            a.ever_copied ? (VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT |
                             VK_PIPELINE_STAGE_VERTEX_SHADER_BIT)
                          : VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
            VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, nullptr, 0, nullptr, 1,
            &barrier);
        VkImageCopy copy{};
        copy.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        copy.srcOffset = {a.src_x, a.src_y, 0};
        copy.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        copy.extent = {a.width, a.height, 1};
        vkCmdCopyImage(cmd, a.src, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                       a.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1,
                       &copy);
        barrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        barrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
        vkCmdPipelineBarrier(
            cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
            VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT |
                VK_PIPELINE_STAGE_VERTEX_SHADER_BIT,
            0, 0, nullptr, 0, nullptr, 1, &barrier);
        a.pending_copy = false;
        a.ever_copied = true;
        ++im.alias_copies;
        if (im.alias_copies % 600 == 0)
          std::fprintf(stderr,
                       "R31A_ALIAS_VK copies=%llu samples=%llu dests=%zu\n",
                       (unsigned long long)im.alias_copies,
                       (unsigned long long)im.alias_samples,
                       im.host_aliases.size());
      }
      ++im.alias_samples;
      // Swizzle composto: decode daria canais [B,G,R,A] (sem
      // dest_swap) e o view legado aplicava o swizzle da fetch sobre
      // eles; a alias amostra [R,G,B,A] do RT. perm mapeia indice
      // decodificado -> indice alias.
      const uint32_t perm[4] = {2, 1, 0, 3};
      uint32_t comp_swizzle = 0;
      for (uint32_t comp = 0; comp < 4; ++comp) {
        uint32_t s = (tex.constant.swizzle >> (3 * comp)) & 7;
        if (tex.host_alias_decoded_bgra && s < 4) s = perm[s];
        comp_swizzle |= s << (3 * comp);
      }
      const uint64_t vkey =
          (uint64_t(tex.host_alias_key) << 32) |
          (uint64_t(comp_swizzle) << 12) |
          (uint64_t(tex.constant.mag_filter & 1) << 11) |
          (uint64_t(tex.constant.min_filter & 1) << 10) |
          (uint64_t(tex.constant.clamp[0] & 7) << 7) |
          (uint64_t(tex.constant.clamp[1] & 7) << 4) |
          (uint64_t(tex.constant.clamp[2] & 7) << 1) |
          uint64_t(tex.host_alias_decoded_bgra ? 1 : 0);
      auto vit = im.alias_views.find(vkey);
      if (vit == im.alias_views.end()) {
        auto swz = [&](uint32_t comp) {
          switch ((comp_swizzle >> (3 * comp)) & 7) {
            case 0: return VK_COMPONENT_SWIZZLE_R;
            case 1: return VK_COMPONENT_SWIZZLE_G;
            case 2: return VK_COMPONENT_SWIZZLE_B;
            case 3: return VK_COMPONENT_SWIZZLE_A;
            case 4: return VK_COMPONENT_SWIZZLE_ZERO;
            default: return VK_COMPONENT_SWIZZLE_ONE;
          }
        };
        VkImageViewCreateInfo vinfo{
            VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        vinfo.image = a.image;
        vinfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        vinfo.format = a.format;
        vinfo.components = {swz(0), swz(1), swz(2), swz(3)};
        vinfo.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        VkImageView view;
        if (!vk_ok(vkCreateImageView(im.device, &vinfo, nullptr, &view),
                   "vkCreateImageView(alias)", error))
          return false;
        VkSamplerCreateInfo sinfo{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        sinfo.magFilter = tex.constant.mag_filter == 1
                              ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
        sinfo.minFilter = tex.constant.min_filter == 1
                              ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
        sinfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
        sinfo.addressModeU = clamp_mode(tex.constant.clamp[0]);
        sinfo.addressModeV = clamp_mode(tex.constant.clamp[1]);
        sinfo.addressModeW = clamp_mode(tex.constant.clamp[2]);
        sinfo.minLod = 0.0f;
        sinfo.maxLod = 0.0f;  // alias so tem nivel base
        sinfo.borderColor = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
        VkSampler sampler;
        if (!vk_ok(vkCreateSampler(im.device, &sinfo, nullptr, &sampler),
                   "vkCreateSampler(alias)", error)) {
          vkDestroyImageView(im.device, view, nullptr);
          return false;
        }
        vit = im.alias_views.emplace(vkey, Impl::AliasViewSampler{view, sampler}).first;
      }
      tex_res.push_back({vit->second.view, vit->second.sampler, tex.binding,
                         true});
      if (rt0) im.r49_tex_cache_ns += uint64_t(Impl::now_ns()-r45_t0);
      continue;
    }
    // Rodada33 frente B: textura do stash de resolve. Imagem
    // persistente por dest; re-upload so na mudanca de geracao.
    // Sem espaco no LRU (tudo recente) cai p/ o upload legado abaixo
    // (imagem por draw), sem marcar a geracao como subida.
    if (tex.stash_key) {
      const auto& levels = tex.decoded ? tex.decoded->levels
                                       : tex.mip_levels;
      if (levels.empty() || levels[0].level != 0 ||
          levels[0].width != tex.constant.width ||
          levels[0].height != tex.constant.height ||
          levels[0].size() !=
              size_t(tex.constant.width) * tex.constant.height * 4) {
        error = "stash: nivel base inconsistente dest=0x" +
                std::to_string(tex.stash_key);
        return false;
      }
      const bool stash_rb_fallback =
          tex.stash_rb_swapped && !im.bgra_sampled_ok();
      const VkFormat stash_format =
          (tex.stash_rb_swapped && !stash_rb_fallback)
              ? VK_FORMAT_B8G8R8A8_UNORM : VK_FORMAT_R8G8B8A8_UNORM;
      auto sit = im.stash_images.find(tex.stash_key);
      if (sit != im.stash_images.end() &&
          (sit->second.width != tex.constant.width ||
           sit->second.height != tex.constant.height ||
           sit->second.format != stash_format)) {
        std::fprintf(stderr,
                     "R32B_STASH_RECREATE dest=0x%08x %ux%u -> %ux%u\n",
                     tex.stash_key, sit->second.width, sit->second.height,
                     tex.constant.width, tex.constant.height);
        vkDeviceWaitIdle(im.device);
        {  // r55: so sets com view/sampler desta entrada do stash
          uint64_t dead[64];
          size_t dn = 0;
          for (auto& [vk, v] : sit->second.views) {
            if (dn + 2 <= 64) {
              dead[dn++] = uint64_t(v.view);
              dead[dn++] = uint64_t(v.sampler);
            }
          }
          if (dn < sit->second.views.size() * 2)
            im.desc_cache_invalidate();
          else
            im.desc_cache_invalidate_handles(dead, dn, true);
        }
        im.stash_image_bytes -= sit->second.bytes;
        im.destroy_stash_image(sit->second);
        im.stash_images.erase(sit);
        ++im.stash_recreate;
        sit = im.stash_images.end();
      }
      if (sit == im.stash_images.end()) {
        const uint64_t bytes =
            uint64_t(tex.constant.width) * tex.constant.height * 4;
        if (bytes <= Impl::stash_max_bytes() &&
            im.stash_make_room(bytes, tex.stash_key)) {
          Impl::StashImage entry;
          entry.width = tex.constant.width;
          entry.height = tex.constant.height;
          entry.format = stash_format;
          entry.bytes = bytes;
          VkImageView dummy = VK_NULL_HANDLE;
          if (!im.make_image(entry.width, entry.height,
                             stash_format,
                             VK_IMAGE_USAGE_SAMPLED_BIT |
                                 VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                             VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, entry.image,
                             entry.memory, dummy, VK_IMAGE_ASPECT_COLOR_BIT,
                             error))
            return false;
          vkDestroyImageView(im.device, dummy, nullptr);
          sit = im.stash_images.emplace(tex.stash_key, std::move(entry))
                    .first;
          im.stash_image_bytes += bytes;
        }
      }
      if (sit != im.stash_images.end()) {
        auto& e = sit->second;
        e.last_used_draw = im.draw_counter;
        if (!e.ever_uploaded ||
            e.uploaded_generation != tex.stash_generation) {
          r45_path = Impl::kTexStashUp;
          r45_bytes = levels[0].size();  // r52a ext/rgba
          im.end_open_rp(cmd);  // transfer fora de render pass
          // r53a: nivel adotado com VkBuffer TRANSFER_SRC copia
          // direto (sem suballoc/memcpy ext->staging). O owner fica
          // retido nos DrawResources ate a fence do batch: o stash
          // pode trocar o nivel (put novo) antes do submit/fence e
          // o deleter devolveria o buffer ao pool p/ reuso com a
          // copy ainda em voo. Sem handle/env=0: staging legado.
          const bool r53_direct =
              Impl::r53_gpu_copy_on() && levels[0].ext_vk_buffer != 0 &&
              levels[0].ext_owner != nullptr;
          Impl::SubAlloc staging;
          if (!r53_direct &&
              !im.suballoc(levels[0].size(),
                           VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                           levels[0].data(), res, staging, error))
            return false;
          if (r53_direct) {
            res.keep_alive.push_back(levels[0].ext_owner);
            ++im.r53_gpu_copy_n;
            im.r53_gpu_copy_B += levels[0].size();
          } else if (levels[0].ext_data) {
            ++im.r53_staging_n;
            im.r53_staging_B += levels[0].size();
          }
          VkImageMemoryBarrier barrier{
              VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
          barrier.oldLayout = e.ever_uploaded
                                  ? VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
                                  : VK_IMAGE_LAYOUT_UNDEFINED;
          barrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
          barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
          barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
          barrier.image = e.image;
          barrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
          barrier.srcAccessMask =
              e.ever_uploaded ? VK_ACCESS_SHADER_READ_BIT : 0;
          barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
          vkCmdPipelineBarrier(
              cmd,
              e.ever_uploaded ? (VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT |
                                 VK_PIPELINE_STAGE_VERTEX_SHADER_BIT)
                              : VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
              VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, nullptr, 0, nullptr, 1,
              &barrier);
          VkBufferImageCopy copy{};
          copy.bufferOffset =
              r53_direct ? VkDeviceSize(levels[0].ext_vk_offset)
                         : staging.off;
          copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
          copy.imageExtent = {e.width, e.height, 1};
          vkCmdCopyBufferToImage(
              cmd,
              r53_direct
                  ? reinterpret_cast<VkBuffer>(
                        uintptr_t(levels[0].ext_vk_buffer))
                  : staging.buf,
              e.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &copy);
          barrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
          barrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
          barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
          barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
          vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
                               VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT |
                                   VK_PIPELINE_STAGE_VERTEX_SHADER_BIT,
                               0, 0, nullptr, 0, nullptr, 1, &barrier);
          e.ever_uploaded = true;
          e.uploaded_generation = tex.stash_generation;
          ++im.stash_uploads;
        } else {
          r45_path = Impl::kTexStashReuse;
          ++im.stash_reuse;
        }
        if ((im.stash_uploads + im.stash_reuse) % 6000 == 0)
          std::fprintf(stderr,
                       "R32B_STASH_VK uploads=%llu reuse=%llu dests=%zu "
                       "MB=%llu evict=%llu recreate=%llu\n",
                       (unsigned long long)im.stash_uploads,
                       (unsigned long long)im.stash_reuse,
                       im.stash_images.size(),
                       (unsigned long long)(im.stash_image_bytes >> 20),
                       (unsigned long long)im.stash_evict,
                       (unsigned long long)im.stash_recreate);
        const uint64_t vkey =
            (uint64_t(tex.constant.swizzle) << 12) |
            (uint64_t(tex.constant.mag_filter & 1) << 11) |
            (uint64_t(tex.constant.min_filter & 1) << 10) |
            (uint64_t(tex.constant.clamp[0] & 7) << 7) |
            (uint64_t(tex.constant.clamp[1] & 7) << 4) |
            (uint64_t(tex.constant.clamp[2] & 7) << 1) |
            (tex.stash_rb_swapped ? 1ull : 0ull);  // r48 fallback swizzle
        const bool rb_fallback = stash_rb_fallback;
        auto vit = e.views.find(vkey);
        if (vit == e.views.end()) {
          auto swz = [&](uint32_t comp) {
            switch ((tex.constant.swizzle >> (3 * comp)) & 7) {
              case 0: return rb_fallback ? VK_COMPONENT_SWIZZLE_B
                                          : VK_COMPONENT_SWIZZLE_R;
              case 1: return VK_COMPONENT_SWIZZLE_G;
              case 2: return rb_fallback ? VK_COMPONENT_SWIZZLE_R
                                          : VK_COMPONENT_SWIZZLE_B;
              case 3: return VK_COMPONENT_SWIZZLE_A;
              case 4: return VK_COMPONENT_SWIZZLE_ZERO;
              default: return VK_COMPONENT_SWIZZLE_ONE;
            }
          };
          VkImageViewCreateInfo vinfo{
              VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
          vinfo.image = e.image;
          vinfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
          vinfo.format = e.format;  // r48
          vinfo.components = {swz(0), swz(1), swz(2), swz(3)};
          vinfo.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
          VkImageView view;
          if (!vk_ok(vkCreateImageView(im.device, &vinfo, nullptr, &view),
                     "vkCreateImageView(stash)", error))
            return false;
          VkSamplerCreateInfo sinfo{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
          sinfo.magFilter = tex.constant.mag_filter == 1
                                ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
          sinfo.minFilter = tex.constant.min_filter == 1
                                ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
          sinfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
          sinfo.addressModeU = clamp_mode(tex.constant.clamp[0]);
          sinfo.addressModeV = clamp_mode(tex.constant.clamp[1]);
          sinfo.addressModeW = clamp_mode(tex.constant.clamp[2]);
          sinfo.minLod = 0.0f;
          sinfo.maxLod = 0.0f;  // stash so tem nivel base (lookup exige)
          sinfo.borderColor = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
          VkSampler sampler;
          if (!vk_ok(vkCreateSampler(im.device, &sinfo, nullptr, &sampler),
                     "vkCreateSampler(stash)", error)) {
            vkDestroyImageView(im.device, view, nullptr);
            return false;
          }
          vit = e.views.emplace(vkey, Impl::AliasViewSampler{view, sampler})
                    .first;
        }
        tex_res.push_back({vit->second.view, vit->second.sampler,
                           tex.binding, true});
        if (rt0) { im.r49_tex_stash_ns += uint64_t(Impl::now_ns()-r45_t0); ++im.r49_tex_stash_n; }
        continue;
      }
    }
    // Rodada19: níveis vêm do cache decodificado (tex.decoded) ou do
    // caminho legado (mip_levels/rgba). Hit no cache de VkImage pula
    // criação/upload inteiro; admissão só na 2ª aparição da chave.
    const std::vector<TextureLevelRgba8>& levels_src =
        tex.decoded ? tex.decoded->levels : tex.mip_levels;
    uint32_t level_count = 1;
    if (!levels_src.empty()) {
      uint32_t max_level = 0;
      for (const auto& l : levels_src) max_level = std::max(max_level, l.level);
      level_count = max_level + 1;
    }
    // Rodada35: variante view/sampler na chave (content_key estreita
    // nao inclui swizzle/clamp/filtro/LOD; entry guarda view+sampler
    // bakados, reusar com variante errada amostrar errado).
    uint64_t variant_key = uint64_t(level_count) * 1099511628211ull;
    {
      auto mix = [&variant_key](uint64_t v) {
        variant_key ^= v + 0x9e3779b97f4a7c15ull + (variant_key << 6) +
                       (variant_key >> 2);
      };
      mix(tex.constant.swizzle);
      mix(tex.constant.clamp[0] | (tex.constant.clamp[1] << 3) |
          (tex.constant.clamp[2] << 6));
      mix(tex.constant.mag_filter | (tex.constant.min_filter << 2) |
          (tex.constant.mip_filter << 4) | (tex.constant.mip_min << 6) |
          (tex.constant.mip_max << 10));
      mix(tex.stash_rb_swapped ? 0x5242ull : 0ull);  // r48 ordem R/B
      mix(tex.constant.sign[0] | (tex.constant.sign[1] << 2) |
          (tex.constant.sign[2] << 4) | (tex.constant.sign[3] << 6));
    }
    const uint64_t cache_key =
        (tex.content_key && Impl::tex_cache_on())
            ? (tex.content_key ^ variant_key)
            : 0;
    bool admit_to_cache = false;
    if (cache_key) {
      auto it = im.tex_cache.find(cache_key);
      if (it != im.tex_cache.end()) {
        r45_path = Impl::kTexVkHit;
        ++im.vk_tex_hit;
        it->second.last_used_draw = im.draw_counter;
        tex_res.push_back({it->second.view, it->second.sampler, tex.binding,
                           true});
        im.tex_cache_maybe_log();
        if (rt0) { im.r49_tex_cache_ns += uint64_t(Impl::now_ns()-r45_t0); ++im.r49_tex_cache_hit; }
        continue;
      }
      if (im.tex_seen.size() > 4096) im.tex_seen.clear();
      const uint32_t seen = im.tex_seen[cache_key]++;
      const uint64_t est_bytes =
          uint64_t(tex.constant.width) * tex.constant.height * 4 * 4 / 3;
      r45_bytes = est_bytes;
      if (Impl::diag_timing()) {
        im.r45_content_distinct[tex.content_key] = est_bytes;
      }
      // Admit1 so sem eviction (cache com folga): nao expulsa quente
      // nem paga waitIdle por textura ainda nao provada recorrente.
      const bool admit1_room =
          Impl::r45_admit1() && seen == 0 &&
          im.tex_cache.size() < Impl::vk_tex_max_entries() &&
          im.tex_cache_bytes + est_bytes <= Impl::vk_tex_max_bytes();
      if (est_bytes <= Impl::vk_tex_max_bytes() &&
          (admit1_room ||
           (seen >= 1 && im.tex_cache_make_room(est_bytes)))) {
        admit_to_cache = true;
        r45_path = Impl::kTexUpAdmit;
        ++im.vk_tex_admit;
      } else {
        ++im.vk_tex_bypass;
        if (seen == 0) {
          r45_path = Impl::kTexUpBypassFirst;
        } else {
          r45_path = Impl::kTexUpBypassRoom;
          ++im.r45_bypass_repeat;
          if (im.r45_last_room_fail == 1)
            ++im.r45_room_fail_entries;
          else if (im.r45_last_room_fail == 2)
            ++im.r45_room_fail_bytes;
          if (Impl::diag_timing())
            im.r45_bypass_distinct[cache_key] = est_bytes;
        }
      }
    } else if (!cache_key) {
      r45_path = Impl::kTexUpNoKey;
      r45_bytes = uint64_t(tex.constant.width) * tex.constant.height * 4;
    }
    // Níveis a subir (v194 wiring): cadeia do backend quando presente;
    // senão só o base (tex.rgba, caminho legado/teste manual). Níveis
    // ausentes na cadeia (base ausente/gap) são sintetizados por upscale
    // nearest do nível presente mais próximo p/ amostragem definida —
    // nunca nível UNDEFINED amostrado. Sem cópia dos níveis presentes:
    // data aponta p/ a cadeia (owned só no nível sintetizado).
    struct LevelUpload {
      uint32_t level, width, height;
      const uint8_t* data = nullptr;
      size_t size = 0;
      std::vector<uint8_t> owned;
      // r53a: nivel adotado (stash sem imagem persistente/LRU cheio)
      uint64_t vk_buffer = 0, vk_offset = 0;
      std::shared_ptr<void> owner;
    };
    std::vector<LevelUpload> uploads;
    if (!levels_src.empty()) {
      for (uint32_t level = 0; level < level_count; ++level) {
        const uint32_t w = std::max(tex.constant.width >> level, 1u);
        const uint32_t h = std::max(tex.constant.height >> level, 1u);
        const TextureLevelRgba8* found = nullptr;
        const TextureLevelRgba8* nearest = nullptr;
        for (const auto& l : levels_src) {
          if (l.level == level) found = &l;
          if (!nearest || std::abs(int(l.level) - int(level)) <
                              std::abs(int(nearest->level) - int(level)))
            nearest = &l;
        }
        LevelUpload up;
        up.level = level;
        up.width = w;
        up.height = h;
        if (found && found->width == w && found->height == h &&
            found->size() == size_t(w) * h * 4) {
          // r53a: data()/size() (ext adotado tem rgba vazio; o
          // caminho legado caia em "sem pixels" p/ nivel adotado).
          up.data = found->data();
          up.size = found->size();
          up.vk_buffer = found->ext_vk_buffer;
          up.vk_offset = found->ext_vk_offset;
          up.owner = found->ext_owner;
        } else if (nearest && !nearest->empty()) {
          up.owned.resize(size_t(w) * h * 4);
          for (uint32_t y = 0; y < h; ++y)
            for (uint32_t x = 0; x < w; ++x) {
              const uint32_t sx = std::min(x * nearest->width / w,
                                           nearest->width - 1);
              const uint32_t sy = std::min(y * nearest->height / h,
                                           nearest->height - 1);
              std::memcpy(&up.owned[(size_t(y) * w + x) * 4],
                          nearest->data() +
                              (size_t(sy) * nearest->width + sx) * 4,
                          4);
            }
          up.data = up.owned.data();
          up.size = up.owned.size();
        } else {
          error = "textura sem pixels p/ upload (binding " +
                  std::to_string(tex.binding) + ")";
          return false;
        }
        uploads.push_back(std::move(up));
      }
    } else {
      if (tex.rgba.size() !=
          size_t(tex.constant.width) * tex.constant.height * 4) {
        error = "textura base com tamanho de rgba inconsistente (binding " +
                std::to_string(tex.binding) + ")";
        return false;
      }
      LevelUpload up;
      up.level = 0;
      up.width = tex.constant.width;
      up.height = tex.constant.height;
      up.data = tex.rgba.data();
      up.size = tex.rgba.size();
      uploads.push_back(std::move(up));
    }

    VkImage image;
    VkDeviceMemory mem;
    VkImageView view;
    const bool rb_fallback =
        tex.stash_key && tex.stash_rb_swapped && !im.bgra_sampled_ok();
    const VkFormat upload_format =
        (tex.stash_key && tex.stash_rb_swapped && !rb_fallback)
            ? VK_FORMAT_B8G8R8A8_UNORM : VK_FORMAT_R8G8B8A8_UNORM;
    // r56b: swizzle calculado antes; tex_fast cria a view certa no
    // make_image (sem destroy+recreate da view identidade).
    auto swz = [&](uint32_t comp) {
      switch ((tex.constant.swizzle >> (3 * comp)) & 7) {
        case 0: return rb_fallback ? VK_COMPONENT_SWIZZLE_B
                                    : VK_COMPONENT_SWIZZLE_R;
        case 1: return VK_COMPONENT_SWIZZLE_G;
        case 2: return rb_fallback ? VK_COMPONENT_SWIZZLE_R
                                    : VK_COMPONENT_SWIZZLE_B;
        case 3: return VK_COMPONENT_SWIZZLE_A;
        case 4: return VK_COMPONENT_SWIZZLE_ZERO;
        default: return VK_COMPONENT_SWIZZLE_ONE;
      }
    };
    const VkComponentMapping r56_components{swz(0), swz(1), swz(2),
                                            swz(3)};
    const bool r56_tex_fast = Impl::r56_tex_fast();
    const int64_t r56_mt0 = rt0 ? Impl::now_ns() : 0;
    if (!im.make_image(tex.constant.width, tex.constant.height,
                       upload_format,
                       VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                       VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, image, mem, view,
                       VK_IMAGE_ASPECT_COLOR_BIT, error, level_count,
                       r56_tex_fast ? r56_components
                                    : VkComponentMapping{}))
      return false;
    if (!admit_to_cache) {
      res.images.push_back(image);
      res.memories.push_back(mem);
    }
    if (!r56_tex_fast) {
      // legado: view identidade destruida + view com swizzle
      vkDestroyImageView(im.device, view, nullptr);
      VkImageViewCreateInfo vinfo{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
      vinfo.image = image;
      vinfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
      vinfo.format = upload_format;  // r48
      vinfo.components = r56_components;
      vinfo.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, level_count, 0, 1};
      if (!vk_ok(vkCreateImageView(im.device, &vinfo, nullptr, &view),
                 "vkCreateImageView(tex)", error)) {
        if (admit_to_cache) {
          res.images.push_back(image);
          res.memories.push_back(mem);
        }
        return false;
      }
    }
    if (!admit_to_cache) res.image_views.push_back(view);
    if (rt0)
      im.r56_tex_make_ns += uint64_t(Impl::now_ns() - r56_mt0);

    // Staging único com todos os níveis concatenados + 1 copy por nível.
    size_t staging_size = 0;
    for (const auto& up : uploads) staging_size += up.size;
    std::vector<VkBufferImageCopy> copies;
    size_t staging_offset = 0;
    for (const auto& up : uploads) {
      VkBufferImageCopy copy{};
      copy.bufferOffset = staging_offset;
      copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, up.level, 0, 1};
      copy.imageExtent = {up.width, up.height, 1};
      copies.push_back(copy);
      staging_offset += up.size;
    }
    const int64_t r56_stg0 = rt0 ? Impl::now_ns() : 0;
    Impl::SubAlloc staging;
    // r53a: upload legado de 1 nivel adotado copia direto do buffer
    // (mesmo retire por DrawResources::keep_alive do caminho stash).
    const bool r53_direct =
        Impl::r53_gpu_copy_on() && uploads.size() == 1 &&
        uploads[0].vk_buffer != 0 && uploads[0].owner != nullptr;
    if (r53_direct) {
      res.keep_alive.push_back(uploads[0].owner);
      ++im.r53_gpu_copy_n;
      im.r53_gpu_copy_B += uploads[0].size;
    } else if (uploads.size() == 1 && uploads[0].owner) {
      ++im.r53_staging_n;
      im.r53_staging_B += uploads[0].size;
    }
    if (r53_direct) {
      // sem staging
    } else if (record_direct && Impl::scratch_on()) {
      if (!im.suballoc(staging_size, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                       nullptr, res, staging, error))
        return false;
      uint8_t* dst = static_cast<uint8_t*>(staging.mapped);
      size_t off = 0;
      for (const auto& up : uploads) {
        std::memcpy(dst + off, up.data, up.size);
        off += up.size;
      }
    } else {
      std::vector<uint8_t> staging_data(staging_size);
      size_t off = 0;
      for (const auto& up : uploads) {
        std::memcpy(staging_data.data() + off, up.data, up.size);
        off += up.size;
      }
      if (!im.suballoc(staging_data.size(), VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                       staging_data.data(), res, staging, error))
        return false;
    }
    for (auto& copy : copies) copy.bufferOffset += staging.off;
    if (rt0)
      im.r56_tex_stage_ns += uint64_t(Impl::now_ns() - r56_stg0);
    const int64_t r56_rec0 = rt0 ? Impl::now_ns() : 0;
    im.end_open_rp(cmd);  // transfer fora de render pass
    VkImageMemoryBarrier barrier{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
    barrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    barrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.image = image;
    barrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, level_count, 0, 1};
    barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                         VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, nullptr, 0,
                         nullptr, 1, &barrier);
    if (r53_direct) {
      copies[0].bufferOffset = VkDeviceSize(uploads[0].vk_offset);
      vkCmdCopyBufferToImage(
          cmd,
          reinterpret_cast<VkBuffer>(uintptr_t(uploads[0].vk_buffer)),
          image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, copies.data());
    } else {
      vkCmdCopyBufferToImage(cmd, staging.buf, image,
                             VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                             uint32_t(copies.size()), copies.data());
    }
    barrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    barrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
                         VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT |
                             VK_PIPELINE_STAGE_VERTEX_SHADER_BIT,
                         0, 0, nullptr, 0, nullptr, 1, &barrier);
    if (rt0)
      im.r56_tex_record_ns += uint64_t(Impl::now_ns() - r56_rec0);

    const int64_t r56_smp0 = rt0 ? Impl::now_ns() : 0;
    VkSamplerCreateInfo sinfo{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    sinfo.magFilter = tex.constant.mag_filter == 1 ? VK_FILTER_LINEAR
                                                   : VK_FILTER_NEAREST;
    sinfo.minFilter = tex.constant.min_filter == 1 ? VK_FILTER_LINEAR
                                                   : VK_FILTER_NEAREST;
    sinfo.mipmapMode = tex.constant.mip_filter == 1
                           ? VK_SAMPLER_MIPMAP_MODE_LINEAR
                           : VK_SAMPLER_MIPMAP_MODE_NEAREST;
    sinfo.addressModeU = clamp_mode(tex.constant.clamp[0]);
    sinfo.addressModeV = clamp_mode(tex.constant.clamp[1]);
    sinfo.addressModeW = clamp_mode(tex.constant.clamp[2]);
    // LOD clampado aos níveis realmente subidos, respeitando mip_min:
    // minLod = min(mip_min, último nível); maxLod = mip_max clampado em
    // [minLod, último nível] (mip_max=0 com cadeia presente = só base,
    // como o hardware; sem cadeia, 0).
    const float last_level = float(level_count - 1);
    sinfo.minLod = std::min(float(tex.constant.mip_min), last_level);
    sinfo.maxLod = std::clamp(float(tex.constant.mip_max), sinfo.minLod,
                              last_level);
    sinfo.borderColor = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
    VkSampler sampler = VK_NULL_HANDLE;
    bool r56_sampler_cached = false;
    // r56b: sampler cacheado por parametros (imutavel; LODs sao
    // inteiros por construcao -- min/max clampados a niveis).
    uint64_t r56_sampler_key = 0;
    if (r56_tex_fast && sinfo.minLod == float(int(sinfo.minLod)) &&
        sinfo.maxLod == float(int(sinfo.maxLod))) {
      r56_sampler_key =
          uint64_t(tex.constant.mag_filter & 1) |
          (uint64_t(tex.constant.min_filter & 1) << 1) |
          (uint64_t(tex.constant.mip_filter & 1) << 2) |
          (uint64_t(tex.constant.clamp[0] & 7) << 3) |
          (uint64_t(tex.constant.clamp[1] & 7) << 6) |
          (uint64_t(tex.constant.clamp[2] & 7) << 9) |
          (uint64_t(uint32_t(sinfo.minLod) & 0xFF) << 12) |
          (uint64_t(uint32_t(sinfo.maxLod) & 0xFF) << 20);
      auto sit = im.r56_sampler_cache.find(r56_sampler_key);
      if (sit != im.r56_sampler_cache.end()) {
        sampler = sit->second;
        r56_sampler_cached = true;
        if (rt0) ++im.r56_sampler_hit;
      }
    }
    if (!sampler) {
      if (!vk_ok(vkCreateSampler(im.device, &sinfo, nullptr, &sampler),
                 "vkCreateSampler", error)) {
        if (admit_to_cache) {
          res.images.push_back(image);
          res.memories.push_back(mem);
          res.image_views.push_back(view);
        }
        return false;
      }
      if (r56_sampler_key) {
        im.r56_sampler_cache.emplace(r56_sampler_key, sampler);
        r56_sampler_cached = true;
        if (rt0) ++im.r56_sampler_miss;
      }
    }
    if (rt0)
      im.r56_tex_sampler_ns += uint64_t(Impl::now_ns() - r56_smp0);
    if (admit_to_cache) {
      Impl::CachedTex entry;
      entry.sampler_cached = r56_sampler_cached;
      entry.image = image;
      entry.memory = mem;
      entry.view = view;
      entry.sampler = sampler;
      entry.bytes =
          uint64_t(tex.constant.width) * tex.constant.height * 4 * 4 / 3;
      entry.last_used_draw = im.draw_counter;
      im.tex_cache_bytes += entry.bytes;
      im.tex_cache.emplace(cache_key, entry);
    } else if (!r56_sampler_cached) {
      res.samplers.push_back(sampler);
    }
    tex_res.push_back({view, sampler, tex.binding, admit_to_cache});
    im.tex_cache_maybe_log();
    if (rt0) { im.r49_tex_upload_ns += uint64_t(Impl::now_ns()-r45_t0);
      ++im.r49_tex_vol; im.r49_tex_vol_B += uint64_t(tex.constant.width)*tex.constant.height*4; }
  }
  const int64_t rt4 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if (rt0) im.rt_tex_ns += uint64_t(rt4 - rt3);
  // descritores
  if (ssbo_buffers.size() > 64) {
    error = "ssbo_fetches > 64 nao suportado";
    return false;
  }
  const size_t ssbo_n = ssbo_buffers.size();
  // Rodada41: cache de descriptor set (F1_R41_DESC_CACHE=1; OFF =
  // alloc+update por draw como antes). Hit pula alloc+update; miss
  // aloca no pool persistente, escreve 1x e insere; bypass (handle
  // volatil/pool cheio) cai no caminho legado com layout dinamico.
  VkDescriptorSet set = VK_NULL_HANDLE;
  bool desc_cacheable = false;
  std::string_view desc_key_view;
  // r54b: chave em array de pilha (3 + tex*3 + ssbo*4; tex<=32,
  // ssbo<=64) sem push_back de vector thread_local por draw.
  // Rollback F1_R54_DESC_MEMO=0 volta ao vector legado.
  static thread_local std::vector<uint64_t> desc_key_words;
  uint64_t desc_key_stack[3 + 32 * 3 + 64 * 4];
  size_t desc_key_n = 0;
  if (desc_dyn) {
    bool tex_ok = true;
    for (size_t i = 0; i < tex_res.size(); ++i)
      if (!tex_res[i].persistent) tex_ok = false;
    // UBO/SSBO no scratch exigem scratch ligado (sem ele os buffers
    // sao do res e morrem apos a fence).
    bool ssbo_ok = Impl::scratch_on();
    for (uint8_t p : ssbo_persistent)
      if (!p) ssbo_ok = false;
    desc_cacheable = tex_ok && ssbo_ok;
    if (!desc_cacheable) {
      if (!tex_ok) ++im.desc_bypass_tex;
      else ++im.desc_bypass_ssbo;
    } else if (im.desc_cache_full ||
               im.desc_cache.size() >= Impl::kDescCacheMaxEntries) {
      ++im.desc_bypass_full;
      desc_cacheable = false;
    } else if (Impl::r54_desc_memo()) {
      auto push_word = [&](uint64_t w) { desc_key_stack[desc_key_n++] = w; };
      push_word(layout_key);
      push_word(uint64_t(ubo_buf.buf));
      push_word(uint64_t(ubo_size));
      for (size_t i = 0; i < tex_res.size(); ++i) {
        push_word(tex_res[i].binding);
        push_word(uint64_t(tex_res[i].view));
        push_word(uint64_t(tex_res[i].sampler));
      }
      for (size_t i = 0; i < ssbo_n; ++i) {
        push_word(draw.vertex_shader.ssbo_fetches[i].binding);
        push_word(uint64_t(ssbo_buffers[i].buf));
        push_word(uint64_t(ssbo_buffers[i].off));
        push_word(uint64_t(ssbo_sizes[i]));
      }
      desc_key_view = {reinterpret_cast<const char*>(desc_key_stack),
                       desc_key_n * sizeof(uint64_t)};
      if (im.r54_memo_set && im.r54_memo_n == desc_key_n &&
          std::memcmp(im.r54_memo_key, desc_key_stack,
                      desc_key_n * sizeof(uint64_t)) == 0) {
        set = im.r54_memo_set;
        ++im.desc_hit;
        if (rt0) ++im.r54_desc_memo_hit;
      } else {
        if (rt0) ++im.r54_desc_memo_miss;
        auto it = im.desc_cache.find(desc_key_view);
        if (it != im.desc_cache.end()) {
          set = it->second;
          ++im.desc_hit;
          std::memcpy(im.r54_memo_key, desc_key_stack,
                      desc_key_n * sizeof(uint64_t));
          im.r54_memo_n = desc_key_n;
          im.r54_memo_set = set;
        }
      }
    } else {
      desc_key_words.clear();
      auto push_handle = [](auto h) {
        desc_key_words.push_back(uint64_t(h));
      };
      desc_key_words.push_back(layout_key);
      push_handle(ubo_buf.buf);
      desc_key_words.push_back(uint64_t(ubo_size));
      for (size_t i = 0; i < tex_res.size(); ++i) {
        desc_key_words.push_back(tex_res[i].binding);
        push_handle(tex_res[i].view);
        push_handle(tex_res[i].sampler);
      }
      for (size_t i = 0; i < ssbo_n; ++i) {
        desc_key_words.push_back(
            draw.vertex_shader.ssbo_fetches[i].binding);
        push_handle(ssbo_buffers[i].buf);
        desc_key_words.push_back(uint64_t(ssbo_buffers[i].off));
        desc_key_words.push_back(uint64_t(ssbo_sizes[i]));
      }
      desc_key_view = {
          reinterpret_cast<const char*>(desc_key_words.data()),
          desc_key_words.size() * sizeof(uint64_t)};
      auto it = im.desc_cache.find(desc_key_view);
      if (it != im.desc_cache.end()) {
        set = it->second;
        ++im.desc_hit;
      }
    }
  }
  // Rodada40: arrays de pilha (tex<=32, ssbo<=64) sem alloc por draw.
  const int64_t r49_td1 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if (rt0) im.r49_desc_key_ns += uint64_t(r49_td1 - rt4);
  auto write_set = [&](VkDescriptorSet dst) {
    VkDescriptorBufferInfo ubo_info{
        ubo_buf.buf, desc_dyn ? VkDeviceSize(0) : ubo_buf.off, ubo_size};
    VkDescriptorImageInfo image_infos[32];
    VkDescriptorBufferInfo ssbo_infos[64];
    VkWriteDescriptorSet writes[1 + 32 + 64];
    size_t writes_n = 0;
    VkWriteDescriptorSet ubo_write{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    ubo_write.dstSet = dst;
    ubo_write.dstBinding = 0;
    ubo_write.descriptorCount = 1;
    ubo_write.descriptorType =
        desc_dyn ? VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC
                 : VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    ubo_write.pBufferInfo = &ubo_info;
    writes[writes_n++] = ubo_write;
    for (size_t i = 0; i < tex_res.size(); ++i)
      image_infos[i] = {tex_res[i].sampler, tex_res[i].view,
                        VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
    for (size_t i = 0; i < tex_res.size(); ++i) {
      VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
      w.dstSet = dst;
      w.dstBinding = tex_res[i].binding;
      w.descriptorCount = 1;
      w.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
      w.pImageInfo = &image_infos[i];
      writes[writes_n++] = w;
    }
    for (size_t i = 0; i < ssbo_n; ++i)
      ssbo_infos[i] = {ssbo_buffers[i].buf, ssbo_buffers[i].off,
                       ssbo_sizes[i]};
    for (size_t i = 0; i < ssbo_n; ++i) {
      VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
      w.dstSet = dst;
      w.dstBinding = draw.vertex_shader.ssbo_fetches[i].binding;
      w.descriptorCount = 1;
      w.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
      w.pBufferInfo = &ssbo_infos[i];
      writes[writes_n++] = w;
    }
    vkUpdateDescriptorSets(im.device, uint32_t(writes_n), writes, 0,
                           nullptr);
  };
  if (!set && desc_cacheable) {
    if (!im.desc_cache_pool) {
      // r55: pool = 2x o cap de entradas (entradas vivas + free list
      // de sets reciclaveis; sem isso free+entries estoura maxSets).
      const uint32_t r55_pool_sets =
          uint32_t(Impl::kDescCacheMaxEntries) *
          (Impl::r55_desc_selective() ? 2u : 1u);
      VkDescriptorPoolSize sizes[3] = {
          {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, r55_pool_sets},
          {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, r55_pool_sets * 16u},
          {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, r55_pool_sets * 8u}};
      VkDescriptorPoolCreateInfo pi{
          VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
      pi.maxSets = r55_pool_sets;
      pi.poolSizeCount = 3;
      pi.pPoolSizes = sizes;
      if (vkCreateDescriptorPool(im.device, &pi, nullptr,
                                 &im.desc_cache_pool) != VK_SUCCESS) {
        im.desc_cache_pool = VK_NULL_HANDLE;
        im.desc_cache_full = true;
      }
    }
    // r55: recicla set apagado do mesmo layout (write_set reescreve
    // todos os bindings do layout; pool nao vaza mais por inval).
    if (Impl::r55_desc_selective()) {
      for (size_t i = 0; i < im.r55_desc_free.size(); ++i) {
        if (im.r55_desc_free[i].layout_key != layout_key) continue;
        set = im.r55_desc_free[i].set;
        im.r55_desc_free[i] = im.r55_desc_free.back();
        im.r55_desc_free.pop_back();
        ++im.r55_desc_reused;
        break;
      }
      if (set) {
        write_set(set);
        im.desc_cache.emplace(std::string(desc_key_view), set);
        ++im.desc_miss;
        if (Impl::r54_desc_memo() && desc_key_n) {
          std::memcpy(im.r54_memo_key, desc_key_stack,
                      desc_key_n * sizeof(uint64_t));
          im.r54_memo_n = desc_key_n;
          im.r54_memo_set = set;
        }
      }
    }
    if (!set && im.desc_cache_pool) {
      VkDescriptorSetAllocateInfo alloc_info{
          VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
      alloc_info.descriptorPool = im.desc_cache_pool;
      alloc_info.descriptorSetCount = 1;
      alloc_info.pSetLayouts = &set_layout;
      if (vkAllocateDescriptorSets(im.device, &alloc_info, &set) ==
          VK_SUCCESS) {
        write_set(set);
        im.desc_cache.emplace(std::string(desc_key_view), set);
        ++im.desc_miss;
        if (Impl::r54_desc_memo() && desc_key_n) {
          std::memcpy(im.r54_memo_key, desc_key_stack,
                      desc_key_n * sizeof(uint64_t));
          im.r54_memo_n = desc_key_n;
          im.r54_memo_set = set;
        }
      } else {
        // Pool fragmentado/esgotado: bypass permanente, sem eviction
        // (set cacheado pode estar em voo).
        set = VK_NULL_HANDLE;
        im.desc_cache_full = true;
        ++im.desc_bypass_full;
      }
    } else {
      ++im.desc_bypass_full;
    }
  }
  if (!set) {
    VkDescriptorPool pool = VK_NULL_HANDLE;
    if (Impl::scratch_on()) {
      // Batch: 1 set por draw do batch (cap 128 no sink) + folga de
      // samplers/SSBO por set. Pool pequeno legado e recriado se o batch
      // ligar depois (so acontece apos flush/wait do chamador).
      // Pool do slot ativo: cabe 1 batch (batch_capacity_sets e o hint
      // por slot; minimo 128). Reset ao reutilizar o slot apos fence.
      auto& sl = im.slot();
      const uint32_t want_sets =
          im.batch_mode ? std::max(128u, im.batch_capacity_sets) : 1;
      if (sl.pool && sl.pool_max_sets < want_sets) {
        vkDestroyDescriptorPool(im.device, sl.pool, nullptr);
        sl.pool = VK_NULL_HANDLE;
        sl.pool_max_sets = 0;
        sl.desc_allocs = 0;
      }
      if (!sl.pool) {
        VkDescriptorPoolSize sizes[3] = {
            {desc_dyn ? VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC
                      : VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
             want_sets},
            {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
             im.batch_mode ? want_sets * 32u : 128u},
            {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
             im.batch_mode ? want_sets * 8u : 64u}};
        VkDescriptorPoolCreateInfo pi{
            VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
        pi.maxSets = want_sets;
        pi.poolSizeCount = 3;
        pi.pPoolSizes = sizes;
        if (!vk_ok(vkCreateDescriptorPool(im.device, &pi, nullptr,
                                          &sl.pool),
                   "vkCreateDescriptorPool(scratch)", error))
          return false;
        sl.pool_max_sets = want_sets;
      }
      pool = sl.pool;
    } else {
      VkDescriptorPoolSize pool_sizes[3] = {
          {desc_dyn ? VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC
                    : VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
           1},
          {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
           std::max<uint32_t>(uint32_t(tex_res.size()), 1)},
          {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
           std::max<uint32_t>(uint32_t(ssbo_buffers.size()), 1)}};
      VkDescriptorPoolCreateInfo pool_info{
          VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
      pool_info.maxSets = 1;
      pool_info.poolSizeCount = 3;
      pool_info.pPoolSizes = pool_sizes;
      if (!vk_ok(vkCreateDescriptorPool(im.device, &pool_info, nullptr,
                                        &res.descriptor_pool),
                 "vkCreateDescriptorPool", error))
        return false;
      pool = res.descriptor_pool;
    }
    VkDescriptorSetAllocateInfo alloc_info{
        VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
    alloc_info.descriptorPool = pool;
    alloc_info.descriptorSetCount = 1;
    alloc_info.pSetLayouts = &set_layout;
    if (!vk_ok(vkAllocateDescriptorSets(im.device, &alloc_info, &set),
               "vkAllocateDescriptorSets", error))
      return false;
    if (Impl::scratch_on()) ++im.slot().desc_allocs;
    write_set(set);
  }
  if (desc_dyn && im.draw_counter % 6000 == 0)
    std::fprintf(stderr,
        "R41_DESC_CACHE hit=%llu miss=%llu bypass_tex=%llu "
        "bypass_ssbo=%llu bypass_full=%llu entries=%zu inval=%llu\n",
        (unsigned long long)im.desc_hit,
        (unsigned long long)im.desc_miss,
        (unsigned long long)im.desc_bypass_tex,
        (unsigned long long)im.desc_bypass_ssbo,
        (unsigned long long)im.desc_bypass_full, im.desc_cache.size(),
        (unsigned long long)im.desc_invalidations);

  const int64_t rt5 = Impl::diag_timing() ? Impl::now_ns() : 0;
  if (rt0) { im.rt_desc_ns += uint64_t(rt5 - rt4);
    im.r49_desc_write_ns += uint64_t(rt5 - r49_td1); }
  // --- render pass + draw
  std::array<VkClearValue, 5> clears{};
  for (uint32_t i = 0; i < attachment_count; ++i)
    clears[i].color = {{clear_color[0], clear_color[1], clear_color[2],
                        clear_color[3]}};
  clears[attachment_count].depthStencil = {clear_depth, 0};
  // loadOp do render pass do chamador decide clear real; p/ host RT criado
  // aqui loadOp=LOAD, então clear explícito via vkCmdClearAttachments.
  VkRenderPassBeginInfo begin{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO};
  begin.renderPass = render_pass;
  begin.framebuffer = framebuffer;
  begin.renderArea = {{0, 0}, extent};
  begin.clearValueCount = attachment_count + 1;
  begin.pClearValues = clears.data();
  // Rodada35 RP merge: mesmo alvo/cmd mantem o render pass aberto
  // (begin/end por draw = tile flush TBDR + custo lavapipe; batch
  // medio 16 draws). Clear continua via ClearAttachments dentro.
  const auto open_it = im.open_rps.find(cmd);
  const bool rp_reuse = Impl::rp_merge_on() && im.batch_mode &&
      open_it != im.open_rps.end() && open_it->second.pass == render_pass &&
      open_it->second.fb == framebuffer &&
      open_it->second.extent.width == extent.width &&
      open_it->second.extent.height == extent.height;
  if (rp_reuse) {
    ++im.rp_merged;
  } else {
    im.end_open_rp(cmd);
    vkCmdBeginRenderPass(cmd, &begin, VK_SUBPASS_CONTENTS_INLINE);
    ++im.rp_begun;
    if (Impl::rp_merge_on() && im.batch_mode)
      im.open_rps[cmd] = {render_pass, framebuffer, extent};
  }
  if (clear) {
    std::array<VkClearAttachment, 5> atts{};
    uint32_t att_count = 0;
    for (uint32_t i = 0; i < attachment_count; ++i) {
      if (!(clear_mask & (1u << i))) continue;
      atts[att_count].aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
      atts[att_count].colorAttachment = i;
      atts[att_count].clearValue = clears[i];
      ++att_count;
    }
    atts[att_count].aspectMask =
        VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
    atts[att_count].clearValue = clears[attachment_count];
    ++att_count;
    VkClearRect rect{{{0, 0}, extent}, 0, 1};
    vkCmdClearAttachments(cmd, att_count, atts.data(), 1, &rect);
  }
  vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
  if (alpha_test)
    vkCmdPushConstants(cmd, pipe_layout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, 4,
                       &st.raster.alpha_ref);
  VkViewport viewport;
  if (st.viewport.width != 0 && st.viewport.height != 0) {
    viewport = {st.viewport.x, st.viewport.y, st.viewport.width,
                st.viewport.height, st.viewport.min_depth,
                st.viewport.max_depth};
  } else {
    viewport = {0, 0, float(extent.width), float(extent.height), 0, 1};
  }
  vkCmdSetViewport(cmd, 0, 1, &viewport);
  VkRect2D scissor;
  if (st.scissor.width && st.scissor.height) {
    scissor.offset = {st.scissor.x, st.scissor.y};
    scissor.extent = {std::min(st.scissor.width, extent.width),
                      std::min(st.scissor.height, extent.height)};
  } else {
    scissor = {{0, 0}, extent};
  }
  vkCmdSetScissor(cmd, 0, 1, &scissor);
  // Rodada41: offset dinamico do UBO (binding 0 dinamico; base 0 no
  // descriptor). OFF = bind legado sem offset dinamico.
  const uint32_t ubo_dyn_offset = uint32_t(ubo_buf.off);
  vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipe_layout, 0,
                          1, &set, desc_dyn ? 1u : 0u,
                          desc_dyn ? &ubo_dyn_offset : nullptr);
  if (!vertex_buffers.empty()) {
    std::vector<VkBuffer> bufs;
    std::vector<VkDeviceSize> offsets;
    for (const auto& v : vertex_buffers) {
      bufs.push_back(v.buf);
      offsets.push_back(v.off);
    }
    vkCmdBindVertexBuffers(cmd, 0, uint32_t(bufs.size()), bufs.data(),
                           offsets.data());
  }
  if (index_buf.buf) {
    vkCmdBindIndexBuffer(cmd, index_buf.buf, index_buf.off,
                         VK_INDEX_TYPE_UINT32);
    vkCmdDrawIndexed(cmd, uint32_t(indices.size()), 1, 0,
                     int32_t(st.indx_offset), 0);
  } else {
    vkCmdDraw(cmd, draw.packet.num_indices, 1, st.indx_offset, 0);
  }
  if (!Impl::rp_merge_on() || !im.batch_mode) vkCmdEndRenderPass(cmd);
  // Com merge o RP fica aberto; flush do chamador fecha via
  // end_open_render_pass antes do submit.
  if (rt0) {
    im.rt_cmd_ns += uint64_t(Impl::now_ns() - rt5);
    if (im.draw_counter % 6000 == 0)
      std::fprintf(stderr,
          "DIAG_TIMING_RECORD draws=%llu expand_ms=%llu pipe_ms=%llu "
          "upload_ms=%llu tex_ms=%llu desc_ms=%llu cmd_ms=%llu\n",
          (unsigned long long)im.draw_counter,
          (unsigned long long)(im.rt_expand_ns / 1000000),
          (unsigned long long)(im.rt_pipe_ns / 1000000),
          (unsigned long long)(im.rt_upload_ns / 1000000),
          (unsigned long long)(im.rt_tex_ns / 1000000),
          (unsigned long long)(im.rt_desc_ns / 1000000),
          (unsigned long long)(im.rt_cmd_ns / 1000000));
    if (im.draw_counter % 6000 == 0) std::fprintf(stderr,
        "R49_RECORD_SUB draws=%llu module_ms=%llu/%llu layout_ms=%llu/%llu pipekey_ms=%llu pipecreate_ms=%llu/%llu "
        "ubo_ms=%llu/%lluMB vtxup_ms=%llu/%lluMB ssboup_ms=%llu/%lluMB/%llu idxup_ms=%llu/%lluMB "
        "tex_n=%llu tex_stash_ms=%llu/%llu tex_cache_ms=%llu/%llu tex_upload_ms=%llu/%llu/%lluMB "
        "ssbo_cache_ms=%llu/%llu ssbo_lazy_ms=%llu/%llu/%lluMB ssbo_copy_ms=%llu/%llu/%lluMB slots=%llu desc_key_ms=%llu desc_write_ms=%llu vkssbo[hit=%llu admit=%llu evict=%llu entries=%zu MB=%llu] distinct_key=%zu copy_repeat=%llu distinct_lazy=%zu lazy_repeat=%llu "
          "r53[gpu_copy=%llu/%lluMB staging_ext=%llu/%lluMB] "
          "r50_lazy[persist=%llu/%lluMB epoch_repeat=%llu first_skip=%llu fallback=%llu admit=%llu evict=%llu entries=%zu MB=%llu swap_fast=%llu/%lluMB] r54[fused=%llu/%lluMB none_direct=%llu memo_hit=%llu memo_miss=%llu dedup_hit=%llu] r50pipe[state=%d saves=%llu save_ms=%llu loaded_KB=%llu saved_KB=%llu] "
          "r56[borrow=%llu/%lluMB fb=%llu gen=%llu reader_ms=%llu swap_ms=%llu texmake_ms=%llu texstage_ms=%llu texrec_ms=%llu texsamp_ms=%llu samphit=%llu sampmiss=%llu ssbohit_ms=%llu ssboadmit_ms=%llu]\n",
        (unsigned long long)im.draw_counter,
        (unsigned long long)(im.r49_module_ns/1000000),(unsigned long long)im.r49_module_miss,
        (unsigned long long)(im.r49_layout_ns/1000000),(unsigned long long)im.r49_layout_miss,
        (unsigned long long)(im.r49_pipekey_ns/1000000),
        (unsigned long long)(im.r49_pipecreate_ns/1000000),(unsigned long long)im.r49_pipe_miss,
        (unsigned long long)(im.r49_ubo_ns/1000000),(unsigned long long)(im.r49_ubo_B/1048576),
        (unsigned long long)(im.r49_vtxup_ns/1000000),(unsigned long long)(im.r49_vtx_B/1048576),
        (unsigned long long)(im.r49_ssboup_ns/1000000),(unsigned long long)(im.r49_ssbo_B/1048576),
        (unsigned long long)im.r49_ssbo_cache_hit,
        (unsigned long long)(im.r49_idxup_ns/1000000),(unsigned long long)(im.r49_idx_B/1048576),
        (unsigned long long)im.r49_tex_n,
        (unsigned long long)(im.r49_tex_stash_ns/1000000),(unsigned long long)im.r49_tex_stash_n,
        (unsigned long long)(im.r49_tex_cache_ns/1000000),(unsigned long long)im.r49_tex_cache_hit,
        (unsigned long long)(im.r49_tex_upload_ns/1000000),(unsigned long long)im.r49_tex_vol,
        (unsigned long long)(im.r49_tex_vol_B/1048576),
        (unsigned long long)(im.r49_ssbo_cache_ns/1000000),(unsigned long long)im.r49_ssbo_cache_n,
        (unsigned long long)(im.r49_ssbo_lazy_ns/1000000),(unsigned long long)im.r49_ssbo_lazy_n,
        (unsigned long long)(im.r49_ssbo_lazy_B/1048576),
        (unsigned long long)(im.r49_ssbo_copy_ns/1000000),(unsigned long long)im.r49_ssbo_copy_n,
        (unsigned long long)(im.r49_ssbo_copy_B/1048576),
        (unsigned long long)im.r49_ssbo_slots,
        (unsigned long long)(im.r49_desc_key_ns/1000000),
        (unsigned long long)(im.r49_desc_write_ns/1000000),
        (unsigned long long)im.vk_ssbo_hit,(unsigned long long)im.vk_ssbo_admit,
        (unsigned long long)im.vk_ssbo_evict, im.ssbo_cache.size(),
        (unsigned long long)(im.ssbo_cache_bytes/1048576),
        im.r49_ssbo_keys_seen.size(), (unsigned long long)im.r49_copy_repeat,
        im.r49_lazy_seen.size(), (unsigned long long)im.r49_lazy_repeat,
          (unsigned long long)im.r53_gpu_copy_n,
          (unsigned long long)(im.r53_gpu_copy_B/1048576),
          (unsigned long long)im.r53_staging_n,
          (unsigned long long)(im.r53_staging_B/1048576),
          (unsigned long long)im.r50_lazy_persist_n,
          (unsigned long long)(im.r50_lazy_persist_B/1048576),
          (unsigned long long)im.r50_lazy_epoch_repeat,
          (unsigned long long)im.r50_lazy_first_skip,
          (unsigned long long)im.r50_lazy_fallback,
          (unsigned long long)im.r50_lazy_admit,
          (unsigned long long)im.r50_lazy_evict, im.lazy_ssbo.size(),
          (unsigned long long)(im.lazy_ssbo_bytes/1048576),
          (unsigned long long)im.r50_swap_fast_n,
          (unsigned long long)(im.r50_swap_fast_B/1048576),
          (unsigned long long)im.r54_fused_n,
          (unsigned long long)(im.r54_fused_B / 1048576),
          (unsigned long long)im.r54_none_direct_n,
          (unsigned long long)im.r54_desc_memo_hit,
          (unsigned long long)im.r54_desc_memo_miss,
          (unsigned long long)im.r54_ssbo_dedup_hit,
          im.r50_pipe_state, (unsigned long long)im.r50_pipe_saves,
          (unsigned long long)(im.r50_pipe_save_ns / 1000000),
          (unsigned long long)(im.r50_pipe_loaded_B / 1024),
          (unsigned long long)(im.r50_pipe_saved_B / 1024),
          (unsigned long long)im.r56_borrow_n,
          (unsigned long long)(im.r56_borrow_B / 1048576),
          (unsigned long long)im.r56_borrow_fb,
          (unsigned long long)im.r56_borrow_gen_stale,
          (unsigned long long)(im.r56_lazy_reader_ns / 1000000),
          (unsigned long long)(im.r56_lazy_swap_ns / 1000000),
          (unsigned long long)(im.r56_tex_make_ns / 1000000),
          (unsigned long long)(im.r56_tex_stage_ns / 1000000),
          (unsigned long long)(im.r56_tex_record_ns / 1000000),
          (unsigned long long)(im.r56_tex_sampler_ns / 1000000),
          (unsigned long long)im.r56_sampler_hit,
          (unsigned long long)im.r56_sampler_miss,
          (unsigned long long)(im.r56_ssbo_hit_ns / 1000000),
          (unsigned long long)(im.r56_ssbo_admit_ns / 1000000));
      // r51b census upload evitado + RSS caps (bytes residentes dos
      // caches/scratch do renderer; tetos: tex 192/128MB env,
      // stash 256/64MB env, vkssbo 256/64MB, lazy 512/64MB env,
      // r51 vtxidx 256/16MB env, scratch 8 slots sem teto proprio
      // alem do maior batch — cap so cresce, nunca encolhe).
      if (im.draw_counter % 6000 == 0) {
        uint64_t scratch_cap = 0, scratch_cursor_max = 0;
        for (const auto& sl : im.scratch_slots) {
          scratch_cap += sl.cap;
          scratch_cursor_max = std::max<uint64_t>(scratch_cursor_max,
                                                  sl.cursor);
        }
        std::fprintf(stderr,
          "R51_RECORD draws=%llu vtx[hit=%llu admit=%llu bypass=%llu] "
          "idx[hit=%llu admit=%llu bypass=%llu] evict=%llu "
          "saved_MB=%llu copied_MB=%llu entries=%zu MB=%llu "
          "ubo[sparse=%llu vec4=%llu full=%llu] "
          "rss_caps[scratch_MB=%llu tex_MB=%llu vkssbo_MB=%llu "
          "lazy_MB=%llu stash_MB=%llu r51_MB=%llu]\n",
          (unsigned long long)im.draw_counter,
          (unsigned long long)im.r51_vtx_hit,
          (unsigned long long)im.r51_vtx_admit,
          (unsigned long long)im.r51_vtx_bypass,
          (unsigned long long)im.r51_idx_hit,
          (unsigned long long)im.r51_idx_admit,
          (unsigned long long)im.r51_idx_bypass,
          (unsigned long long)im.r51_buf_evict,
          (unsigned long long)(im.r51_saved_B >> 20),
          (unsigned long long)(im.r51_copied_B >> 20),
          im.r51_buf_cache.size(),
          (unsigned long long)(im.r51_buf_bytes >> 20),
          (unsigned long long)im.r51_ubo_sparse_n,
          (unsigned long long)im.r51_ubo_vec4,
          (unsigned long long)im.r51_ubo_full,
          (unsigned long long)(scratch_cap >> 20),
          (unsigned long long)(im.tex_cache_bytes >> 20),
          (unsigned long long)(im.ssbo_cache_bytes >> 20),
          (unsigned long long)(im.lazy_ssbo_bytes >> 20),
          (unsigned long long)(im.stash_image_bytes >> 20),
          (unsigned long long)(im.r51_buf_bytes >> 20));
        uint64_t retired_cap = 0, peak_max = 0;
        for (const auto& sl : im.scratch_slots) {
          for (const auto& r : sl.retired) retired_cap += r.cap;
          peak_max = std::max<uint64_t>(peak_max, sl.cursor_peak);
        }
        std::fprintf(stderr,
          "R52_RECORD draws=%llu scratch[cap_MB=%llu retired_MB=%llu "
          "cursor_max_MB=%llu peak_MB=%llu grows=%llu fine=%llu "
          "overflow=%llu/%lluMB] ubo_range[avg_B=%llu full=%llu/%llu] "
          "desc[hit=%llu miss=%llu inval=%llu entries=%zu "
          "r55[sel_calls=%llu sel_erased=%llu reused=%llu free=%zu "
          "quar=%zu]]\n",
          (unsigned long long)im.draw_counter,
          (unsigned long long)(scratch_cap >> 20),
          (unsigned long long)(retired_cap >> 20),
          (unsigned long long)(scratch_cursor_max >> 20),
          (unsigned long long)(peak_max >> 20),
          (unsigned long long)im.scratch_grows,
          (unsigned long long)im.r52_grows_fine,
          (unsigned long long)im.r52_overflow_n,
          (unsigned long long)(im.r52_overflow_B >> 20),
          (unsigned long long)(im.r52_ubo_range_n
                                   ? im.r52_ubo_range_B / im.r52_ubo_range_n
                                   : 0),
          (unsigned long long)im.r52_ubo_full_n,
          (unsigned long long)im.r52_ubo_range_n,
          (unsigned long long)im.desc_hit,
          (unsigned long long)im.desc_miss,
          (unsigned long long)im.desc_invalidations,
          im.desc_cache.size(),
          (unsigned long long)im.r55_desc_sel_calls,
          (unsigned long long)im.r55_desc_sel_erased,
          (unsigned long long)im.r55_desc_reused,
          im.r55_desc_free.size(), im.r55_desc_quarantine.size());
      }
  }
  return true;
}

}  // namespace xenos_draw
