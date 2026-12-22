// Teste de integração host v193 (lavapipe): fixture PM4 do renderer-draw
// passando pelo MESMO wiring do APK — GpuCommandWorker (handler sob
// processor_mutex_) -> DrawIntegration::handle_packet -> DrawBackend
// (read_reg unlocked/recursivo na worker thread) -> sink ->
// VulkanDrawRenderer::record_draw no host RT -> publish F1SharedFrameState
// -> record_present_blit (mesma função do host Android) -> readback.
// Também exercita degradação: DRAW_INDX_BIN, draw predicado e opcode
// desconhecido são logados+pulados sem faultar o worker; INVALIDATE_STATE
// limpa overlay; EVENT_WRITE_SHD presentation counter marca fronteira e
// escreve contador no guest. Sem device Vulkan: exit 77 (skip).
#include <cstdio>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "f1_draw_integration.h"
#include "fixture_common.h"
#include "xenos_vk/gpu_worker.h"

namespace {

int failures = 0;
void check(bool condition, const char* what) {
    std::printf("%s %s\n", condition ? "ok  " : "FAIL", what);
    if (!condition) ++failures;
}

std::vector<uint32_t> fixture_stream() {
    using namespace fixture;
    std::vector<uint32_t> stream;
    auto push = [&](std::initializer_list<uint32_t> v) {
        stream.insert(stream.end(), v.begin(), v.end());
    };
    push({type0(reg::kPaClVportXScale, 6), fbits(32), fbits(32), fbits(-32),
          fbits(32), fbits(1), fbits(0)});
    push({type0(reg::kPaClVteCntl, 1), 0x3F});
    push({type0(reg::kPaScWindowScissorTl, 2), 0, 64 | (64 << 16)});
    push({type0(reg::kPaScScreenScissorTl, 2), 0, 64 | (64 << 16)});
    push({type0(reg::kRbSurfaceInfo, 1), 64});
    push({type0(reg::kRbColorMask, 1), 0xF});
    push({type0(reg::kRbDepthControl, 1), 2 | 4 | (1 << 4)});
    push({type0(reg::kRbBlendControl0, 1), 1 | (1 << 16)});
    push({type0(reg::kSqProgramCntl, 1), 0});
    push({type3(0x2D, 5), 0, 0, 0, 0, 0});
    push({type3(0x2D, 3), (1 << 16) | 0, 3 | ((0x10000 / 4) << 2),
          2 | (18 << 2)});
    push({type3(0x2D, 3), (1 << 16) | 6, 3 | ((0x11000 / 4) << 2),
          0 | (6 << 2)});
    push({type3(0x2D, 7), (1 << 16) | 12, 2, 18 | ((0x13000 >> 12) << 12),
          3 | (3 << 13), (0 | (1 << 3) | (2 << 6) | (3 << 9)) << 1, 0,
          1 << 9});
    const auto vs = make_vs();
    const auto ps = make_ps();
    push({type3(0x2B, uint32_t(2 + vs.size())), 0, uint32_t(vs.size())});
    stream.insert(stream.end(), vs.begin(), vs.end());
    push({type3(0x2B, uint32_t(2 + ps.size())), 1, uint32_t(ps.size())});
    stream.insert(stream.end(), ps.begin(), ps.end());
    const uint32_t initiator = 4 | (3 << 16);
    push({type3(0x22, 4), 0, initiator, 0x12000, 3 | (1u << 30)});
    return stream;
}

void fill_guest(fixture::Guest& guest) {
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
}

uint32_t guest_be32(const fixture::Guest& guest, uint32_t addr) {
    uint32_t v;
    std::memcpy(&v, guest.mem.data() + addr, 4);
    return __builtin_bswap32(v);
}

}  // namespace

