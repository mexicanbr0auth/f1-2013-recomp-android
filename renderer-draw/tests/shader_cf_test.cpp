// Teste CF do tradutor Xenos->SPIR-V: ucode montado à mão exercitando
// cond_exec (bool/predicado, invertido, *_end), loop (count/start/step,
// repeat, break predicado, aninhado com restore de aL), cond_call/return,
// cond_jmp, endereçamento relativo (temp src/dest +aL, const +aL/+a0 via
// maxa/maxas, fetch dest relativo) e rejeições nomeadas.
// Renderiza em Vulkan (lavapipe) com readback de pixel; sem device sai 77.
// Uso: shader_cf_test [dir p/ escrever .spv p/ spirv-val]
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#include "xenos_draw/xenos_draw.h"
#include <vulkan/vulkan.h>

using namespace xenos_draw;

static int failures = 0;
#define CHECK(cond, ...)                                        \
  do {                                                          \
    if (!(cond)) {                                              \
      std::fprintf(stderr, "FAIL %s:%d: ", __FILE__, __LINE__); \
      std::fprintf(stderr, __VA_ARGS__);                        \
      std::fprintf(stderr, "\n");                               \
      ++failures;                                               \
    }                                                           \
  } while (0)

// ---------------------------------------------------------- mini-assembler
struct Src {
  uint32_t reg = 0;
  bool temp = false;
  uint32_t swiz = 0;
  bool neg = false;
};
static Src temp_src(uint32_t r, uint32_t swiz = 0) { return {r, true, swiz, false}; }
static Src temp_rel_src(uint32_t r) { return {r | 0x40, true, 0, false}; }
static Src const_src(uint32_t c, uint32_t swiz = 0) { return {c, false, swiz, false}; }

struct Alu {
  uint32_t vec_opc = 0, dest = 0, vec_mask = 0xF;
  bool is_export = false, dest_rel = false;
  uint32_t sca_opc = 50, sca_dest = 0, sca_mask = 0;
  bool sca_dest_rel = false;
  bool abs_const = false;
  bool pred = false, pred_cond = true;
  bool const_use_a0 = false, const0_rel = false, const1_rel = false;
  Src src[3] = {const_src(1), const_src(1), const_src(1)};
  std::array<uint32_t, 3> encode() const {
    std::array<uint32_t, 3> w{};
    w[0] = dest | (dest_rel ? 1u << 6 : 0) | (abs_const ? 1u << 7 : 0) |
           (sca_dest << 8) |
           (sca_dest_rel ? 1u << 14 : 0) | (is_export ? 1u << 15 : 0) |
           (vec_mask << 16) | (sca_mask << 20) | (sca_opc << 26);
    w[1] = src[2].swiz | (src[1].swiz << 8) | (src[0].swiz << 16) |
           (src[2].neg ? 1u << 24 : 0) | (src[1].neg ? 1u << 25 : 0) |
           (src[0].neg ? 1u << 26 : 0) | (pred_cond ? 1u << 27 : 0) |
           (pred ? 1u << 28 : 0) | (const_use_a0 ? 1u << 29 : 0) |
           (const1_rel ? 1u << 30 : 0) | (const0_rel ? 1u << 31 : 0);
    w[2] = src[2].reg | (src[1].reg << 8) | (src[0].reg << 16) |
           (vec_opc << 24) | (src[2].temp ? 1u << 29 : 0) |
           (src[1].temp ? 1u << 30 : 0) | (src[0].temp ? 1u << 31 : 0);
    return w;
  }
};
// add dest, src1, src2 (c1 = 0 nos testes)
static Alu add_to(uint32_t dest, Src s1, Src s2) {
  Alu a;
  a.dest = dest;
  a.src[0] = s1;
  a.src[1] = s2;
  return a;
}
static Alu add_export(uint32_t dest, Src s1) {
  Alu a = add_to(dest, s1, const_src(1));
  a.is_export = true;
  return a;
}
// setp_eq a partir de reg.x (escalar mask 0: só efeito no p0)
static Alu setp_eq_from(uint32_t reg, bool is_temp) {
  Alu a;
  a.dest = 5;
  a.vec_mask = 0;
  a.sca_opc = 27;
  a.sca_dest = 5;
  a.sca_mask = 0;
  a.src[2] = is_temp ? temp_src(reg, 0x40) : const_src(reg, 0x40);
  return a;
}
// mulsc/addsc/subsc (42-47): a = c[const_idx].comp[const_comp],
// b = r[temp_reg].comp[temp_comp]. Bit0 do opcode = bit0 do temp;
// src3_sel = bit1 do temp; src3_swiz = temp_comp | (temp&0x3C) |
// ((const_comp-3)&3)<<6. Vetorial desligado (mask 0).
static Alu scalar_const_op(uint32_t opc, uint32_t const_idx,
                           uint32_t const_comp, uint32_t temp_reg,
                           uint32_t temp_comp, uint32_t sca_dest,
                           uint32_t sca_mask, bool neg = false,
                           bool abs_const = false) {
  Alu a;
  a.dest = 5;
  a.vec_mask = 0;
  a.sca_opc = opc;
  a.sca_dest = sca_dest;
  a.sca_mask = sca_mask;
  a.abs_const = abs_const;
  a.src[2].reg = const_idx;
  a.src[2].temp = (temp_reg >> 1) & 1;
  a.src[2].swiz = (temp_comp & 3) | (temp_reg & 0x3Cu) |
                  (((const_comp + 1) & 3) << 6);
  a.src[2].neg = neg;
  return a;
}
// escalar comum (src3 = constante, a=.w b=.x com swiz 0)
static Alu scalar_op_const(uint32_t opc, uint32_t const_idx,
                           uint32_t sca_dest, uint32_t sca_mask) {
  Alu a;
  a.dest = 5;
  a.vec_mask = 0;
  a.sca_opc = opc;
  a.sca_dest = sca_dest;
  a.sca_mask = sca_mask;
  a.src[2] = const_src(const_idx, 0);
  return a;
}
static std::array<uint32_t, 3> vfetch_instr(uint32_t dst, bool dst_rel) {
  const uint32_t dst_swiz = 0 | (1 << 3) | (2 << 6) | (3 << 9);
  std::array<uint32_t, 3> w{};
  w[0] = (dst << 12) | (dst_rel ? 1u << 18 : 0) | (1u << 19);
  w[1] = dst_swiz | (1u << 13) | (57u << 16);  // 32_32_32_FLOAT
  w[2] = 3;                                    // stride dwords
  return w;
}

// vfetch com formato/vf/src configuraveis (rodada16: calculado -> SSBO)
static std::array<uint32_t, 3> vfetch_fmt(uint32_t dst, uint32_t format,
                                          uint32_t vf_index, uint32_t stride,
                                          uint32_t src_reg = 0) {
  const uint32_t dst_swiz = 0 | (1 << 3) | (2 << 6) | (3 << 9);
  std::array<uint32_t, 3> w{};
  w[0] = (src_reg << 5) | (dst << 12) | ((vf_index / 3) << 20) |
         ((vf_index % 3) << 25);
  w[1] = dst_swiz | (1u << 13) | (format << 16);
  w[2] = stride;
  return w;
}

// getGradients (fetch opcode 18, rodada17): encoding do shader real
// do F1 (50082012 1f1ff688 00000000 = dst r2, src r0.xy, tf0).
// src_swiz: a em bits26-27, b em bits28-29 (3o campo repete b, como
// no ucode real: 20 = a=x, b=y).
static std::array<uint32_t, 3> get_gradients_instr(uint32_t dst,
                                                   uint32_t src_reg,
                                                   uint32_t a, uint32_t b) {
  const uint32_t dst_swiz = 0 | (1 << 3) | (2 << 6) | (3 << 9);
  const uint32_t src_swiz = a | (b << 2) | (b << 4);
  std::array<uint32_t, 3> w{};
  w[0] = 18 | (src_reg << 5) | (dst << 12) | (src_swiz << 26);
  w[1] = dst_swiz | (0x1f1ffu << 12);  // filtros use-const, como o real
  w[2] = 0;
  return w;
}

