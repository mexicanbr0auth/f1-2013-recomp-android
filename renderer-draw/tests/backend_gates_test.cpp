// Teste dos gates fechados em 2026-12-21 (alpha test, rectangle list, MRT,
// resolve EDRAM, present shader/blit com letterbox) via DrawIntegration real
// (PM4 type-3 -> DrawBackend -> VulkanDrawRenderer -> host MRT) em lavapipe
// com readback por pixel. Sem device Vulkan: sai 77 (skip), não finge PASS.
//
// Build/run (host, sem CMake — arquivos de build fora da frente):
//   cd <repo>
//   g++ -std=c++20 -O2 -Wall -Wextra -Wno-missing-field-initializers
//     -Iintegration/build-host/vk-inc -Iintegration/include
//     -Ixenos-vulkan/include
//     -Irenderer-draw/include -Irenderer-draw/tests
//     -o /tmp/backend_gates_test
//     renderer-draw/tests/backend_gates_test.cpp
//     integration/src/draw_integration.cpp integration/src/pm4.cpp
//     renderer-draw/src/backend.cpp renderer-draw/src/shader.cpp
//     renderer-draw/src/state.cpp renderer-draw/src/vulkan_backend.cpp
//     -l:libvulkan.so.1 -pthread
//   VK_ICD_FILENAMES=/tmp/lavapipe/root/usr/share/vulkan/icd.d/lvp_icd.json
//   LD_LIBRARY_PATH=/tmp/lavapipe/root/usr/lib/x86_64-linux-gnu
//     /tmp/backend_gates_test /tmp   # escreve .spv p/ spirv-val
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <vector>

#include "f1_draw_integration.h"
#include "fixture_common.h"
#include "xenos_draw/vulkan_backend.h"

using namespace xenos_draw;
using namespace f1_integration;

static int failures = 0;
#define CHECK(cond, ...) \
  do { \
    if (!(cond)) { \
      std::printf("FAIL %s:%d: ", __FILE__, __LINE__); \
      std::printf(__VA_ARGS__); \
      std::printf("\n"); \
      ++failures; \
    } else { \
      std::printf("ok: "); \
      std::printf(__VA_ARGS__); \
      std::printf("\n"); \
    } \
  } while (0)

// ---------------------------------------------------------------- harness Vk
struct Harness {
  VkInstance instance{};
  VkPhysicalDevice physical{};
  VkDevice device{};
  VkQueue queue{};
  uint32_t qfamily = UINT32_MAX;
  VkCommandPool pool{};