int main() {
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
    app.apiVersion = VK_API_VERSION_1_1;
    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    ici.pApplicationInfo = &app;
    VkInstance instance = VK_NULL_HANDLE;
    if (vkCreateInstance(&ici, nullptr, &instance) != VK_SUCCESS) {
        std::printf("SKIP sem instance Vulkan\n");
        return 77;
    }
    uint32_t count = 0;
    vkEnumeratePhysicalDevices(instance, &count, nullptr);
    if (!count) {
        std::printf("SKIP sem device Vulkan\n");
        return 77;
    }
    std::vector<VkPhysicalDevice> devices(count);
    vkEnumeratePhysicalDevices(instance, &count, devices.data());
    VkPhysicalDevice physical = devices[0];
    VkPhysicalDeviceProperties props{};
    vkGetPhysicalDeviceProperties(physical, &props);
    std::printf("device: %s api %u.%u\n", props.deviceName,
                VK_API_VERSION_MAJOR(props.apiVersion),
                VK_API_VERSION_MINOR(props.apiVersion));
    uint32_t qcount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &qcount, nullptr);
    std::vector<VkQueueFamilyProperties> qprops(qcount);
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &qcount, qprops.data());
    uint32_t qfamily = UINT32_MAX;
    for (uint32_t i = 0; i < qcount; ++i)
        if (qprops[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) qfamily = i;
    if (qfamily == UINT32_MAX) return 77;
    float prio = 1.0f;
    VkDeviceQueueCreateInfo qci{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
    qci.queueFamilyIndex = qfamily;
    qci.queueCount = 1;
    qci.pQueuePriorities = &prio;
    VkDeviceCreateInfo dci{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    dci.queueCreateInfoCount = 1;
    dci.pQueueCreateInfos = &qci;
    VkDevice device = VK_NULL_HANDLE;
    if (vkCreateDevice(physical, &dci, nullptr, &device) != VK_SUCCESS)
        return 77;
    VkQueue queue = VK_NULL_HANDLE;
    vkGetDeviceQueue(device, qfamily, 0, &queue);
    std::mutex queue_mutex;

    fixture::Guest guest;
    fill_guest(guest);
    F1SharedFrameState shared{};
    f1_integration::DrawIntegration integration;
    std::unique_ptr<xenos_vk::GpuCommandWorker> worker;

    f1_integration::DrawIntegrationConfig config{};
    config.physical = physical;
    config.device = device;
    config.queue = queue;
    config.queue_family = qfamily;
    config.queue_mutex = &queue_mutex;
    config.rt_extent = {64, 64};
    config.rt_format = VK_FORMAT_R8G8B8A8_UNORM;
    config.shared_frame = &shared;
    // read_reg na worker thread sob processor_mutex_: caminho unlocked +
    // prova do mutex recursivo (read_register relocka na mesma thread).
    config.read_reg = [&worker](uint32_t index) {
        const uint32_t unlocked = worker->read_register_from_handler(index);
        uint32_t relocked = 0xDEADBEEF;
        if (!worker->read_register(index, relocked) || relocked != unlocked)
            std::printf("FAIL read_reg unlocked/recursivo divergiu reg=0x%x\n",
                        index);
        return unlocked;
    };
    config.read_guest = guest.reader();
    config.log = [](const std::string& line) {
        std::printf("log: %s\n", line.c_str());
    };
    std::string error;
    check(integration.attach(config, error), "DrawIntegration::attach");

    worker = std::make_unique<xenos_vk::GpuCommandWorker>(
        [&integration](const xenos_vk::PacketView& packet,
                       std::string& packet_error) {
            return integration.handle_packet(packet, packet_error);
        },
        64, 1u << 20, xenos_vk::GpuCommandWorker::CompletionHandler{},
        xenos_vk::GpuCommandWorker::ReadGpuDword{},
        [&guest](uint32_t address, uint32_t value, std::string& write_error) {
            if (uint64_t(address) + 4 > guest.mem.size()) {
                write_error = "writeback fora do guest fixture";
                return false;
            }
            guest.put32be(address, value);  // como write_be32 do runner
            return true;
        });

    auto submit_and_wait = [&](const std::vector<uint32_t>& stream,
                               const char* what) {
        uint64_t ticket = 0;
        std::string submit_error;
        if (!worker->submit(stream, ticket, submit_error)) {
            std::printf("FAIL submit %s: %s\n", what, submit_error.c_str());
            ++failures;
            return;
        }
        const auto completion =
            worker->wait(ticket, std::chrono::seconds(15));
        if (completion.status != xenos_vk::WorkerStatus::completed) {
            std::printf("FAIL worker %s: %s\n", what,
                        completion.error.c_str());
            ++failures;
        } else {
            std::printf("ok   worker completed: %s\n", what);
        }
    };

    // Stream 1: draw fixture + degradações + invalidate + present counter.
    std::vector<uint32_t> stream1 = fixture_stream();
    auto push = [&](std::initializer_list<uint32_t> v) {
        stream1.insert(stream1.end(), v.begin(), v.end());
    };
    push({fixture::type3(0x34, 1), 0});                 // DRAW_INDX_BIN: skip
    push({fixture::type3(0x22, 4) | 1u, 0, 0, 0, 0});   // predicado: skip
    push({fixture::type3(0x77, 1), 0x12345678});        // desconhecido: skip
    push({fixture::type3(0x3B, 1), 0});                 // INVALIDATE_STATE
    submit_and_wait(stream1, "stream1 draw+skips+invalidate");
    // Rodada14 frente D: draw sozinho NÃO publica (present não pode ver
    // passe parcial); publicação é o latch em fronteira de frame.
    check(shared.sequence == 0 && shared.image == VK_NULL_HANDLE,
          "sem latch: shared nao publicado apos draw");
    submit_and_wait({fixture::type3(0x58, 3), 0x80000000u, 0x14000, 0},
                    "stream1 present ctr (fronteira)");
    check(integration.draws_rendered() == 1, "draws_rendered==1");
    check(integration.draws_skipped() == 2, "draws_skipped==2 (BIN+predicado)");
    check(integration.packets_skipped() == 1, "packets_skipped==1 (0x77)");
    check(integration.frame_boundaries() == 1, "frame_boundaries==1");
    check(shared.sequence == 1 && shared.image != VK_NULL_HANDLE,
          "shared frame publicado sequence=1");
    check(guest_be32(guest, 0x14000) == 1,
          "presentation counter escrito no guest ==1");

    // Present blit (mesma função do host) p/ imagem offscreen + readback.
    auto present_and_readback = [&](const char* what) {
        VkImage dst = VK_NULL_HANDLE;
        VkDeviceMemory dst_mem = VK_NULL_HANDLE;
        VkImageCreateInfo ici2{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        ici2.imageType = VK_IMAGE_TYPE_2D;
        ici2.format = VK_FORMAT_R8G8B8A8_UNORM;
        ici2.extent = {64, 64, 1};
        ici2.mipLevels = 1;
        ici2.arrayLayers = 1;
        ici2.samples = VK_SAMPLE_COUNT_1_BIT;
        ici2.tiling = VK_IMAGE_TILING_OPTIMAL;
        ici2.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                     VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
        vkCreateImage(device, &ici2, nullptr, &dst);
        VkMemoryRequirements req{};
        vkGetImageMemoryRequirements(device, dst, &req);
        VkPhysicalDeviceMemoryProperties mem_props{};
        vkGetPhysicalDeviceMemoryProperties(physical, &mem_props);
        uint32_t mem_type = UINT32_MAX;
        for (uint32_t i = 0; i < mem_props.memoryTypeCount; ++i)
            if (req.memoryTypeBits & (1u << i)) mem_type = i;
        VkMemoryAllocateInfo mai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        mai.allocationSize = req.size;
        mai.memoryTypeIndex = mem_type;
        vkAllocateMemory(device, &mai, nullptr, &dst_mem);
        vkBindImageMemory(device, dst, dst_mem, 0);

        VkBuffer readback = VK_NULL_HANDLE;
        VkDeviceMemory readback_mem = VK_NULL_HANDLE;
        VkBufferCreateInfo bci{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
        bci.size = 64 * 64 * 4;
        bci.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
        vkCreateBuffer(device, &bci, nullptr, &readback);
        vkGetBufferMemoryRequirements(device, readback, &req);
        mem_type = UINT32_MAX;
        for (uint32_t i = 0; i < mem_props.memoryTypeCount; ++i)
            if ((req.memoryTypeBits & (1u << i)) &&
                (mem_props.memoryTypes[i].propertyFlags &
                 (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                  VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) ==
                    (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                     VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
                mem_type = i;
        mai.allocationSize = req.size;
        mai.memoryTypeIndex = mem_type;
        vkAllocateMemory(device, &mai, nullptr, &readback_mem);
        vkBindBufferMemory(device, readback, readback_mem, 0);

        VkCommandPool pool = VK_NULL_HANDLE;
        VkCommandPoolCreateInfo pool_info{
            VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
        pool_info.queueFamilyIndex = qfamily;
        vkCreateCommandPool(device, &pool_info, nullptr, &pool);
        VkCommandBuffer cmd = VK_NULL_HANDLE;
        VkCommandBufferAllocateInfo alloc{
            VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
        alloc.commandPool = pool;
        alloc.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        alloc.commandBufferCount = 1;
        vkAllocateCommandBuffers(device, &alloc, &cmd);
        VkCommandBufferBeginInfo begin{
            VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
        vkBeginCommandBuffer(cmd, &begin);
        {
            std::lock_guard frame_lock(shared.mutex);
            f1_integration::record_present_blit(cmd, shared, dst, {64, 64},
                                                false);
            shared.presented_sequence = shared.sequence;
        }
        VkImageMemoryBarrier barrier{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
        barrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        barrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.image = dst;
        barrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
        vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
                             VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, nullptr, 0,
                             nullptr, 1, &barrier);
        VkBufferImageCopy copy{};
        copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        copy.imageExtent = {64, 64, 1};
        vkCmdCopyImageToBuffer(cmd, dst, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                               readback, 1, &copy);
        vkEndCommandBuffer(cmd);
        VkFence fence = VK_NULL_HANDLE;
        VkFenceCreateInfo fence_info{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
        vkCreateFence(device, &fence_info, nullptr, &fence);
        VkSubmitInfo submit{VK_STRUCTURE_TYPE_SUBMIT_INFO};
        submit.commandBufferCount = 1;
        submit.pCommandBuffers = &cmd;
        {
            std::lock_guard queue_lock(queue_mutex);
            vkQueueSubmit(queue, 1, &submit, fence);
        }
        const VkResult wait =
            vkWaitForFences(device, 1, &fence, VK_TRUE, 10'000'000'000ull);
        check(wait == VK_SUCCESS, what);
        uint8_t* pixels = nullptr;
        vkMapMemory(device, readback_mem, 0, 64 * 64 * 4, 0,
                    reinterpret_cast<void**>(&pixels));
        const uint8_t* center = pixels + (32 * 64 + 32) * 4;
        const uint8_t* corner = pixels + (2 * 64 + 2) * 4;
        std::printf("%s center RGBA=%u,%u,%u,%u corner=%u,%u,%u,%u\n", what,
                    center[0], center[1], center[2], center[3], corner[0],
                    corner[1], corner[2], corner[3]);
        check(center[0] > 40 && center[0] > center[1] &&
                  center[0] > center[2],
              "centro vermelho (interpolador x textura BC1)");
        check(corner[0] < 10 && corner[1] < 10 && corner[2] < 10,
              "canto = clear preto");
        vkUnmapMemory(device, readback_mem);
        vkDestroyFence(device, fence, nullptr);
        vkDestroyCommandPool(device, pool, nullptr);
        vkDestroyBuffer(device, readback, nullptr);
        vkFreeMemory(device, readback_mem, nullptr);
        vkDestroyImage(device, dst, nullptr);
        vkFreeMemory(device, dst_mem, nullptr);
    };
    present_and_readback("present blit frame1");

    // Stream 2: mesmo draw de novo (worker não faultou; overlay foi limpo
    // pelo INVALIDATE, constantes/shaders reenviados; clear por fronteira).
    std::vector<uint32_t> stream2 = fixture_stream();
    stream2.insert(stream2.end(),
                   {fixture::type3(0x58, 3), 0x80000000u, 0x14000, 0});
    submit_and_wait(stream2, "stream2 draw apos skips/invalidate");
    check(integration.draws_rendered() == 2, "draws_rendered==2");
    check(shared.sequence == 2, "shared sequence==2");
    check(guest_be32(guest, 0x14000) == 2,
          "presentation counter escrito no guest ==2");
    present_and_readback("present blit frame2");

    // Stream 3 (rodada14 frente D): latch por VdSwap sem EVENT_WRITE_SHD —
    // swap_count avança (como __imp__VdSwap) e o draw front texturizado
    // fullscreen latcha o snapshot.
    shared.swap_count.fetch_add(1, std::memory_order_release);
    submit_and_wait(fixture_stream(), "stream3 draw apos VdSwap");
    check(integration.draws_rendered() == 3, "draws_rendered==3");
    check(shared.sequence == 3, "latch por swap: shared sequence==3");
    present_and_readback("present blit frame3 (latch swap)");

    worker->shutdown();
    worker.reset();
    integration.shutdown();
    check(shared.image == VK_NULL_HANDLE, "shutdown despublica host RT");
    vkDestroyDevice(device, nullptr);
    vkDestroyInstance(instance, nullptr);
    if (failures) {
        std::printf("integration_fixture_test FAIL failures=%d\n", failures);
        return 1;
    }
    std::printf("integration_fixture_test PASS\n");
    return 0;
}
