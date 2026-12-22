// Fixture integrada v194 (rodada 3): prova o wiring entre as frentes pelo
// caminho real PM4 type-3 -> DrawIntegration -> DrawBackend -> sink ->
// VulkanDrawRenderer -> host MRT (lavapipe), com readback de pixel:
//  1) bool/loop constants: SET_CONSTANT tipo 2 (b0) + tipo 3 (i0) ->
//     cond_exec b0/!b0 + loop i0 no PS -> pixel. Sem o wiring (UBO sem os
//     160 B / snapshot zerado) o resultado seria azul sem verde.
//  2) mips: textura 64x64 linear 8_8_8_8 com cadeia mip1/mip2 de cores
//     distintas; mip_min/mip_max da fetch constant forcam o nivel
//     amostrado (minificacao) -> pixel da cor do nivel.
//  3) resolve EDRAM copy com write_guest injetado (mesmo contrato que o
//     runner v194 injeta) -> textura guest escrita.
// Sem device Vulkan: sai 77 (skip), nao finge PASS.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <vector>

#include "f1_draw_integration.h"
#include "fixture_common.h"

using namespace xenos_draw;
using namespace f1_integration;

static int failures = 0;
#define CHECK(cond, ...)                                   \
  do {                                                     \
    if (!(cond)) {                                         \
      std::printf("FAIL %s:%d: ", __FILE__, __LINE__);     \
      std::printf(__VA_ARGS__);                            \
      std::printf("\n");                                   \
      ++failures;                                          \
    } else {                                               \
      std::printf("ok: ");                                 \
      std::printf(__VA_ARGS__);                            \
      std::printf("\n");                                   \
    }                                                      \
  } while (0)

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
  std::vector<uint8_t> readback(VkImage image, uint32_t w, uint32_t h) {
    VkBufferCreateInfo bci{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    bci.size = VkDeviceSize(w) * h * 4;
    bci.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    VkBuffer buffer;
    vkCreateBuffer(device, &bci, nullptr, &buffer);
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(device, buffer, &req);
    VkPhysicalDeviceMemoryProperties mem_props;
    vkGetPhysicalDeviceMemoryProperties(physical, &mem_props);
    uint32_t mem_type = UINT32_MAX;
    for (uint32_t i = 0; i < mem_props.memoryTypeCount; ++i)
      if ((req.memoryTypeBits & (1u << i)) &&
          (mem_props.memoryTypes[i].propertyFlags &
           (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
            VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) ==
              (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
               VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
        mem_type = i;
    VkMemoryAllocateInfo mai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    mai.allocationSize = req.size;
    mai.memoryTypeIndex = mem_type;
    VkDeviceMemory memory;
    vkAllocateMemory(device, &mai, nullptr, &memory);
    vkBindBufferMemory(device, buffer, memory, 0);
    VkCommandBufferAllocateInfo alloc{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
    alloc.commandPool = pool;
    alloc.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    alloc.commandBufferCount = 1;
    VkCommandBuffer cmd;
    vkAllocateCommandBuffers(device, &alloc, &cmd);
    VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vkBeginCommandBuffer(cmd, &begin);
    VkBufferImageCopy copy{};
    copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    copy.imageExtent = {w, h, 1};
    vkCmdCopyImageToBuffer(cmd, image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           buffer, 1, &copy);
    vkEndCommandBuffer(cmd);
    VkFenceCreateInfo fence_info{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    VkFence fence;
    vkCreateFence(device, &fence_info, nullptr, &fence);
    VkSubmitInfo submit{VK_STRUCTURE_TYPE_SUBMIT_INFO};
    submit.commandBufferCount = 1;
    submit.pCommandBuffers = &cmd;
    vkQueueSubmit(queue, 1, &submit, fence);
    vkWaitForFences(device, 1, &fence, VK_TRUE, 10'000'000'000ull);
    std::vector<uint8_t> pixels(size_t(w) * h * 4);
    uint8_t* mapped;
    vkMapMemory(device, memory, 0, pixels.size(), 0,
                reinterpret_cast<void**>(&mapped));
    std::memcpy(pixels.data(), mapped, pixels.size());
    vkUnmapMemory(device, memory);
    vkDestroyFence(device, fence, nullptr);
    vkFreeCommandBuffers(device, pool, 1, &cmd);
    vkDestroyBuffer(device, buffer, nullptr);
    vkFreeMemory(device, memory, nullptr);
    return pixels;
  }
};

struct Case {
  Harness& harness;
  fixture::Guest guest;
  std::map<uint32_t, uint32_t> regs;
  std::vector<std::string> logs;
  DrawIntegration integration;
  bool attached = false;

  explicit Case(Harness& h) : harness(h) {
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
    regs[reg::kRbDepthControl] = 0;  // draws repetidos sem depth test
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
    // Mesmo contrato do runner v194: range inteiro validado antes da copia.
    config.write_guest = [this](uint32_t addr, std::span<const std::byte> data) {
      if (uint64_t(addr) + data.size() > guest.mem.size()) return false;
      std::memcpy(guest.mem.data() + addr, data.data(), data.size());
      return true;
    };
    config.log = [this](const std::string& line) {
      logs.push_back(line);
      std::printf("log: %s\n", line.c_str());
    };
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
  void set_alu_const(uint32_t index, float x, float y, float z, float w) {
    // Bancos VS (0..255) e PS (256..511): escreve nos dois (fixture usa
    // as constantes no PS; rodada12 provou bancos separados no guest).
    send(0x2D, {index * 4, fixture::fbits(x), fixture::fbits(y),
                fixture::fbits(z), fixture::fbits(w)});
    send(0x2D, {(index + 256) * 4, fixture::fbits(x), fixture::fbits(y),
                fixture::fbits(z), fixture::fbits(w)});
  }
  void setup_common() {
    send(0x2D, {0, 0, 0, 0, 0});  // c0 = 0
    send(0x2D, {(1 << 16) | 0, 3 | ((0x10000 / 4) << 2), 2 | (18 << 2)});
    send(0x2D, {(1 << 16) | 6, 3 | ((0x11000 / 4) << 2), 0 | (6 << 2)});
    const auto vs = fixture::make_vs();
    std::vector<uint32_t> vs_packet = {0, uint32_t(vs.size())};
    vs_packet.insert(vs_packet.end(), vs.begin(), vs.end());
    send(0x2B, vs_packet);
  }
  void load_ps(const std::vector<uint32_t>& ps) {
    std::vector<uint32_t> ps_packet = {1, uint32_t(ps.size())};
    ps_packet.insert(ps_packet.end(), ps.begin(), ps.end());
    send(0x2B, ps_packet);
  }
  void draw() {
    const uint32_t initiator = 4 | (3 << 16);
    send(0x22, {0, initiator, 0x12000, 3 | (1u << 30)});
  }
  std::array<uint8_t, 4> center() {
    if (integration.color_target_image(0) == VK_NULL_HANDLE)
      return {0, 0, 0, 0};
    auto pixels = harness.readback(integration.color_target_image(0), 64, 64);
    const uint8_t* p = &pixels[(32 * 64 + 32) * 4];
    return {p[0], p[1], p[2], p[3]};
  }
  bool log_contains(const std::string& needle) {
    for (const auto& line : logs)
      if (line.find(needle) != std::string::npos) return true;
    return false;
  }
};

static bool near_px(const std::array<uint8_t, 4>& p, int r, int g, int b,
                    int a) {
  return std::abs(int(p[0]) - r) <= 2 && std::abs(int(p[1]) - g) <= 2 &&
         std::abs(int(p[2]) - b) <= 2 && std::abs(int(p[3]) - a) <= 2;
}

// PS: cond_exec b0 -> r1=vermelho(c2); cond_exec !b0 -> r1=azul(c3);
// loop i0 { r1 += verde(c4) }; oC0 = r1.
static std::vector<uint32_t> make_ps_bool_loop() {
  std::vector<uint32_t> u;
  auto exec = [](uint32_t code_index) {
    return fixture::cf_exec_word0(4 + code_index, 1, 0);  // 4 pares de CF
  };
  const uint32_t bool_true = (0u << 2) | (1u << 10);   // b0, cond=true
  const uint32_t bool_false = (0u << 2);               // b0, cond=false
  // CF0 alloc interpoladores; CF1/CF2 cond_exec; CF3 loop_start -> CF6;
  // CF4 body; CF5 loop_end -> CF4; CF6 exec_end.
  fixture::append(u, fixture::cf_pair(12, 0, fixture::cf_alloc_word1(2),
                                      3, exec(0), bool_true));
  fixture::append(u, fixture::cf_pair(3, exec(1), bool_false,
                                      7, 6, 0));
  fixture::append(u, fixture::cf_pair(1, exec(2), 0,
                                      8, 4, 0));
  fixture::append(u, fixture::cf_pair(2, exec(3), 0, 0, 0, 0));
  // Temp r20 (>=16): r0..15 lido com branch seria interpolador p/ o tradutor.
  fixture::append(u, fixture::alu(0, 20, false, 2, false, 0, false));  // r20=c2
  fixture::append(u, fixture::alu(0, 20, false, 3, false, 0, false));  // r20=c3
  fixture::append(u, fixture::alu(0, 20, false, 20, true, 4, false));  // r20+=c4
  fixture::append(u, fixture::alu(0, 0, true, 20, true, 0, false));    // oC0=r20
  return u;
}

// PS: oC0 = tfetch(tf2, r0.xy) * c5(1,1,1,1).
static std::vector<uint32_t> make_ps_tex() {
  std::vector<uint32_t> u;
  fixture::append(u, fixture::cf_pair(12, 0, fixture::cf_alloc_word1(2), 2,
                                      fixture::cf_exec_word0(1, 2, 0b0001), 0));
  fixture::append(u, fixture::tfetch(1, 2, 0));
  fixture::append(u, fixture::alu(1, 0, true, 1, true, 5, false));
  return u;
}

int main() {
  // Rodada33 frente B: este teste assere writeback guest do resolve;
  // modo 1 = stash+pack (default modo 2 pula o pack, sync preguicoso
  // coberto por resolve_stash_test + VM).
  setenv("F1_R32B_STASH", "1", 1);
  Harness harness;
  if (!harness.init()) {
    std::printf("SKIP sem device Vulkan\n");
    return 77;
  }

  // ---- 1) bool/loop via SET_CONSTANT -> draw -> pixel
  {
    Case c(harness);
    CHECK(c.attach(), "bool/loop attach");
    CHECK(c.log_contains("+guest-writeback"),
          "attach anuncia resolve+guest-writeback (write_guest injetado)");
    c.setup_common();
    c.set_alu_const(2, 1, 0, 0, 1);       // c2 vermelho
    c.set_alu_const(3, 0, 0, 1, 1);       // c3 azul
    c.set_alu_const(4, 0, 0.25f, 0, 0);   // c4 verde 0.25
    c.load_ps(make_ps_bool_loop());
    // SET_CONSTANT tipo 2 (bool): b0=1; tipo 3 (loop): i0 count=2 step=1.
    c.send(0x2D, {(2 << 16) | 0, 1u});
    c.send(0x2D, {(3 << 16) | 0, 2u | (1u << 16)});
    c.draw();
    auto p = c.center();
    std::printf("bool/loop b0=1 count=2 center=%u,%u,%u,%u\n", p[0], p[1],
                p[2], p[3]);
    CHECK(near_px(p, 255, 128, 0, 255),
          "b0=1 + loop x2: vermelho+0.5 verde (sem wiring seria azul)");
    CHECK(!c.log_contains("PM4_DRAW_SKIPPED"), "bool/loop: sem draw pulado");
    // Inverte: b0=0, count=1 -> azul + 0.25 verde. Prova snapshot novo.
    c.send(0x2D, {(2 << 16) | 0, 0u});
    c.send(0x2D, {(3 << 16) | 0, 1u | (1u << 16)});
    c.draw();
    p = c.center();
    std::printf("bool/loop b0=0 count=1 center=%u,%u,%u,%u\n", p[0], p[1],
                p[2], p[3]);
    CHECK(near_px(p, 0, 64, 255, 255),
          "b0=0 + loop x1: azul+0.25 verde (snapshot atualizado)");
    c.integration.shutdown();
  }

  // ---- 2) mips: nivel amostrado forcado por mip_min/mip_max
  {
    Case c(harness);
    // Textura linear 8_8_8_8 (x=byte baixo): base 64x64 vermelha em
    // 0x20000 (pitch 256 B), mip1 32x32 verde em 0x30000 (pitch 256 B,
    // stride 8192), mip2 16x16 azul em 0x32000.
    auto fill = [&](uint32_t addr, uint32_t size, uint32_t pitch_bytes,
                    uint8_t r, uint8_t g, uint8_t b) {
      for (uint32_t y = 0; y < size; ++y)
        for (uint32_t x = 0; x < size; ++x) {
          uint8_t* px = reinterpret_cast<uint8_t*>(c.guest.mem.data()) + addr +
                        y * pitch_bytes + x * 4;
          px[0] = r; px[1] = g; px[2] = b; px[3] = 255;
        }
    };
    fill(0x20000, 64, 256, 255, 0, 0);
    fill(0x30000, 32, 256, 0, 255, 0);
    fill(0x32000, 16, 256, 0, 0, 255);
    CHECK(c.attach(), "mip attach");
    c.setup_common();
    c.set_alu_const(5, 1, 1, 1, 1);
    c.load_ps(make_ps_tex());
    auto set_tf = [&](uint32_t mip_min, uint32_t mip_max) {
      // tf2 (grupo 2, offset 12): d0 type/pitch, d1 format/base,
      // d2 size, d3 swizzle, d4 mip_min/mip_max, d5 dimension/mip_addr.
      c.send(0x2D, {(1 << 16) | 12,
                    2u | (2u << 22),                    // type=texture, pitch=64
                    6u | 0x20000u,                      // 8_8_8_8, base
                    63u | (63u << 13),                  // 64x64
                    (0u | (1u << 3) | (2u << 6) | (3u << 9)) << 1,
                    (mip_min << 2) | (mip_max << 6),
                    (1u << 9) | 0x30000u});             // 2D, mip_address
    };
    set_tf(0, 0);
    c.draw();
    auto p = c.center();
    std::printf("mip min/max=0/0 center=%u,%u,%u,%u\n", p[0], p[1], p[2], p[3]);
    CHECK(near_px(p, 255, 0, 0, 255), "mip_max=0: amostra nivel base (vermelho)");
    set_tf(1, 2);
    c.draw();
    p = c.center();
    std::printf("mip min/max=1/2 center=%u,%u,%u,%u\n", p[0], p[1], p[2], p[3]);
    CHECK(p[0] < 60 && (p[1] > 200 || p[2] > 200),
          "mip_min=1: minificacao amostra mip1/mip2, nao o base (verde/azul)");
    set_tf(2, 2);
    c.draw();
    p = c.center();
    std::printf("mip min/max=2/2 center=%u,%u,%u,%u\n", p[0], p[1], p[2], p[3]);
    CHECK(near_px(p, 0, 0, 255, 255),
          "mip_min=mip_max=2: amostra exatamente o mip2 (azul, upload multi-nivel)");
    CHECK(!c.log_contains("PM4_DRAW_SKIPPED"), "mip: sem draw pulado");

    // ---- 3) resolve writeback guest (mesmo Case, RT com o ultimo draw)
    c.regs[reg::kRbModeControl] = 6;
    c.regs[0x2319] = 0x50000;
    c.regs[0x231A] = 64 | (64 << 16);
    c.regs[0x231B] = 6 << 7;
    c.regs[0x2318] = 0;
    c.draw();
    // Rodada34: resolve diferido 1-deep — completion explicita via
    // color_target_image (flush point) antes de ler guest/log.
    (void)c.integration.color_target_image(0);
    CHECK(c.integration.resolves_done() == 1, "resolve: resolves_done=1");
    CHECK(c.log_contains("PM4_RESOLVE_DONE") &&
              c.log_contains("guest_writeback=sim"),
          "resolve: log PM4_RESOLVE_DONE guest_writeback=sim");
    CHECK(!c.log_contains("PM4_RESOLVE_GUEST_WRITE_GATE"),
          "resolve: sem gate de writeback");
    const uint8_t* guest_px =
        reinterpret_cast<const uint8_t*>(c.guest.mem.data()) + 0x50000 +
        xenos_draw::xenos_tiled_offset_2d(32, 32, 64, 4);
    std::printf("resolve guest center B,G,R,A=%u,%u,%u,%u\n", guest_px[0],
                guest_px[1], guest_px[2], guest_px[3]);
    CHECK(guest_px[0] > 200 && guest_px[1] < 60 && guest_px[2] < 60 &&
              guest_px[3] == 255,
          "resolve: pixel azul do RT escrito na textura guest");
    c.integration.shutdown();
  }

  harness.shutdown();
  if (failures) {
    std::printf("wiring_v194_test FAIL failures=%d\n", failures);
    return 1;
  }
  std::printf("wiring_v194_test PASS\n");
  return 0;
}