struct Prog {
  struct Cf {
    uint32_t op, w0 = 0, w1 = 0;
    int exec_code = -1, exec_count = 0;
    uint32_t sequence = 0;
    std::string target_label;  // patch w0[12:0]
  };
  std::vector<Cf> cfs;
  std::vector<std::array<uint32_t, 3>> code;
  std::map<std::string, uint32_t> labels;

  int add_code(std::array<uint32_t, 3> instr) {
    code.push_back(instr);
    return int(code.size()) - 1;
  }
  int add_alu(const Alu& a) { return add_code(a.encode()); }
  void label(const std::string& name) { labels[name] = uint32_t(cfs.size()); }
  void cf(uint32_t op, uint32_t w0 = 0, uint32_t w1 = 0,
          const std::string& target = "") {
    cfs.push_back({op, w0, w1, -1, 0, 0, target});
  }
  // exec-family: code_idxs contíguos; fetch_flags bit k = fetch
  void exec(uint32_t op, std::vector<int> code_idxs, uint32_t fetch_flags = 0,
            uint32_t w1 = 0) {
    Cf c;
    c.op = op;
    c.w1 = w1;
    c.exec_code = code_idxs.empty() ? 0 : code_idxs[0];
    c.exec_count = int(code_idxs.size());
    for (size_t k = 0; k < code_idxs.size(); ++k)
      if (fetch_flags & (1u << k)) c.sequence |= 1u << (2 * k);
    cfs.push_back(c);
  }
  static uint32_t bool_w1(uint32_t bool_addr, bool cond) {
    return (bool_addr << 2) | (cond ? 1u << 10 : 0);
  }
  static uint32_t pred_w1(bool cond) { return cond ? 1u << 10 : 0; }
  void loop_start(uint32_t loop_id, bool repeat, const std::string& skip) {
    cf(7, (repeat ? 1u << 13 : 0) | (loop_id << 16), 0, skip);
  }
  void loop_end(uint32_t loop_id, const std::string& body,
                bool pred_break = false, bool break_cond = true) {
    cf(8, (loop_id << 16) | (pred_break ? 1u << 21 : 0),
       pred_break && break_cond ? 1u << 10 : 0, body);
  }
  // kind: 0 incondicional, 1 bool, 2 predicado
  void cond_call(int kind, uint32_t bool_addr, bool cond,
                 const std::string& target) {
    const uint32_t w0 = kind == 0 ? 1u << 13 : kind == 2 ? 1u << 14 : 0;
    cf(9, w0, kind == 1 ? bool_w1(bool_addr, cond) : pred_w1(cond), target);
  }
  void cond_jmp(int kind, uint32_t bool_addr, bool cond,
                const std::string& target) {
    const uint32_t w0 = kind == 0 ? 1u << 13 : kind == 2 ? 1u << 14 : 0;
    cf(11, w0, kind == 1 ? bool_w1(bool_addr, cond) : pred_w1(cond), target);
  }

  std::vector<uint32_t> assemble() const {
    const uint32_t pairs = uint32_t((cfs.size() + 1) / 2);
    std::vector<uint32_t> out;
    auto cf_words = [&](const Cf& c, uint32_t& w0, uint32_t& w1) {
      w0 = c.w0;
      w1 = c.w1;
      if (c.exec_count >= 0 &&
          ((c.op >= 1 && c.op <= 6) || c.op == 13 || c.op == 14)) {
        w0 = (pairs + uint32_t(c.exec_code)) | (uint32_t(c.exec_count) << 12) |
             (c.sequence << 16);
      }
      if (!c.target_label.empty()) {
        auto it = labels.find(c.target_label);
        const uint32_t target = it == labels.end() ? 0 : it->second;
        w0 = (w0 & ~0x1FFFu) | target;
      }
    };
    for (uint32_t p = 0; p < pairs; ++p) {
      uint32_t a0 = 0, a1 = 0, b0 = 0, b1 = 0;
      uint32_t op_a = 0, op_b = 0;
      if (2 * p < cfs.size()) {
        op_a = cfs[2 * p].op;
        cf_words(cfs[2 * p], a0, a1);
      }
      if (2 * p + 1 < cfs.size()) {
        op_b = cfs[2 * p + 1].op;
        cf_words(cfs[2 * p + 1], b0, b1);
      }
      out.push_back(a0);
      out.push_back((a1 & 0xFFF) | (op_a << 12) | ((b0 & 0xFFFF) << 16));
      out.push_back((b0 >> 16) | ((b1 & 0xFFF) << 16) | (op_b << 28));
    }
    for (const auto& instr : code)
      out.insert(out.end(), instr.begin(), instr.end());
    return out;
  }
};

// ---------------------------------------------------------- UBO de teste
struct Ubo {
  float c[512][4] = {};  // VS 0..255 + PS 256..511
  uint32_t bool_loop[40] = {};
  void set_c(uint32_t i, float x, float y, float z, float w) {
    c[i][0] = x; c[i][1] = y; c[i][2] = z; c[i][3] = w;
    c[i + 256][0] = x; c[i + 256][1] = y; c[i + 256][2] = z; c[i + 256][3] = w;  // banco PS
  }
  void set_bool(uint32_t i, bool v) {
    if (v) bool_loop[i / 32] |= 1u << (i % 32);
  }
  void set_loop(uint32_t i, uint32_t count, uint32_t start, int32_t step) {
    bool_loop[8 + i] = count | (start << 8) | (uint32_t(step & 0xFF) << 16);
  }
};

// ---------------------------------------------------------- Vulkan harness
struct Vk {
  VkInstance instance = VK_NULL_HANDLE;
  VkPhysicalDevice physical = VK_NULL_HANDLE;
  VkDevice device = VK_NULL_HANDLE;
  VkQueue queue = VK_NULL_HANDLE;
  uint32_t qfamily = 0;
  VkRenderPass render_pass = VK_NULL_HANDLE;
  VkImage image = VK_NULL_HANDLE;
  VkDeviceMemory image_mem = VK_NULL_HANDLE;
  VkImageView view = VK_NULL_HANDLE;
  VkFramebuffer framebuffer = VK_NULL_HANDLE;
  VkDescriptorSetLayout set_layout = VK_NULL_HANDLE;
  VkPipelineLayout pipe_layout = VK_NULL_HANDLE;
  VkBuffer vertex_buf = VK_NULL_HANDLE;
  VkDeviceMemory vertex_mem = VK_NULL_HANDLE;
  VkCommandPool pool = VK_NULL_HANDLE;