  bool init() {
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
    app.apiVersion = VK_API_VERSION_1_1;
    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    ici.pApplicationInfo = &app;
    if (vkCreateInstance(&ici, nullptr, &instance) != VK_SUCCESS) return false;
    uint32_t count = 0;
    vkEnumeratePhysicalDevices(instance, &count, nullptr);
    if (!count) return false;
    std::vector<VkPhysicalDevice> devices(count);
    vkEnumeratePhysicalDevices(instance, &count, devices.data());
    physical = devices[0];
    VkPhysicalDeviceProperties props;
    vkGetPhysicalDeviceProperties(physical, &props);
    std::printf("device: %s\n", props.deviceName);
    uint32_t qcount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &qcount, nullptr);
    std::vector<VkQueueFamilyProperties> qprops(qcount);
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &qcount, qprops.data());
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
    VkCommandPoolCreateInfo pool_info{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
    pool_info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    pool_info.queueFamilyIndex = qfamily;
    return vkCreateCommandPool(device, &pool_info, nullptr, &pool) == VK_SUCCESS;
  }
  void shutdown() {
    if (device) vkDeviceWaitIdle(device);
    if (pool) vkDestroyCommandPool(device, pool, nullptr);
    if (device) vkDestroyDevice(device, nullptr);
    if (instance) vkDestroyInstance(instance, nullptr);
  }
  // Grava via callback, submete, espera fence.
  template <typename Fn>
  bool submit(Fn&& record) {
    VkCommandBufferAllocateInfo alloc{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
    alloc.commandPool = pool;
    alloc.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    alloc.commandBufferCount = 1;
    VkCommandBuffer cmd;
    if (vkAllocateCommandBuffers(device, &alloc, &cmd) != VK_SUCCESS) return false;
    VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vkBeginCommandBuffer(cmd, &begin);
    const bool ok = record(cmd);
    vkEndCommandBuffer(cmd);
    VkFenceCreateInfo fence_info{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    VkFence fence;
    vkCreateFence(device, &fence_info, nullptr, &fence);
    VkSubmitInfo submit_info{VK_STRUCTURE_TYPE_SUBMIT_INFO};
    submit_info.commandBufferCount = 1;
    submit_info.pCommandBuffers = &cmd;
    VkResult result = vkQueueSubmit(queue, 1, &submit_info, fence);
    if (result == VK_SUCCESS)
      result = vkWaitForFences(device, 1, &fence, VK_TRUE, 10'000'000'000ull);
    vkDestroyFence(device, fence, nullptr);
    vkFreeCommandBuffers(device, pool, 1, &cmd);
    return ok && result == VK_SUCCESS;
  }
  uint32_t host_memory_type(uint32_t type_bits) {
    VkPhysicalDeviceMemoryProperties mem_props;
    vkGetPhysicalDeviceMemoryProperties(physical, &mem_props);
    for (uint32_t i = 0; i < mem_props.memoryTypeCount; ++i)
      if ((type_bits & (1u << i)) &&
          (mem_props.memoryTypes[i].propertyFlags &
           (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
            VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) ==
              (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
               VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
        return i;
    return UINT32_MAX;
  }
  // Readback RGBA8 de imagem em TRANSFER_SRC (ou TRANSFER_DST, transiciona).
  std::vector<uint8_t> readback(VkImage image, uint32_t w, uint32_t h,
                                VkImageLayout layout) {
    VkBufferCreateInfo bci{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    bci.size = VkDeviceSize(w) * h * 4;
    bci.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    VkBuffer buffer;
    vkCreateBuffer(device, &bci, nullptr, &buffer);
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(device, buffer, &req);
    VkMemoryAllocateInfo mai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    mai.allocationSize = req.size;
    mai.memoryTypeIndex = host_memory_type(req.memoryTypeBits);
    VkDeviceMemory memory;
    vkAllocateMemory(device, &mai, nullptr, &memory);
    vkBindBufferMemory(device, buffer, memory, 0);
    submit([&](VkCommandBuffer cmd) {
      if (layout != VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL) {
        VkImageMemoryBarrier barrier{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
        barrier.oldLayout = layout;
        barrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.image = image;
        barrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT |
                                VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
        vkCmdPipelineBarrier(cmd,
                             VK_PIPELINE_STAGE_TRANSFER_BIT |
                                 VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                             VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, nullptr, 0,
                             nullptr, 1, &barrier);
      }
      VkBufferImageCopy copy{};
      copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
      copy.imageExtent = {w, h, 1};
      vkCmdCopyImageToBuffer(cmd, image,
                             VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, buffer, 1,
                             &copy);
      return true;
    });
    std::vector<uint8_t> pixels(size_t(w) * h * 4);
    uint8_t* mapped;
    vkMapMemory(device, memory, 0, pixels.size(), 0,
                reinterpret_cast<void**>(&mapped));
    std::memcpy(pixels.data(), mapped, pixels.size());
    vkUnmapMemory(device, memory);
    vkDestroyBuffer(device, buffer, nullptr);
    vkFreeMemory(device, memory, nullptr);
    return pixels;
  }
};

static const uint8_t* px(const std::vector<uint8_t>& pixels, uint32_t w,
                         uint32_t x, uint32_t y) {
  return &pixels[(size_t(y) * w + x) * 4];
}

// ---------------------------------------------------------------- caso PM4
struct Case {
  Harness& harness;
  fixture::Guest guest;
  std::map<uint32_t, uint32_t> regs;
  std::vector<std::string> logs;
  DrawIntegration integration;
  bool attached = false;

  explicit Case(Harness& h) : harness(h) {
    // Guest idêntico ao fixture: triângulo, cores R/G/B, índices, BC1 vermelho.
    const float pos[3][3] = {{-0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, 0.5f},
                             {0.0f, 0.5f, 0.5f}};
    for (int i = 0; i < 3; ++i)
      for (int c = 0; c < 3; ++c)
        guest.put32be(0x10000 + i * 12 + c * 4, fixture::fbits(pos[i][c]));
    const uint8_t colors[3][4] = {{255, 0, 0, 255}, {0, 255, 0, 255},
                                  {0, 0, 255, 255}};
    std::memcpy(guest.mem.data() + 0x11000, colors, 12);
    guest.put16be(0x12000, 0);
    guest.put16be(0x12002, 1);
    guest.put16be(0x12004, 2);
    uint8_t block[8] = {0x00, 0xF8, 0x1F, 0x00, 0, 0, 0, 0};
    std::memcpy(guest.mem.data() + 0x13000, block, 8);
    // Registradores (mesmos valores do stream do fixture).
    regs[reg::kPaClVportXScale + 0] = fixture::fbits(32);
    regs[reg::kPaClVportXScale + 1] = fixture::fbits(32);
    regs[reg::kPaClVportXScale + 2] = fixture::fbits(-32);
    regs[reg::kPaClVportXScale + 3] = fixture::fbits(32);
    regs[reg::kPaClVportXScale + 4] = fixture::fbits(1);
    regs[reg::kPaClVportXScale + 5] = fixture::fbits(0);
    regs[reg::kPaClVteCntl] = 0x3F;
    regs[reg::kPaScWindowScissorTl] = 0;
    regs[reg::kPaScWindowScissorBr] = 64 | (64 << 16);
    regs[reg::kPaScScreenScissorTl] = 0;
    regs[reg::kPaScScreenScissorBr] = 64 | (64 << 16);
    regs[reg::kRbSurfaceInfo] = 64;
    regs[reg::kRbColorMask] = 0xF;
    regs[reg::kRbDepthControl] = 2 | 4 | (1 << 4);
    regs[reg::kRbBlendControl0] = 1 | (1 << 16);
    regs[reg::kSqProgramCntl] = 0;
  }
  bool attach() {
    DrawIntegrationConfig config;
    config.physical = harness.physical;
    config.device = harness.device;
    config.queue = harness.queue;
    config.queue_family = harness.qfamily;
    config.rt_extent = {64, 64};
    config.rt_format = VK_FORMAT_R8G8B8A8_UNORM;
    config.read_reg = [this](uint32_t i) {
      auto it = regs.find(i);
      return it == regs.end() ? 0u : it->second;
    };
    config.read_guest = guest.reader();
    config.write_guest = [this](uint32_t addr, std::span<const std::byte> data) {
      if (uint64_t(addr) + data.size() > guest.mem.size()) return false;
      std::memcpy(guest.mem.data() + addr, data.data(), data.size());
      return true;
    };
    config.log = [this](const std::string& line) { logs.push_back(line); };
    std::string error;
    attached = integration.attach(std::move(config), error);
    if (!attached) std::printf("attach: %s\n", error.c_str());
    return attached;
  }
  void send(uint8_t opcode, const std::vector<uint32_t>& payload) {
    xenos_vk::PacketView packet;
    packet.kind = xenos_vk::PacketKind::type3;
    packet.opcode = opcode;
    packet.payload = payload;
    std::string error;
    integration.handle_packet(packet, error);
  }
  void setup_shaders(const std::vector<uint32_t>& ps) {
    send(0x2D, {0, 0, 0, 0, 0});  // c0 = 0
    send(0x2D, {(1 << 16) | 0, 3 | ((0x10000 / 4) << 2), 2 | (18 << 2)});
    send(0x2D, {(1 << 16) | 6, 3 | ((0x11000 / 4) << 2), 0 | (6 << 2)});
    send(0x2D, {(1 << 16) | 12, 2, 18 | ((0x13000 >> 12) << 12), 3 | (3 << 13),
                (0 | (1 << 3) | (2 << 6) | (3 << 9)) << 1, 0, 1 << 9});
    const auto vs = fixture::make_vs();
    std::vector<uint32_t> vs_packet = {0, uint32_t(vs.size())};
    vs_packet.insert(vs_packet.end(), vs.begin(), vs.end());
    send(0x2B, vs_packet);
    std::vector<uint32_t> ps_packet = {1, uint32_t(ps.size())};
    ps_packet.insert(ps_packet.end(), ps.begin(), ps.end());
    send(0x2B, ps_packet);
  }
  void draw(uint32_t prim_type, uint32_t num_indices) {
    const uint32_t initiator = prim_type | (num_indices << 16);
    send(0x22, {0, initiator, 0x12000, num_indices | (1u << 30)});
  }
  bool log_contains(const std::string& needle) {
    for (const auto& line : logs)
      if (line.find(needle) != std::string::npos) return true;
    return false;
  }
  std::vector<uint8_t> readback_rt(uint32_t index) {
    return harness.readback(integration.color_target_image(index), 64, 64,
                            VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
  }
};

// PS sem textura: oC0 = r0 (interpolador).
static std::vector<uint32_t> make_ps_plain() {
  std::vector<uint32_t> u;
  fixture::append(u, fixture::cf_pair(12, 0, fixture::cf_alloc_word1(2), 2,
                                      fixture::cf_exec_word0(1, 1, 0), 0));
  fixture::append(u, fixture::alu(0, 0, true, 0, true, 0, false));
  return u;
}
// PS MRT: oC0 = tex * r0, oC1 = r0.
static std::vector<uint32_t> make_ps_mrt() {
  std::vector<uint32_t> u;
  fixture::append(u, fixture::cf_pair(12, 0, fixture::cf_alloc_word1(2), 2,
                                      fixture::cf_exec_word0(1, 3, 0b0001), 0));
  fixture::append(u, fixture::tfetch(1, 2, 0));
  fixture::append(u, fixture::alu(1, 0, true, 1, true, 0, true));
  fixture::append(u, fixture::alu(0, 1, true, 0, true, 0, false));
  return u;
}

static void write_spv(const std::string& path, std::span<const uint32_t> spirv) {
  FILE* f = std::fopen(path.c_str(), "wb");
  if (!f) return;
  std::fwrite(spirv.data(), 4, spirv.size(), f);
  std::fclose(f);
  std::printf("spv: %s (%zu dwords)\n", path.c_str(), spirv.size());
}

int main(int argc, char** argv) {
  // Rodada33 frente B: este teste assere writeback guest do resolve;
  // modo 1 = stash+pack (default modo 2 pula o pack, sync preguicoso
  // coberto por resolve_stash_test + VM).
  setenv("F1_R32B_STASH", "1", 1);
  const std::string out_dir = argc > 1 ? argv[1] : ".";
  Harness harness;
  if (!harness.init()) {
    std::printf("SKIP sem device Vulkan\n");
    return 77;
  }

  // ---- unit: expand_rectangle_list gera 4o vértice d=a+c-b (c oposto a a)
  {
    PreparedDraw draw;
    draw.packet.prim_type = 8;
    draw.packet.source_select = 2;
    draw.packet.num_indices = 3;
    draw.vertex_count = 3;
    draw.vertex_data = {{{-0.5f, -0.5f, 0, 1}, {0.5f, -0.5f, 0, 1},
                         {0.5f, 0.5f, 0, 1}}};
    std::vector<std::vector<std::array<float, 4>>> expanded;
    std::vector<uint32_t> indices;
    std::string error;
    CHECK(expand_rectangle_list(draw, expanded, indices, error),
          "expand_rectangle_list: %s", error.c_str());
    CHECK(indices.size() == 6 && expanded[0].size() == 4 &&
              expanded[0][3][0] == -0.5f && expanded[0][3][1] == 0.5f,
          "rect: 6 indices, 4o vertice (-0.5,0.5)");
  }

  // ---- alpha test: passa com ref 0.5, descarta com ref 1.0 (func greater)
  for (float ref : {0.5f, 1.0f}) {
    Case c(harness);
    c.regs[reg::kRbColorControl] = 4 /*greater*/ | (1 << 3) /*alpha_test*/;
    c.regs[reg::kRbAlphaRef] = fixture::fbits(ref);
    CHECK(c.attach(), "alpha attach");
    c.setup_shaders(fixture::make_ps());
    c.draw(4, 3);
    auto pixels = c.readback_rt(0);
    const uint8_t* center = px(pixels, 64, 32, 32);
    std::printf("alpha ref=%.1f center=%u,%u,%u,%u rendered=%llu skipped=%llu\n",
                ref, center[0], center[1], center[2], center[3],
                (unsigned long long)c.integration.draws_rendered(),
                (unsigned long long)c.integration.draws_skipped());
    if (ref < 1.0f)
      CHECK(center[0] > 40, "alpha test greater 0.5: fragmento passa");
    else
      CHECK(center[0] == 0 && center[1] == 0 && center[2] == 0,
            "alpha test greater 1.0: discard (centro = clear)");
    CHECK(!c.log_contains("PM4_DRAW_SKIPPED"), "alpha: sem draw pulado");
    c.integration.shutdown();
  }
  // SPIR-V do alpha test p/ spirv-val externo.
  {
    PreparedDraw draw;
    std::string error;
    if (fixture::build_prepared_draw(draw, error)) {
      std::vector<uint32_t> patched;
      CHECK(apply_alpha_test_spirv(*draw.pixel_shader.spirv, 4, patched,
                                   error),
            "apply_alpha_test_spirv: %s", error.c_str());
      write_spv(out_dir + "/gates_alpha_ps.spv", patched);
    }
  }
  write_spv(out_dir + "/gates_present_vs.spv", present_vertex_spirv());
  write_spv(out_dir + "/gates_present_fs.spv", present_fragment_spirv());

  // ---- rectangle list: quad de UI cobre o canto gerado
  {
    Case c(harness);
    // a(-0.5,-0.5) b(0.5,-0.5) c(0.5,0.5): d gerado a+c-b=(-0.5,0.5).
    const float pos[3][3] = {{-0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, 0.5f},
                             {0.5f, 0.5f, 0.5f}};
    for (int i = 0; i < 3; ++i)
      for (int comp = 0; comp < 3; ++comp)
        c.guest.put32be(0x10000 + i * 12 + comp * 4,
                        fixture::fbits(pos[i][comp]));
    CHECK(c.attach(), "rect attach");
    c.setup_shaders(make_ps_plain());
    c.draw(8, 3);
    auto pixels = c.readback_rt(0);
    // NDC (-0.25,0.25) -> fb (24,24): fora do triângulo a,b,c, dentro do rect.
    const uint8_t* p = px(pixels, 64, 24, 24);
    const uint8_t* corner = px(pixels, 64, 2, 2);
    std::printf("rect px(24,24)=%u,%u,%u,%u corner=%u,%u,%u\n", p[0], p[1],
                p[2], p[3], corner[0], corner[1], corner[2]);
    CHECK(p[0] > 100 && p[2] > 100, "rect list: canto gerado desenhado (R/B altos)");
    CHECK(corner[0] < 10 && corner[1] < 10, "rect list: fora do quad = clear");
    CHECK(!c.log_contains("PM4_DRAW_SKIPPED"), "rect: sem draw pulado");
    c.integration.shutdown();
  }

  // ---- MRT: oC0+oC1, write mask do RT1 (só G), blend aditivo do RT1
  {
    Case c(harness);
    c.regs[reg::kRbColorMask] = 0xF | (0b0010 << 4);
    c.regs[0x2209] = 1 | (1 << 8) | (1 << 16) | (1 << 24);  // blend1 aditivo
    c.regs[reg::kRbDepthControl] = 0;  // 2o draw aditivo sem depth test
    CHECK(c.attach(), "mrt attach");
    c.setup_shaders(make_ps_mrt());
    c.draw(4, 3);
    auto rt0 = c.readback_rt(0);
    auto rt1 = c.readback_rt(1);
    const uint8_t* c0 = px(rt0, 64, 32, 32);
    const uint8_t* c1 = px(rt1, 64, 32, 32);
    std::printf("mrt rt0 center=%u,%u,%u rt1 center=%u,%u,%u\n", c0[0], c0[1],
                c0[2], c1[0], c1[1], c1[2]);
    CHECK(c0[0] > 40, "MRT: RT0 escrito");
    CHECK(c1[1] > 40 && c1[0] == 0 && c1[2] == 0,
          "MRT: RT1 escrito com write mask so-G");
    const int g_first = c1[1];
    c.draw(4, 3);  // sem clear: blend aditivo soma no RT1
    auto rt1b = c.readback_rt(1);
    const uint8_t* c1b = px(rt1b, 64, 32, 32);
    std::printf("mrt rt1 apos 2o draw G=%u (antes %d)\n", c1b[1], g_first);
    CHECK(c1b[1] > g_first + 30, "MRT: blend aditivo do RT1 aplicado");
    CHECK(!c.log_contains("PM4_DRAW_SKIPPED"), "mrt: sem draw pulado");
    c.integration.shutdown();
  }

  // ---- resolve EDRAM: RT0 -> textura guest 8_8_8_8 em 0x20000
  {
    Case c(harness);
    CHECK(c.attach(), "resolve attach");
    c.setup_shaders(fixture::make_ps());
    c.draw(4, 3);
    c.regs[reg::kRbModeControl] = 6;         // copy
    c.regs[0x2319] = 0x20000;                // RB_COPY_DEST_BASE
    c.regs[0x231A] = 64 | (64 << 16);        // RB_COPY_DEST_PITCH pitch|height<<16
    c.regs[0x231B] = 6 << 7;                 // RB_COPY_DEST_INFO fmt6=8_8_8_8
    c.regs[0x2318] = 0;                      // RB_COPY_CONTROL source RT0
    c.draw(4, 3);                            // draw de resolve
    (void)c.integration.color_target_image(0);  // r34: completion diferida
    CHECK(c.integration.resolves_done() == 1, "resolve: resolves_done=1");
    CHECK(c.log_contains("PM4_RESOLVE_DONE"), "resolve: log PM4_RESOLVE_DONE");
    const uint8_t* guest_px =
        reinterpret_cast<const uint8_t*>(c.guest.mem.data()) + 0x20000 +
        xenos_draw::xenos_tiled_offset_2d(32, 32, 64, 4);
    const uint8_t* guest_corner =
        reinterpret_cast<const uint8_t*>(c.guest.mem.data()) + 0x20000 +
        xenos_draw::xenos_tiled_offset_2d(2, 2, 64, 4);
    std::printf("resolve guest center B,G,R,A=%u,%u,%u,%u corner=%u,%u,%u,%u\n",
                guest_px[0], guest_px[1], guest_px[2], guest_px[3],
                guest_corner[0], guest_corner[1], guest_corner[2],
                guest_corner[3]);
    CHECK(guest_px[2] > 40 && guest_px[3] == 255,
          "resolve: pixel do RT copiado p/ textura guest");
    CHECK(guest_corner[2] == 0 && guest_corner[3] == 255,
          "resolve: canto = clear copiado");
    c.integration.shutdown();
  }

  // ---- resolve via SET_CONSTANT tipo 4 (rodada13): RB_COPY_* e
  // RB_MODECONTROL só no overlay do backend, CP zerado. Antes o sink lia
  // do CP e o resolve era dest=0 (sem writeback) — regressão do F1 real.
  {
    Case c(harness);
    CHECK(c.attach(), "resolve overlay attach");
    c.setup_shaders(fixture::make_ps());
    c.draw(4, 3);
    CHECK(c.regs.count(0x2319) == 0 && c.regs.count(reg::kRbModeControl) == 0,
          "resolve overlay: CP sem RB_COPY/RB_MODECONTROL");
    // SET_CONSTANT tipo 4 (base 0x2000): RB_COPY_CONTROL..DEST_INFO
    // (0x2318 = base+0x318; rodada26, antes 0x2006=COHER_DEST_BASE).
    c.send(0x2D, {(4 << 16) | 0x318, 0, 0x30000, 64 | (64 << 16), 6 << 7});
    // RB_MODECONTROL (0x2208 = base+0x208) = 6 (copy), também só overlay.
    c.send(0x2D, {(4 << 16) | 0x208, 6});
    c.draw(4, 3);  // draw de resolve
    (void)c.integration.color_target_image(0);  // r34: completion diferida
    CHECK(c.integration.resolves_seen() == 1 &&
              c.integration.resolves_done() == 1,
          "resolve overlay: seen=1 done=1 (dest do overlay, nao CP=0)");
    CHECK(c.log_contains("dest=0x00030000"),
          "resolve overlay: log dest=0x00030000");
    const uint8_t* guest_px =
        reinterpret_cast<const uint8_t*>(c.guest.mem.data()) + 0x30000 +
        xenos_draw::xenos_tiled_offset_2d(32, 32, 64, 4);
    CHECK(guest_px[2] > 40 && guest_px[3] == 255,
          "resolve overlay: pixel copiado p/ textura guest");
    c.integration.shutdown();
  }

  // ---- present geometria Android (rodada13): guest 1280x720 no RT
  // 2400x1080 (swapchain landscape) -> letterbox 1920x1080@240,0; e a
  // escolha de preTransform que evita a rotação/espremedura no G57.
  {
    F1SharedFrameState shared;
    shared.extent = {2400, 1080};
    shared.format = VK_FORMAT_R8G8B8A8_UNORM;
    shared.guest_x = 0;
    shared.guest_y = 0;
    shared.guest_width = 1280;
    shared.guest_height = 720;
    const PresentPlan plan = compute_present_plan(
        shared, {2400, 1080}, VK_FORMAT_R8G8B8A8_UNORM, true);
    CHECK(plan.src_rect.extent.width == 1280 &&
              plan.src_rect.extent.height == 720 &&
              plan.dst_rect.extent.width == 1920 &&
              plan.dst_rect.extent.height == 1080 &&
              plan.dst_rect.offset.x == 240 && plan.dst_rect.offset.y == 0,
          "present 2400x1080: src 1280x720 -> dst 1920x1080@240,0");
    const VkSurfaceTransformFlagsKHR all =
        VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR |
        VK_SURFACE_TRANSFORM_ROTATE_90_BIT_KHR |
        VK_SURFACE_TRANSFORM_ROTATE_180_BIT_KHR |
        VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR;
    CHECK(choose_present_pre_transform(
              all, VK_SURFACE_TRANSFORM_ROTATE_90_BIT_KHR) ==
              VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
          "preTransform: ROTATE_90 current -> IDENTITY (compositor rotaciona)");
    CHECK(choose_present_pre_transform(
              VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR,
              VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR) ==
              VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR,
          "preTransform: sem IDENTITY suportado -> currentTransform");
  }

  // ---- present: plano, shader fullscreen e blit, letterbox 64x64 -> 128x64
  {
    Case c(harness);
    CHECK(c.attach(), "present attach");
    c.setup_shaders(fixture::make_ps());
    c.draw(4, 3);
    // Rodada14 frente D: publish só no latch de fronteira — EVENT_WRITE_SHD
    // com presentation counter (opcode 0x58, payload[0] bit31), como o guest.
    c.send(0x58, {0x80000000u, 0, 0});
    auto& shared = c.integration.shared_frame();
    PresentPlan plan_shader, plan_blit, plan_mismatch;
    {
      std::lock_guard lock(shared.mutex);
      plan_shader = compute_present_plan(shared, {128, 64},
                                         VK_FORMAT_R8G8B8A8_UNORM, false);
      plan_blit = compute_present_plan(shared, {128, 64},
                                       VK_FORMAT_R8G8B8A8_UNORM, true);
      plan_mismatch = compute_present_plan(shared, {128, 64},
                                           VK_FORMAT_B8G8R8A8_UNORM, true);
    }
    // rodada15: present sempre shader (blit copiava alpha do RT e o
    // composite compunha sobre preto); capability/formato nao mudam.
    CHECK(plan_shader.use_shader && plan_blit.use_shader &&
              plan_mismatch.use_shader,
          "present plan: sempre shader (rodada15, alpha opaco)");
    CHECK(plan_shader.dst_rect.offset.x == 32 &&
              plan_shader.dst_rect.extent.width == 64 &&
              plan_shader.dst_rect.extent.height == 64,
          "present plan: letterbox dst_rect 64x64@32,0");
    CHECK(plan_shader.src_rect.extent.width == 64 &&
              plan_shader.src_rect.extent.height == 64,
          "present plan: src = regiao guest 64x64");

    // Imagem destino 128x64 + render pass clear (final TRANSFER_SRC p/ teste).
    auto make_dst = [&](VkImageUsageFlags usage, VkImage& image,
                        VkDeviceMemory& memory, VkImageView& view) {
      VkImageCreateInfo info{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
      info.imageType = VK_IMAGE_TYPE_2D;
      info.format = VK_FORMAT_R8G8B8A8_UNORM;
      info.extent = {128, 64, 1};
      info.mipLevels = 1;
      info.arrayLayers = 1;
      info.samples = VK_SAMPLE_COUNT_1_BIT;
      info.tiling = VK_IMAGE_TILING_OPTIMAL;
      info.usage = usage;
      info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
      vkCreateImage(harness.device, &info, nullptr, &image);
      VkMemoryRequirements req;
      vkGetImageMemoryRequirements(harness.device, image, &req);
      VkPhysicalDeviceMemoryProperties mem_props;
      vkGetPhysicalDeviceMemoryProperties(harness.physical, &mem_props);
      uint32_t mem_type = UINT32_MAX;
      for (uint32_t i = 0; i < mem_props.memoryTypeCount; ++i)
        if (req.memoryTypeBits & (1u << i)) mem_type = i;
      VkMemoryAllocateInfo alloc{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
      alloc.allocationSize = req.size;
      alloc.memoryTypeIndex = mem_type;
      vkAllocateMemory(harness.device, &alloc, nullptr, &memory);
      vkBindImageMemory(harness.device, image, memory, 0);
      VkImageViewCreateInfo vinfo{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
      vinfo.image = image;
      vinfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
      vinfo.format = VK_FORMAT_R8G8B8A8_UNORM;
      vinfo.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
      vkCreateImageView(harness.device, &vinfo, nullptr, &view);
    };

    // Shader fullscreen (sem TRANSFER_DST no destino).
    {
      VkImage dst;
      VkDeviceMemory dst_mem;
      VkImageView dst_view;
      make_dst(VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                   VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
               dst, dst_mem, dst_view);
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
      VkSubpassDescription subpass{};
      subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
      subpass.colorAttachmentCount = 1;
      subpass.pColorAttachments = &ref;
      VkSubpassDependency dep{};
      dep.srcSubpass = VK_SUBPASS_EXTERNAL;
      dep.dstSubpass = 0;
      dep.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
      dep.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
      dep.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
      VkRenderPassCreateInfo rp{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
      rp.attachmentCount = 1;
      rp.pAttachments = &att;
      rp.subpassCount = 1;
      rp.pSubpasses = &subpass;
      rp.dependencyCount = 1;
      rp.pDependencies = &dep;
      VkRenderPass render_pass;
      vkCreateRenderPass(harness.device, &rp, nullptr, &render_pass);
      VkFramebufferCreateInfo fb{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
      fb.renderPass = render_pass;
      fb.attachmentCount = 1;
      fb.pAttachments = &dst_view;
      fb.width = 128;
      fb.height = 64;
      fb.layers = 1;
      VkFramebuffer framebuffer;
      vkCreateFramebuffer(harness.device, &fb, nullptr, &framebuffer);
      PresentFallback fallback;
      std::string error;
      CHECK(fallback.attach(harness.physical, harness.device, error),
            "present fallback attach: %s", error.c_str());
      bool recorded = false;
      harness.submit([&](VkCommandBuffer cmd) {
        std::lock_guard lock(shared.mutex);
        recorded = fallback.record(cmd, render_pass, framebuffer, {128, 64},
                                   shared, plan_shader, error);
        return recorded;
      });
      CHECK(recorded, "present shader record: %s", error.c_str());
      auto pixels = harness.readback(dst, 128, 64,
                                     VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
      const uint8_t* center = px(pixels, 128, 64, 32);
      const uint8_t* bar_left = px(pixels, 128, 4, 32);
      const uint8_t* bar_right = px(pixels, 128, 124, 32);
      std::printf("present shader center=%u,%u,%u barL=%u barR=%u\n", center[0],
                  center[1], center[2], bar_left[0], bar_right[0]);
      CHECK(center[0] > 40, "present shader: centro amostrado do RT");
      CHECK(bar_left[0] == 0 && bar_right[0] == 0,
            "present shader: barras letterbox pretas");
      fallback.shutdown();
      vkDestroyFramebuffer(harness.device, framebuffer, nullptr);
      vkDestroyRenderPass(harness.device, render_pass, nullptr);
      vkDestroyImageView(harness.device, dst_view, nullptr);
      vkDestroyImage(harness.device, dst, nullptr);
      vkFreeMemory(harness.device, dst_mem, nullptr);
    }
    // Blit com letterbox.
    {
      VkImage dst;
      VkDeviceMemory dst_mem;
      VkImageView dst_view;
      make_dst(VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                   VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
               dst, dst_mem, dst_view);
      harness.submit([&](VkCommandBuffer cmd) {
        std::lock_guard lock(shared.mutex);
        record_present_blit(cmd, shared, plan_blit, dst, {128, 64}, false);
        return true;
      });
      auto pixels = harness.readback(dst, 128, 64,
                                     VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
      const uint8_t* center = px(pixels, 128, 64, 32);
      const uint8_t* bar_left = px(pixels, 128, 4, 32);
      const uint8_t* bar_right = px(pixels, 128, 124, 32);
      std::printf("present blit center=%u,%u,%u barL=%u barR=%u\n", center[0],
                  center[1], center[2], bar_left[0], bar_right[0]);
      CHECK(center[0] > 40, "present blit: centro escalado do RT");
      CHECK(bar_left[0] == 0 && bar_right[0] == 0,
            "present blit: barras letterbox pretas");
      vkDestroyImageView(harness.device, dst_view, nullptr);
      vkDestroyImage(harness.device, dst, nullptr);
      vkFreeMemory(harness.device, dst_mem, nullptr);
    }
    c.integration.shutdown();
  }

  harness.shutdown();
  if (failures) {
    std::printf("backend_gates_test FAIL (%d)\n", failures);
    return 1;
  }
  std::printf("backend_gates_test PASS\n");
  return 0;
}