  uint32_t mem_type(uint32_t bits, VkMemoryPropertyFlags want) {
    VkPhysicalDeviceMemoryProperties props;
    vkGetPhysicalDeviceMemoryProperties(physical, &props);
    for (uint32_t i = 0; i < props.memoryTypeCount; ++i)
      if ((bits & (1u << i)) &&
          (props.memoryTypes[i].propertyFlags & want) == want)
        return i;
    return UINT32_MAX;
  }
  bool make_buffer(VkDeviceSize size, VkBufferUsageFlags usage,
                   const void* data, VkBuffer& buf, VkDeviceMemory& mem) {
    VkBufferCreateInfo bci{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    bci.size = size;
    bci.usage = usage;
    if (vkCreateBuffer(device, &bci, nullptr, &buf) != VK_SUCCESS)
      return false;
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(device, buf, &req);
    VkMemoryAllocateInfo mai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    mai.allocationSize = req.size;
    mai.memoryTypeIndex = mem_type(req.memoryTypeBits,
                                   VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                       VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    if (mai.memoryTypeIndex == UINT32_MAX ||
        vkAllocateMemory(device, &mai, nullptr, &mem) != VK_SUCCESS)
      return false;
    vkBindBufferMemory(device, buf, mem, 0);
    if (data) {
      void* p;
      vkMapMemory(device, mem, 0, size, 0, &p);
      std::memcpy(p, data, size_t(size));
      vkUnmapMemory(device, mem);
    }
    return true;
  }
  bool init() {
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
    app.apiVersion = VK_API_VERSION_1_1;
    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    ici.pApplicationInfo = &app;
    if (vkCreateInstance(&ici, nullptr, &instance) != VK_SUCCESS) return false;
    uint32_t count = 0;
    vkEnumeratePhysicalDevices(instance, &count, nullptr);
    if (!count) return false;
    std::vector<VkPhysicalDevice> devs(count);
    vkEnumeratePhysicalDevices(instance, &count, devs.data());
    physical = devs[0];
    VkPhysicalDeviceProperties props;
    vkGetPhysicalDeviceProperties(physical, &props);
    std::printf("device: %s\n", props.deviceName);
    uint32_t qcount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &qcount, nullptr);
    std::vector<VkQueueFamilyProperties> qprops(qcount);
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &qcount, qprops.data());
    qfamily = UINT32_MAX;
    for (uint32_t i = 0; i < qcount; ++i)
      if (qprops[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) qfamily = i;
    if (qfamily == UINT32_MAX) return false;
    float prio = 1.0f;
    VkDeviceQueueCreateInfo qci{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
    qci.queueFamilyIndex = qfamily;
    qci.queueCount = 1;
    qci.pQueuePriorities = &prio;
    VkDeviceCreateInfo dci{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    dci.queueCreateInfoCount = 1;
    dci.pQueueCreateInfos = &qci;
    if (vkCreateDevice(physical, &dci, nullptr, &device) != VK_SUCCESS)
      return false;
    vkGetDeviceQueue(device, qfamily, 0, &queue);

    VkAttachmentDescription att{};
    att.format = VK_FORMAT_R8G8B8A8_UNORM;
    att.samples = VK_SAMPLE_COUNT_1_BIT;
    att.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    att.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    att.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    att.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    att.finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    VkAttachmentReference ref{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    VkSubpassDescription sub{};
    sub.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    sub.colorAttachmentCount = 1;
    sub.pColorAttachments = &ref;
    VkRenderPassCreateInfo rpci{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
    rpci.attachmentCount = 1;
    rpci.pAttachments = &att;
    rpci.subpassCount = 1;
    rpci.pSubpasses = &sub;
    if (vkCreateRenderPass(device, &rpci, nullptr, &render_pass) != VK_SUCCESS)
      return false;

    VkImageCreateInfo imci{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    imci.imageType = VK_IMAGE_TYPE_2D;
    imci.format = VK_FORMAT_R8G8B8A8_UNORM;
    imci.extent = {16, 16, 1};
    imci.mipLevels = 1;
    imci.arrayLayers = 1;
    imci.samples = VK_SAMPLE_COUNT_1_BIT;
    imci.tiling = VK_IMAGE_TILING_OPTIMAL;
    imci.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                 VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    imci.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    if (vkCreateImage(device, &imci, nullptr, &image) != VK_SUCCESS)
      return false;
    VkMemoryRequirements req;
    vkGetImageMemoryRequirements(device, image, &req);
    VkMemoryAllocateInfo mai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    mai.allocationSize = req.size;
    mai.memoryTypeIndex =
        mem_type(req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (mai.memoryTypeIndex == UINT32_MAX)
      mai.memoryTypeIndex = mem_type(req.memoryTypeBits, 0);
    if (vkAllocateMemory(device, &mai, nullptr, &image_mem) != VK_SUCCESS)
      return false;
    vkBindImageMemory(device, image, image_mem, 0);
    VkImageViewCreateInfo vci{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    vci.image = image;
    vci.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vci.format = VK_FORMAT_R8G8B8A8_UNORM;
    vci.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    if (vkCreateImageView(device, &vci, nullptr, &view) != VK_SUCCESS)
      return false;
    VkFramebufferCreateInfo fci{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
    fci.renderPass = render_pass;
    fci.attachmentCount = 1;
    fci.pAttachments = &view;
    fci.width = 16;
    fci.height = 16;
    fci.layers = 1;
    if (vkCreateFramebuffer(device, &fci, nullptr, &framebuffer) != VK_SUCCESS)
      return false;

    VkDescriptorSetLayoutBinding binding{};
    binding.binding = 0;
    binding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    binding.descriptorCount = 1;
    binding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    VkDescriptorSetLayoutCreateInfo slci{
        VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    slci.bindingCount = 1;
    slci.pBindings = &binding;
    if (vkCreateDescriptorSetLayout(device, &slci, nullptr, &set_layout) !=
        VK_SUCCESS)
      return false;
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    plci.setLayoutCount = 1;
    plci.pSetLayouts = &set_layout;
    if (vkCreatePipelineLayout(device, &plci, nullptr, &pipe_layout) !=
        VK_SUCCESS)
      return false;

    const float verts[9] = {-1, -1, 0, 3, -1, 0, -1, 3, 0};
    if (!make_buffer(sizeof(verts), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, verts,
                     vertex_buf, vertex_mem))
      return false;
    VkCommandPoolCreateInfo pool_info{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
    pool_info.queueFamilyIndex = qfamily;
    return vkCreateCommandPool(device, &pool_info, nullptr, &pool) == VK_SUCCESS;
  }

  // Renderiza triângulo fullscreen; devolve pixel central RGBA.
  bool render(const TranslatedShader& vs, const TranslatedShader& ps,
              const Ubo& ubo, std::array<uint8_t, 4>& pixel) {
    auto module = [&](const TranslatedShader& sh) {
      VkShaderModuleCreateInfo mci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
      mci.codeSize = sh.spirv->size() * 4;
      mci.pCode = sh.spirv->data();
      VkShaderModule m;
      return vkCreateShaderModule(device, &mci, nullptr, &m) == VK_SUCCESS
                 ? m
                 : VK_NULL_HANDLE;
    };
    VkShaderModule vs_mod = module(vs), ps_mod = module(ps);
    if (!vs_mod || !ps_mod) return false;
    VkPipelineShaderStageCreateInfo stages[2]{};
    stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    stages[0].module = vs_mod;
    stages[0].pName = "main";
    stages[1] = stages[0];
    stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stages[1].module = ps_mod;
    VkVertexInputBindingDescription vbind{0, 12, VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription vattr{0, 0, VK_FORMAT_R32G32B32_SFLOAT, 0};
    VkPipelineVertexInputStateCreateInfo vin{
        VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    vin.vertexBindingDescriptionCount = 1;
    vin.pVertexBindingDescriptions = &vbind;
    vin.vertexAttributeDescriptionCount = 1;
    vin.pVertexAttributeDescriptions = &vattr;
    VkPipelineInputAssemblyStateCreateInfo ia{
        VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    VkViewport viewport{0, 0, 16, 16, 0, 1};
    VkRect2D scissor{{0, 0}, {16, 16}};
    VkPipelineViewportStateCreateInfo vp{
        VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    vp.viewportCount = 1;
    vp.pViewports = &viewport;
    vp.scissorCount = 1;
    vp.pScissors = &scissor;
    VkPipelineRasterizationStateCreateInfo rast{
        VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    rast.polygonMode = VK_POLYGON_MODE_FILL;
    rast.cullMode = VK_CULL_MODE_NONE;
    rast.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rast.lineWidth = 1.0f;
    VkPipelineMultisampleStateCreateInfo ms{
        VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    VkPipelineColorBlendAttachmentState blend_att{};
    blend_att.colorWriteMask = 0xF;
    VkPipelineColorBlendStateCreateInfo blend{
        VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    blend.attachmentCount = 1;
    blend.pAttachments = &blend_att;
    VkGraphicsPipelineCreateInfo pci{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    pci.stageCount = 2;
    pci.pStages = stages;
    pci.pVertexInputState = &vin;
    pci.pInputAssemblyState = &ia;
    pci.pViewportState = &vp;
    pci.pRasterizationState = &rast;
    pci.pMultisampleState = &ms;
    pci.pColorBlendState = &blend;
    pci.layout = pipe_layout;
    pci.renderPass = render_pass;
    VkPipeline pipeline;
    bool ok = vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pci,
                                        nullptr, &pipeline) == VK_SUCCESS;
    VkBuffer ubo_buf, read_buf;
    VkDeviceMemory ubo_mem, read_mem;
    VkDescriptorPool desc_pool = VK_NULL_HANDLE;
    VkCommandBuffer cmd = VK_NULL_HANDLE;
    VkFence fence = VK_NULL_HANDLE;
    if (ok)
      ok = make_buffer(sizeof(Ubo), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, &ubo,
                       ubo_buf, ubo_mem);
    if (ok)
      ok = make_buffer(16 * 16 * 4, VK_BUFFER_USAGE_TRANSFER_DST_BIT, nullptr,
                       read_buf, read_mem);
    if (ok) {
      VkDescriptorPoolSize pool_size{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1};
      VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
      dpci.maxSets = 1;
      dpci.poolSizeCount = 1;
      dpci.pPoolSizes = &pool_size;
      ok = vkCreateDescriptorPool(device, &dpci, nullptr, &desc_pool) ==
           VK_SUCCESS;
    }
    VkDescriptorSet set = VK_NULL_HANDLE;
    if (ok) {
      VkDescriptorSetAllocateInfo dsai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
      dsai.descriptorPool = desc_pool;
      dsai.descriptorSetCount = 1;
      dsai.pSetLayouts = &set_layout;
      ok = vkAllocateDescriptorSets(device, &dsai, &set) == VK_SUCCESS;
      VkDescriptorBufferInfo buf_info{ubo_buf, 0, sizeof(Ubo)};
      VkWriteDescriptorSet write{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
      write.dstSet = set;
      write.dstBinding = 0;
      write.descriptorCount = 1;
      write.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
      write.pBufferInfo = &buf_info;
      vkUpdateDescriptorSets(device, 1, &write, 0, nullptr);
    }
    if (ok) {
      VkCommandBufferAllocateInfo cbai{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
      cbai.commandPool = pool;
      cbai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
      cbai.commandBufferCount = 1;
      ok = vkAllocateCommandBuffers(device, &cbai, &cmd) == VK_SUCCESS;
    }
    if (ok) {
      VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
      vkBeginCommandBuffer(cmd, &begin);
      VkClearValue clear{};
      clear.color = {{0, 0, 0, 1}};
      VkRenderPassBeginInfo rpbi{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO};
      rpbi.renderPass = render_pass;
      rpbi.framebuffer = framebuffer;
      rpbi.renderArea = {{0, 0}, {16, 16}};
      rpbi.clearValueCount = 1;
      rpbi.pClearValues = &clear;
      vkCmdBeginRenderPass(cmd, &rpbi, VK_SUBPASS_CONTENTS_INLINE);
      vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
      vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipe_layout,
                              0, 1, &set, 0, nullptr);
      VkDeviceSize offset = 0;
      vkCmdBindVertexBuffers(cmd, 0, 1, &vertex_buf, &offset);
      vkCmdDraw(cmd, 3, 1, 0, 0);
      vkCmdEndRenderPass(cmd);
      VkBufferImageCopy copy{};
      copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
      copy.imageExtent = {16, 16, 1};
      vkCmdCopyImageToBuffer(cmd, image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                             read_buf, 1, &copy);
      vkEndCommandBuffer(cmd);
      VkFenceCreateInfo fci{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
      vkCreateFence(device, &fci, nullptr, &fence);
      VkSubmitInfo submit{VK_STRUCTURE_TYPE_SUBMIT_INFO};
      submit.commandBufferCount = 1;
      submit.pCommandBuffers = &cmd;
      ok = vkQueueSubmit(queue, 1, &submit, fence) == VK_SUCCESS &&
           vkWaitForFences(device, 1, &fence, VK_TRUE, 10'000'000'000ull) ==
               VK_SUCCESS;
    }
    if (ok) {
      uint8_t* pixels;
      vkMapMemory(device, read_mem, 0, 16 * 16 * 4, 0,
                  reinterpret_cast<void**>(&pixels));
      const uint8_t* center = pixels + (8 * 16 + 8) * 4;
      pixel = {center[0], center[1], center[2], center[3]};
      vkUnmapMemory(device, read_mem);
    }
    if (fence) vkDestroyFence(device, fence, nullptr);
    if (cmd) vkFreeCommandBuffers(device, pool, 1, &cmd);
    if (desc_pool) vkDestroyDescriptorPool(device, desc_pool, nullptr);
    vkDestroyBuffer(device, read_buf, nullptr);
    vkFreeMemory(device, read_mem, nullptr);
    vkDestroyBuffer(device, ubo_buf, nullptr);
    vkFreeMemory(device, ubo_mem, nullptr);
    vkDestroyPipeline(device, pipeline, nullptr);
    vkDestroyShaderModule(device, vs_mod, nullptr);
    vkDestroyShaderModule(device, ps_mod, nullptr);
    return ok;
  }
};

static std::string out_dir;
static void write_spv(const std::string& name, const TranslatedShader& sh) {
  if (out_dir.empty()) return;
  const std::string path = out_dir + "/" + name + ".spv";
  FILE* f = std::fopen(path.c_str(), "wb");
  if (f) {
    std::fwrite(sh.spirv->data(), 4, sh.spirv->size(), f);
    std::fclose(f);
  }
}
static bool translate(const std::string& name, ShaderStage stage,
                      const Prog& prog, TranslatedShader& sh) {
  std::string error;
  const auto ucode = prog.assemble();
  if (!translate_shader(stage, ucode, sh, error)) {
    std::fprintf(stderr, "FAIL %s: translate: %s\n", name.c_str(),
                 error.c_str());
    ++failures;
    return false;
  }
  write_spv(name, sh);
  return true;
}

// VS padrão: vfetch pos -> oPos, o0..o15 = c1 (0). Exportar todos define
// os interpoladores que o PS pode declarar (leitura de r0..15 com branch).
static Prog make_default_vs() {
  Prog p;
  const int fetch = p.add_code(vfetch_instr(1, false));
  std::vector<int> exports;
  for (uint32_t i = 0; i < 16; ++i)
    exports.push_back(p.add_alu(add_export(i, const_src(1))));
  const int pos = p.add_alu(add_export(62, temp_src(1)));
  p.exec(1, {fetch}, 1);
  p.exec(1, {exports[0], exports[1], exports[2], exports[3], exports[4],
             exports[5]});
  p.exec(1, {exports[6], exports[7], exports[8], exports[9], exports[10],
             exports[11]});
  p.exec(1, {exports[12], exports[13], exports[14], exports[15], pos});
  p.exec(2, {});
  return p;
}

int main(int argc, char** argv) {
  if (argc > 1) out_dir = argv[1];
  Vk vk;
  if (!vk.init()) {
    std::printf("SKIP sem device Vulkan\n");
    return 77;
  }
  TranslatedShader vs;
  if (!translate("cf_default_vs", ShaderStage::kVertex, make_default_vs(), vs))
    return 1;
  CHECK(!vs.uses_bool_loop_constants, "VS linear nao deve usar bool/loop");
  CHECK(vs.vertex_fetches.size() == 1 && vs.ssbo_fetches.empty(),
        "vfetch implicito deve ficar no vertex input");

  // rodada16: vfetch calculado (r0 escrito antes = instancing div/mod)
  // vira SSBO binding 33 nos formatos 33/57/37/38/32; src=r5 idem;
  // formato calculado fora do conjunto SSBO segue rejeitado.
  for (uint32_t fmt : {33u, 57u, 37u, 38u, 32u}) {
    Prog p;
    const int wr0 = p.add_alu(add_to(0, temp_src(0), const_src(1)));
    const int fetch = p.add_code(vfetch_fmt(1, fmt, 95, 1));
    const int pos = p.add_alu(add_export(62, temp_src(1)));
    p.exec(1, {wr0});
    p.exec(1, {fetch}, 1);
    p.exec(2, {pos});
    TranslatedShader sh;
    const std::string name = "vfetch_ssbo_fmt" + std::to_string(fmt);
    if (translate(name, ShaderStage::kVertex, p, sh)) {
      CHECK(sh.vertex_fetches.empty() && sh.ssbo_fetches.size() == 1,
            "%s: esperado 1 ssbo_fetch, 0 vertex_fetches", name.c_str());
      if (sh.ssbo_fetches.size() == 1) {
        CHECK(sh.ssbo_fetches[0].binding == 33, "%s binding != 33",
              name.c_str());
        CHECK(sh.ssbo_fetches[0].fetch.vf_index == 95 &&
                  sh.ssbo_fetches[0].fetch.format == fmt,
              "%s vf/fmt errados", name.c_str());
      }
    }
  }
  {
    Prog p;
    const int fetch = p.add_code(vfetch_fmt(1, 57, 3, 3, 5));
    const int pos = p.add_alu(add_export(62, temp_src(1)));
    p.exec(1, {fetch}, 1);
    p.exec(2, {pos});
    TranslatedShader sh;
    if (translate("vfetch_ssbo_src_r5", ShaderStage::kVertex, p, sh))
      CHECK(sh.ssbo_fetches.size() == 1, "src=r5 deve virar SSBO");
  }
  {
    Prog p;
    const int wr0 = p.add_alu(add_to(0, temp_src(0), const_src(1)));
    const int fetch = p.add_code(vfetch_fmt(1, 6, 95, 1));  // 8_8_8_8
    const int pos = p.add_alu(add_export(62, temp_src(1)));
    p.exec(1, {wr0});
    p.exec(1, {fetch}, 1);
    p.exec(2, {pos});
    TranslatedShader sh;
    std::string error;
    // Rodada25: fmt6 calculado via SSBO packed suportado.
    CHECK(translate_shader(ShaderStage::kVertex, p.assemble(), sh, error),
          "fmt6 calculado deve traduzir: %s", error.c_str());
    CHECK(sh.ssbo_fetches.size() == 1, "fmt6 calculado deve virar SSBO");
    std::printf("vfetch fmt6 calculado SSBO ok\n");
  }

  auto run_ps = [&](const std::string& name, const Prog& prog, const Ubo& ubo,
                    std::array<int, 4> expected) {
    TranslatedShader ps;
    if (!translate(name, ShaderStage::kPixel, prog, ps)) return;
    std::array<uint8_t, 4> pixel{};
    if (!vk.render(vs, ps, ubo, pixel)) {
      std::fprintf(stderr, "FAIL %s: render\n", name.c_str());
      ++failures;
      return;
    }
    std::printf("%s pixel=%u,%u,%u,%u esperado~%d,%d,%d,%d\n", name.c_str(),
                pixel[0], pixel[1], pixel[2], pixel[3], expected[0],
                expected[1], expected[2], expected[3]);
    for (int i = 0; i < 4; ++i)
      CHECK(std::abs(int(pixel[i]) - expected[i]) <= 2,
            "%s canal %d: %u != %d", name.c_str(), i, pixel[i], expected[i]);
  };

  // 1) loop + const relativa aL + dest temp relativo
  {
    Prog p;
    Alu body = add_to(10, const_src(2), const_src(1));
    body.dest_rel = true;
    body.const0_rel = true;
    const int b = p.add_alu(body);
    const int s1 = p.add_alu(add_to(2, temp_src(10), temp_src(11)));
    const int s2 = p.add_alu(add_to(2, temp_src(2), temp_src(12)));
    const int s3 = p.add_alu(add_to(2, temp_src(2), temp_src(13)));
    const int e = p.add_alu(add_export(0, temp_src(2)));
    p.loop_start(0, false, "after");
    p.label("body");
    p.exec(1, {b});
    p.loop_end(0, "body");
    p.label("after");
    p.exec(1, {s1, s2, s3});
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(2, 0.1f, 0, 0, 0.25f);
    ubo.set_c(3, 0.2f, 0, 0, 0.25f);
    ubo.set_c(4, 0.3f, 0, 0, 0.25f);
    ubo.set_c(5, 0.4f, 0, 0, 0.25f);
    ubo.set_loop(0, 4, 0, 1);
    TranslatedShader ps;
    if (translate("cf_loop_rel", ShaderStage::kPixel, p, ps))
      CHECK(ps.uses_bool_loop_constants, "loop deve marcar bool/loop");
    run_ps("cf_loop_rel", p, ubo, {255, 0, 0, 255});
    // count=0: loop pulado inteiro -> preto (alpha 0)
    ubo.set_loop(0, 0, 0, 1);
    run_ps("cf_loop_skip", p, ubo, {0, 0, 0, 0});
  }

  // 2) cond_exec bool/predicado invertido + cond_call + cond_jmp + return
  {
    Prog p;
    const int red = p.add_alu(add_to(1, const_src(2), const_src(1)));
    const int blue = p.add_alu(add_to(1, const_src(3), const_src(1)));
    const int setp = p.add_alu(setp_eq_from(4, false));
    const int add_g = p.add_alu(add_to(1, temp_src(1), const_src(5)));
    const int add_b = p.add_alu(add_to(1, temp_src(1), const_src(6)));
    const int exp_blue = p.add_alu(add_export(0, const_src(3)));
    const int exp_r1 = p.add_alu(add_export(0, temp_src(1)));
    p.exec(3, {red}, 0, Prog::bool_w1(0, true));    // cexec b0
    p.exec(3, {blue}, 0, Prog::bool_w1(0, false));  // cexec !b0 (pula)
    p.exec(1, {setp});                              // p0 = true
    p.exec(5, {blue}, 0, Prog::pred_w1(false));     // cexec !p0 (pula)
    p.exec(5, {add_g}, 0, Prog::pred_w1(true));     // cexec p0
    p.cond_call(2, 0, true, "sub");                 // call (p0)
    p.cond_call(1, 1, false, "sub");                // call !b1 (pula)
    p.cond_jmp(1, 1, true, "end");                  // jmp b1
    p.exec(1, {exp_blue});                          // pulado
    p.label("end");
    p.exec(2, {exp_r1});
    p.label("sub");
    p.exec(1, {add_b});
    p.cf(10);  // return
    Ubo ubo;
    ubo.set_c(2, 1, 0, 0, 1);
    ubo.set_c(3, 0, 0, 1, 1);
    ubo.set_c(4, 0, 0, 0, 0);
    ubo.set_c(5, 0, 0.5f, 0, 0);
    ubo.set_c(6, 0, 0, 0.25f, 0);
    ubo.set_bool(0, true);
    ubo.set_bool(1, true);
    run_ps("cf_cond_call_jmp", p, ubo, {255, 128, 64, 255});
  }

  // 3a) maxas -> a0 -> c[8+a0]
  {
    Prog p;
    const int set_r2 = p.add_alu(add_to(2, const_src(7), const_src(1)));
    Alu maxas;
    maxas.dest = 5;
    maxas.vec_mask = 0;
    maxas.sca_opc = 23;
    maxas.sca_dest = 5;
    maxas.src[2] = temp_src(2, 0x40);
    const int m = p.add_alu(maxas);
    Alu load = add_to(1, const_src(8), const_src(1));
    load.const0_rel = true;
    load.const_use_a0 = true;
    const int l = p.add_alu(load);
    const int e = p.add_alu(add_export(0, temp_src(1)));
    p.exec(1, {set_r2});
    p.exec(1, {m});
    p.exec(1, {l});
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(7, 2, 0, 0, 0);
    ubo.set_c(9, 1, 0, 0, 1);
    ubo.set_c(10, 0, 1, 0, 1);
    run_ps("cf_maxas_a0", p, ubo, {0, 255, 0, 255});
  }
  // 3b) maxa -> a0 -> c[8+a0] + temp src relativo r[4+aL]
  {
    Prog p;
    const int set_r3 = p.add_alu(add_to(3, const_src(7), const_src(1)));
    Alu maxa = add_to(4, temp_src(3), const_src(1));
    maxa.vec_opc = 29;
    const int m = p.add_alu(maxa);
    Alu load = add_to(1, const_src(8), temp_rel_src(4));
    load.const0_rel = true;
    load.const_use_a0 = true;
    const int l = p.add_alu(load);
    const int e = p.add_alu(add_export(0, temp_src(1)));
    p.exec(1, {set_r3});
    p.exec(1, {m});
    p.exec(1, {l});
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(7, 0, 0, 0, 1);   // w=1 -> a0=1
    ubo.set_c(9, 1, 1, 0, 0);   // c[8+1]
    ubo.set_c(10, 0, 0, 1, 1);
    run_ps("cf_maxa_a0", p, ubo, {255, 255, 0, 255});
  }

  // 4) loop aninhado: restore de aL ao sair do loop interno
  {
    Prog p;
    Alu inner = add_to(20, const_src(2), temp_rel_src(20));
    inner.dest_rel = true;
    inner.const0_rel = true;
    const int ib = p.add_alu(inner);
    Alu outer = add_to(30, const_src(2), const_src(1));
    outer.dest_rel = true;
    outer.const0_rel = true;
    const int ob = p.add_alu(outer);
    const int s1 = p.add_alu(add_to(1, temp_src(20), temp_src(21)));
    const int s2 = p.add_alu(add_to(1, temp_src(1), temp_src(30)));
    const int s3 = p.add_alu(add_to(1, temp_src(1), temp_src(32)));
    const int e = p.add_alu(add_export(0, temp_src(1)));
    p.loop_start(0, false, "after");
    p.label("outer_body");
    p.loop_start(1, false, "inner_after");
    p.label("inner_body");
    p.exec(1, {ib});
    p.loop_end(1, "inner_body");
    p.label("inner_after");
    p.exec(1, {ob});
    p.loop_end(0, "outer_body");
    p.label("after");
    p.exec(1, {s1, s2, s3});
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(2, 0.25f, 0, 0, 0);
    ubo.set_c(3, 0, 0.25f, 0, 0);
    ubo.set_c(4, 0, 0, 0.5f, 1);
    ubo.set_loop(0, 2, 0, 2);
    ubo.set_loop(1, 2, 0, 1);
    run_ps("cf_nested_loop", p, ubo, {191, 128, 128, 255});
  }

  // 5a) break predicado no loop_end
  {
    Prog p;
    const int acc = p.add_alu(add_to(1, temp_src(1), const_src(2)));
    const int diff = p.add_alu(add_to(5, temp_src(1), const_src(3)));
    const int setp = p.add_alu(setp_eq_from(5, true));
    const int e = p.add_alu(add_export(0, temp_src(1)));
    const int init = p.add_alu(add_to(1, const_src(1), const_src(1)));
    p.exec(1, {init});
    p.loop_start(0, false, "after");
    p.label("body");
    p.exec(1, {acc});
    p.exec(1, {diff});
    p.exec(1, {setp});
    p.loop_end(0, "body", true, true);
    p.label("after");
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(2, 0.25f, 0, 0, 0.25f);
    ubo.set_c(3, -0.75f, 0, 0, 0);
    ubo.set_loop(0, 10, 0, 1);
    run_ps("cf_pred_break", p, ubo, {191, 0, 0, 191});
  }
  // 5b) loop repeat reusa aL (sem reset, sem restore)
  {
    Prog p;
    Alu body = add_to(20, const_src(2), const_src(1));
    body.dest_rel = true;
    body.const0_rel = true;
    const int b = p.add_alu(body);
    const int s1 = p.add_alu(add_to(1, temp_src(20), temp_src(21)));
    const int s2 = p.add_alu(add_to(1, temp_src(1), temp_src(23)));
    const int s3 = p.add_alu(add_to(1, temp_src(1), temp_src(24)));
    const int e = p.add_alu(add_export(0, temp_src(1)));
    p.loop_start(0, false, "after");
    p.label("outer_body");
    p.loop_start(1, true, "inner_after");  // repeat
    p.label("inner_body");
    p.exec(1, {b});
    p.loop_end(1, "inner_body");
    p.label("inner_after");
    p.loop_end(0, "outer_body");
    p.label("after");
    p.exec(1, {s1, s2, s3});
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(2, 0.25f, 0, 0, 0.25f);
    ubo.set_c(3, 0, 0.25f, 0, 0.25f);
    ubo.set_c(5, 0, 0, 0.25f, 0.25f);
    ubo.set_c(6, 0.25f, 0.25f, 0.25f, 0.25f);
    ubo.set_loop(0, 2, 0, 1);
    ubo.set_loop(1, 2, 0, 1);
    run_ps("cf_loop_repeat", p, ubo, {128, 128, 128, 255});
  }

  // 6) VS com loop + vfetch dest relativo (modo a0) + PS linear r0
  {
    Prog vs_prog;
    const int fetch = vs_prog.add_code(vfetch_instr(1, true));
    Alu acc = add_to(2, temp_src(2), const_src(3));
    acc.const1_rel = true;  // 2ª constante endereçada... src1 temp, src2
    acc.const0_rel = true;  // const: 1ª constante usa const_0_rel
    const int a = vs_prog.add_alu(acc);
    const int col = vs_prog.add_alu(add_export(0, temp_src(2)));
    const int pos = vs_prog.add_alu(add_export(62, temp_src(1)));
    vs_prog.exec(1, {fetch}, 1, 1u << 11);  // exec modo a0, dst r[1+a0]
    vs_prog.loop_start(0, false, "after");
    vs_prog.label("body");
    vs_prog.exec(1, {a});
    vs_prog.loop_end(0, "body");
    vs_prog.label("after");
    vs_prog.exec(1, {col, pos});
    vs_prog.exec(2, {});
    Prog ps_prog;
    const int e = ps_prog.add_alu(add_export(0, temp_src(0)));
    ps_prog.exec(2, {e});
    TranslatedShader vs2, ps2;
    Ubo ubo;
    ubo.set_c(3, 0.5f, 0, 0, 0.5f);
    ubo.set_c(4, 0, 0.5f, 0, 0.5f);
    ubo.set_loop(0, 2, 0, 1);
    if (translate("cf_vs_loop", ShaderStage::kVertex, vs_prog, vs2) &&
        translate("cf_ps_r0", ShaderStage::kPixel, ps_prog, ps2)) {
      std::array<uint8_t, 4> pixel{};
      CHECK(vk.render(vs2, ps2, ubo, pixel), "cf_vs_loop render");
      std::printf("cf_vs_loop pixel=%u,%u,%u,%u esperado~128,128,0,255\n",
                  pixel[0], pixel[1], pixel[2], pixel[3]);
      CHECK(std::abs(int(pixel[0]) - 128) <= 2 &&
                std::abs(int(pixel[1]) - 128) <= 2 && pixel[2] <= 2 &&
                pixel[3] >= 253,
            "cf_vs_loop pixel errado");
    }
  }

  // 7) *_end só termina se condição atendida (if/else de cauda)
  {
    Prog p;
    const int setp = p.add_alu(setp_eq_from(4, false));  // p0=true
    const int exp_blue = p.add_alu(add_export(0, const_src(3)));
    const int exp_green = p.add_alu(add_export(0, const_src(10)));
    const int exp_red = p.add_alu(add_export(0, const_src(2)));
    p.exec(1, {setp});
    p.exec(6, {exp_blue}, 0, Prog::pred_w1(false));   // cexec_pred_end !p0
    p.exec(4, {exp_green}, 0, Prog::bool_w1(0, true));  // cexec_end b0
    p.exec(2, {exp_red});                               // inalcançável
    Ubo ubo;
    ubo.set_c(2, 1, 0, 0, 1);
    ubo.set_c(3, 0, 0, 1, 1);
    ubo.set_c(10, 0, 1, 0, 1);
    ubo.set_bool(0, true);
    run_ps("cf_cond_end", p, ubo, {0, 255, 0, 255});
  }
  // 8) return sem call = nop
  {
    Prog p;
    const int e = p.add_alu(add_export(0, const_src(10)));
    p.cf(10);
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(10, 0, 1, 0, 1);
    run_ps("cf_return_nop", p, ubo, {0, 255, 0, 255});
  }

  // 9) loop com start!=0 e step negativo: aL = 2,1,0
  {
    Prog p;
    Alu body = add_to(1, temp_src(1), const_src(2));
    body.const1_rel = true;
    body.const0_rel = true;  // src2 é a 1ª constante
    const int b = p.add_alu(body);
    const int init = p.add_alu(add_to(1, const_src(1), const_src(1)));
    const int e = p.add_alu(add_export(0, temp_src(1)));
    p.exec(1, {init});
    p.loop_start(0, false, "after");
    p.label("body");
    p.exec(1, {b});
    p.loop_end(0, "body");
    p.label("after");
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(2, 0.25f, 0, 0, 0.25f);
    ubo.set_c(3, 0, 0.25f, 0, 0.25f);
    ubo.set_c(4, 0, 0, 0.25f, 0.25f);
    ubo.set_loop(0, 3, 2, -1);
    run_ps("cf_loop_neg_step", p, ubo, {64, 64, 64, 191});
  }
  // 10) a0 negativo via maxas: c[9+a0] com a0=-1 -> c8
  {
    Prog p;
    const int set_r2 = p.add_alu(add_to(2, const_src(7), const_src(1)));
    Alu maxas;
    maxas.dest = 5;
    maxas.vec_mask = 0;
    maxas.sca_opc = 24;  // maxasf
    maxas.sca_dest = 5;
    maxas.src[2] = temp_src(2, 0x40);
    const int m = p.add_alu(maxas);
    Alu load = add_to(1, const_src(9), const_src(1));
    load.const0_rel = true;
    load.const_use_a0 = true;
    const int l = p.add_alu(load);
    const int e = p.add_alu(add_export(0, temp_src(1)));
    p.exec(1, {set_r2});
    p.exec(1, {m});
    p.exec(1, {l});
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(7, -1, 0, 0, 0);
    ubo.set_c(8, 0, 1, 0, 1);
    ubo.set_c(9, 1, 0, 0, 1);
    run_ps("cf_a0_negative", p, ubo, {0, 255, 0, 255});
  }
  // 11) cond_exec_pred_clean(_end) = bool const
  {
    Prog p;
    const int exp_blue = p.add_alu(add_export(0, const_src(3)));
    const int exp_green = p.add_alu(add_export(0, const_src(10)));
    const int exp_red = p.add_alu(add_export(0, const_src(2)));
    p.exec(13, {exp_blue}, 0, Prog::bool_w1(0, true));
    p.exec(14, {exp_green}, 0, Prog::bool_w1(0, true));
    p.exec(2, {exp_red});
    Ubo ubo;
    ubo.set_c(2, 1, 0, 0, 1);
    ubo.set_c(3, 0, 0, 1, 1);
    ubo.set_c(10, 0, 1, 0, 1);
    ubo.set_bool(0, true);
    run_ps("cf_pred_clean", p, ubo, {0, 255, 0, 255});
  }
  // 12) kill dentro de cond_exec (discard na máquina de estados)
  {
    Prog p;
    Alu kill = add_to(0, const_src(2), const_src(2));
    kill.vec_opc = 24;  // kill_eq
    kill.vec_mask = 0;
    const int k = p.add_alu(kill);
    const int e = p.add_alu(add_export(0, const_src(10)));
    p.exec(3, {k}, 0, Prog::bool_w1(0, true));
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(2, 1, 0, 0, 1);
    ubo.set_c(10, 0, 1, 0, 1);
    ubo.set_bool(0, true);
    run_ps("cf_kill", p, ubo, {0, 0, 0, 255});  // clear
  }

  // 13) mulsc/addsc/subsc 42-47: c20.comp OP r4/r5.comp, um canal cada.
  // r4=(0.25,0.5,0,0) r5=(0,0,0.25,0.75) c20=(0.5,0.25,0.75,1)
  // x=mulsc0 c20.x*r4.y=0.25  y=addsc1 c20.y+r5.z=0.5
  // z=subsc0 c20.z-r4.x=0.5   w=mulsc1 c20.w*r5.w=0.75
  {
    Prog p;
    const int set_r4 = p.add_alu(add_to(4, const_src(21), const_src(1)));
    const int set_r5 = p.add_alu(add_to(5, const_src(22), const_src(1)));
    const int m0 = p.add_alu(scalar_const_op(42, 20, 0, 4, 1, 3, 0x1));
    const int a1 = p.add_alu(scalar_const_op(45, 20, 1, 5, 2, 3, 0x2));
    const int s0 = p.add_alu(scalar_const_op(46, 20, 2, 4, 0, 3, 0x4));
    const int m1 = p.add_alu(scalar_const_op(43, 20, 3, 5, 3, 3, 0x8));
    const int e = p.add_alu(add_export(0, temp_src(3)));
    p.exec(1, {set_r4, set_r5, m0, a1, s0, m1});
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(20, 0.5f, 0.25f, 0.75f, 1.0f);
    ubo.set_c(21, 0.25f, 0.5f, 0, 0);
    ubo.set_c(22, 0, 0, 0.25f, 0.75f);
    run_ps("sca_const_ops", p, ubo, {64, 128, 128, 191});
  }
  // 14) subsc1 (47, temp ímpar r5) + addsc0 (44): canais x/y.
  // x=subsc1 c20.w-r5.x=0.75-0.25=0.5 (r4.x=1 pegaria o temp errado)
  // y=addsc0 c20.x+r4.y=0.25+0.25=0.5
  {
    Prog p;
    const int set_r4 = p.add_alu(add_to(4, const_src(21), const_src(1)));
    const int set_r5 = p.add_alu(add_to(5, const_src(22), const_src(1)));
    const int s1 = p.add_alu(scalar_const_op(47, 20, 3, 5, 0, 3, 0x1));
    const int a0 = p.add_alu(scalar_const_op(44, 20, 0, 4, 1, 3, 0x2));
    const int e = p.add_alu(add_export(0, temp_src(3)));
    p.exec(1, {set_r4, set_r5, s1, a0});
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(20, 0.25f, 0, 0, 0.75f);
    ubo.set_c(21, 1.0f, 0.25f, 0, 0);
    ubo.set_c(22, 0.25f, 0, 0, 0);
    run_ps("sca_subsc1_addsc0", p, ubo, {128, 128, 0, 0});
  }
  // 15) abs/neg nos dois operandos do subsc/addsc.
  // x=addsc0 abs: |c20.w=-0.5|+|r4.x=-0.25|=0.75
  // y=subsc0 neg: -(c23.w=0.25) - (-(r4.x=-0.25)) = -0.5 -> clamp 0
  //   (sem neg seria 0.25-(-0.25)=0.5; só const neg: -0.25+0.25=0;
  //    só temp neg: 0.25-0.25=0 — y=0 não distingue, x distingue abs)
  // z=subsc0 neg: -(c24.w=0.75) - (-(r6.x=0.25)) = -0.5 -> 0
  //   (sem neg: 0.5; distingue neg em pelo menos um operando)
  {
    Prog p;
    const int set_r4 = p.add_alu(add_to(4, const_src(21), const_src(1)));
    const int set_r6 = p.add_alu(add_to(6, const_src(25), const_src(1)));
    const int a0 = p.add_alu(
        scalar_const_op(44, 20, 3, 4, 0, 3, 0x1, false, true));
    const int s0 = p.add_alu(
        scalar_const_op(46, 24, 3, 6, 0, 3, 0x4, true, false));
    const int e = p.add_alu(add_export(0, temp_src(3)));
    p.exec(1, {set_r4, set_r6, a0, s0});
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(20, 0, 0, 0, -0.5f);
    ubo.set_c(21, -0.25f, 0, 0, 0);
    ubo.set_c(24, 0, 0, 0, 0.75f);
    ubo.set_c(25, 0.25f, 0, 0, 0);
    run_ps("sca_const_abs_neg", p, ubo, {191, 0, 0, 0});
  }
  // 16) muls_prev2 (4): ps=0.5 (adds), a=c21.w=0.5 b=c21.x=1 -> 0.25
  {
    Prog p;
    const int set_ps = p.add_alu(scalar_op_const(0, 20, 5, 0));  // adds
    const int m = p.add_alu(scalar_op_const(4, 21, 3, 0xF));
    const int e = p.add_alu(add_export(0, temp_src(3)));
    p.exec(1, {set_ps, m});
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(20, 0, 0, 0, 0.5f);
    ubo.set_c(21, 1.0f, 0, 0, 0.5f);
    run_ps("sca_muls_prev2", p, ubo, {64, 64, 64, 64});
  }
  // 17) muls_prev2 com ps=-FLT_MAX -> -FLT_MAX (não -inf):
  // setp_clr ps=FLT_MAX; muls_prev a=-1 ps=-FLT_MAX;
  // muls_prev2 a=0.5 b=1 ps=-FLT_MAX; adds_prev a=FLT_MAX ps=0;
  // adds_prev a=0.5 -> r3=0.5. Sem o guard: -inf+FLT_MAX=NaN -> 0.
  {
    Prog p;
    const int clr = p.add_alu(scalar_op_const(33, 20, 5, 0));
    const int neg = p.add_alu(scalar_op_const(3, 21, 5, 0));  // muls_prev
    const int m = p.add_alu(scalar_op_const(4, 22, 5, 0));
    const int back = p.add_alu(scalar_op_const(1, 23, 5, 0));  // adds_prev
    const int fin = p.add_alu(scalar_op_const(1, 24, 3, 0xF));
    const int e = p.add_alu(add_export(0, temp_src(3)));
    p.exec(1, {clr, neg, m, back, fin});
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(21, 0, 0, 0, -1.0f);
    ubo.set_c(22, 1.0f, 0, 0, 0.5f);
    ubo.set_c(23, 0, 0, 0, 3.4028235e38f);
    ubo.set_c(24, 0, 0, 0, 0.5f);
    run_ps("sca_muls_prev2_guard", p, ubo, {128, 128, 128, 128});
  }

  // 18) retain_prev (50) escreve ps no dest: adds ps=0.5, retain -> r3
  {
    Prog p;
    const int set_ps = p.add_alu(scalar_op_const(0, 20, 5, 0));
    const int ret = p.add_alu(scalar_op_const(50, 20, 3, 0xF));
    const int e = p.add_alu(add_export(0, temp_src(3)));
    p.exec(1, {set_ps, ret});
    p.exec(2, {e});
    Ubo ubo;
    ubo.set_c(20, 0, 0, 0, 0.5f);
    run_ps("sca_retain_prev", p, ubo, {128, 128, 128, 128});
  }

  // 19) getGradients (opcode 18): VS exporta o0 = posição clip, PS lê
  // r0.xy (interpolador via pré-análise do fetch 18, sem textura).
  // Viewport 16x16, clip x/y em [-1,1]: ddx(x)=2/16=0.125, ddy(y)=
  // +0.125 (Vulkan: y_ndc -1 = topo, o0.y cresce p/ baixo na tela),
  // cruzadas 0. Resultado (ddx a, ddy a, ddx b, ddy b) * 4 +
  // (0,0.5,0.25,0): a=x,b=y -> (0.5,0.5,0.25,0.5);
  // a=y,b=x -> (0,1,0.75,0).
  // Permutação XZ/YW trocada mudaria os dois pixels.
  {
    Prog pvs;
    const int fetch = pvs.add_code(vfetch_instr(1, false));
    const int o0 = pvs.add_alu(add_export(0, temp_src(1)));
    const int pos = pvs.add_alu(add_export(62, temp_src(1)));
    pvs.exec(1, {fetch}, 1);
    pvs.exec(2, {o0, pos});
    TranslatedShader gvs;
    if (translate("grad_vs", ShaderStage::kVertex, pvs, gvs)) {
      for (int tc = 0; tc < 2; ++tc) {
        Prog p;
        const int g = p.add_code(
            get_gradients_instr(2, 0, tc == 0 ? 0 : 1, tc == 0 ? 1 : 0));
        Alu mul;
        mul.vec_opc = 1;
        mul.dest = 2;
        mul.src[0] = temp_src(2);
        mul.src[1] = const_src(2);
        mul.src[2] = const_src(1);
        const int m = p.add_alu(mul);
        const int add = p.add_alu(add_to(2, temp_src(2), const_src(3)));
        const int e = p.add_alu(add_export(0, temp_src(2)));
        p.exec(1, {g}, 1);
        p.exec(1, {m, add});
        p.exec(2, {e});
        Ubo ubo;
        ubo.set_c(2, 4.0f, 4.0f, 4.0f, 4.0f);
        ubo.set_c(3, 0.0f, 0.5f, 0.25f, 0.0f);
        const std::string name = tc == 0 ? "get_gradients_xy"
                                         : "get_gradients_yx";
        TranslatedShader ps;
        if (!translate(name, ShaderStage::kPixel, p, ps)) continue;
        CHECK(ps.texture_fetches.empty(),
              "%s: getGradients nao deve registrar textura", name.c_str());
        CHECK(ps.interpolator_mask & 1u,
              "%s: src r0 deve virar interpolador", name.c_str());
        std::array<uint8_t, 4> pixel{};
        if (!vk.render(gvs, ps, ubo, pixel)) {
          std::fprintf(stderr, "FAIL %s: render\n", name.c_str());
          ++failures;
          continue;
        }
        const std::array<int, 4> expected =
            tc == 0 ? std::array<int, 4>{128, 128, 64, 128}
                    : std::array<int, 4>{0, 255, 191, 0};
        std::printf("%s pixel=%u,%u,%u,%u esperado~%d,%d,%d,%d\n",
                    name.c_str(), pixel[0], pixel[1], pixel[2], pixel[3],
                    expected[0], expected[1], expected[2], expected[3]);
        for (int i = 0; i < 4; ++i)
          CHECK(std::abs(int(pixel[i]) - expected[i]) <= 2,
                "%s canal %d: %u != %d", name.c_str(), i, pixel[i],
                expected[i]);
      }
    }
  }

  // --- rejeições nomeadas
  auto expect_error = [&](const std::string& name, ShaderStage stage,
                          const Prog& prog, const std::string& needle) {
    TranslatedShader sh;
    std::string error;
    const auto ucode = prog.assemble();
    const bool ok = translate_shader(stage, ucode, sh, error);
    std::printf("%s erro='%s'\n", name.c_str(), error.c_str());
    CHECK(!ok && error.find(needle) != std::string::npos,
          "%s devia rejeitar com '%s'", name.c_str(), needle.c_str());
  };
  {
    Prog p;  // cond_call p/ fora da região CF
    const int e = p.add_alu(add_export(0, const_src(2)));
    p.cf(9, 99 | (1u << 13));
    p.exec(2, {e});
    expect_error("err_call_target", ShaderStage::kPixel, p, "cond_call");
  }
  {
    Prog p;  // loop_start skip fora da região CF
    const int e = p.add_alu(add_export(0, const_src(2)));
    p.cf(7, 99);
    p.exec(2, {e});
    expect_error("err_loop_skip", ShaderStage::kPixel, p, "loop_start");
  }
  {
    Prog p;  // alloc memexport em shader com branch
    const int e = p.add_alu(add_export(0, const_src(2)));
    p.cf(12, 0, 3u << 9);
    p.exec(3, {e}, 0, Prog::bool_w1(0, true));
    p.exec(2, {e});
    expect_error("err_alloc_memexport", ShaderStage::kPixel, p, "memexport");
  }
  {
    Prog p;  // vfetch com índice relativo
    auto vf = vfetch_instr(1, false);
    vf[0] |= 1u << 11;  // src_rel
    const int f = p.add_code(vf);
    const int e = p.add_alu(add_export(62, temp_src(1)));
    p.exec(1, {f}, 1);
    p.exec(2, {e});
    // rodada16: src_rel fmt57 vira SSBO (indice de r[aL].x), nao erro.
    TranslatedShader sh;
    if (translate("vfetch_ssbo_src_rel", ShaderStage::kVertex, p, sh))
      CHECK(sh.ssbo_fetches.size() == 1, "src_rel deve virar SSBO");
  }

  {
    Prog p;  // escalar 41: inválido no encoding
    const int bad = p.add_alu(scalar_op_const(41, 20, 3, 0xF));
    const int e = p.add_alu(add_export(0, temp_src(3)));
    p.exec(1, {bad});
    p.exec(2, {e});
    expect_error("err_scalar_41", ShaderStage::kPixel, p, "opcode 41");
  }

  if (failures) {
    std::fprintf(stderr, "shader_cf_test FAIL (%d)\n", failures);
    return 1;
  }
  std::printf("shader_cf_test PASS\n");
  return 0;
}
