#include "xenos_vk/vulkan_buffer.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

static void check(VkResult result, const char* operation) {
    if (result != VK_SUCCESS) {
        std::fprintf(stderr, "%s failed: VkResult %d\n", operation, int(result));
        std::exit(1);
    }
}

int main() {
    VkApplicationInfo app{};
    app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.pApplicationName = "Xenos Vulkan buffer smoke";
    app.apiVersion = VK_API_VERSION_1_0;
    VkInstanceCreateInfo instance_info{};
    instance_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instance_info.pApplicationInfo = &app;
    VkInstance instance = VK_NULL_HANDLE;
    check(vkCreateInstance(&instance_info, nullptr, &instance), "vkCreateInstance");

    uint32_t count = 0;
    check(vkEnumeratePhysicalDevices(instance, &count, nullptr),
          "vkEnumeratePhysicalDevices(count)");
    std::vector<VkPhysicalDevice> devices(count);
    check(vkEnumeratePhysicalDevices(instance, &count, devices.data()),
          "vkEnumeratePhysicalDevices(list)");
    VkPhysicalDevice physical = VK_NULL_HANDLE;
    uint32_t family_index = 0;
    for (auto candidate : devices) {
        uint32_t family_count = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(candidate, &family_count, nullptr);
        std::vector<VkQueueFamilyProperties> families(family_count);
        vkGetPhysicalDeviceQueueFamilyProperties(candidate, &family_count,
                                                   families.data());
        for (uint32_t i = 0; i < family_count; ++i) {
            if (families[i].queueCount &&
                (families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)) {
                physical = candidate;
                family_index = i;
                break;
            }
        }
        if (physical) break;
    }
    if (!physical) return 2;

    constexpr float priority = 1.0f;
    VkDeviceQueueCreateInfo queue_info{};
    queue_info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queue_info.queueFamilyIndex = family_index;
    queue_info.queueCount = 1;
    queue_info.pQueuePriorities = &priority;
    VkDeviceCreateInfo device_info{};
    device_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    device_info.queueCreateInfoCount = 1;
    device_info.pQueueCreateInfos = &queue_info;
    VkDevice device = VK_NULL_HANDLE;
    check(vkCreateDevice(physical, &device_info, nullptr, &device), "vkCreateDevice");
    VkQueue queue = VK_NULL_HANDLE;
    vkGetDeviceQueue(device, family_index, 0, &queue);

    xenos_vk::VulkanDeviceView view{};
    std::string error;
    if (!xenos_vk::VulkanDeviceView::attach(physical, device, queue,
            family_index, view, error)) {
        std::fprintf(stderr, "device attach failed: %s\n", error.c_str());
        return 3;
    }
    constexpr VkDeviceSize bytes = 4096;
    xenos_vk::VulkanBuffer source, destination;
    if (!source.create(view, bytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT |
            VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, error) ||
        !destination.create(view, bytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT |
            VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, error)) {
        std::fprintf(stderr, "buffer creation failed: %s\n", error.c_str());
        return 4;
    }
    std::array<std::byte, bytes> input{};
    for (size_t i = 0; i < input.size(); ++i)
        input[i] = std::byte((i * 37u + 11u) & 0xFFu);
    if (!source.write(0, input, error)) {
        std::fprintf(stderr, "buffer write failed: %s\n", error.c_str());
        return 5;
    }

    VkCommandPoolCreateInfo pool_info{};
    pool_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    pool_info.queueFamilyIndex = family_index;
    VkCommandPool pool = VK_NULL_HANDLE;
    check(vkCreateCommandPool(device, &pool_info, nullptr, &pool),
          "vkCreateCommandPool");
    VkCommandBufferAllocateInfo alloc_info{};
    alloc_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    alloc_info.commandPool = pool;
    alloc_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    alloc_info.commandBufferCount = 1;
    VkCommandBuffer command = VK_NULL_HANDLE;
    check(vkAllocateCommandBuffers(device, &alloc_info, &command),
          "vkAllocateCommandBuffers");
    VkCommandBufferBeginInfo begin_info{};
    begin_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    check(vkBeginCommandBuffer(command, &begin_info), "vkBeginCommandBuffer");
    const VkBufferCopy copy{0, 0, bytes};
    vkCmdCopyBuffer(command, source.handle(), destination.handle(), 1, &copy);
    VkBufferMemoryBarrier barrier{};
    barrier.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
    barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    barrier.dstAccessMask = VK_ACCESS_HOST_READ_BIT;
    barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.buffer = destination.handle();
    barrier.offset = 0;
    barrier.size = bytes;
    vkCmdPipelineBarrier(command, VK_PIPELINE_STAGE_TRANSFER_BIT,
        VK_PIPELINE_STAGE_HOST_BIT, 0, 0, nullptr, 1, &barrier, 0, nullptr);
    check(vkEndCommandBuffer(command), "vkEndCommandBuffer");

    VkFenceCreateInfo fence_info{};
    fence_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    VkFence fence = VK_NULL_HANDLE;
    check(vkCreateFence(device, &fence_info, nullptr, &fence), "vkCreateFence");
    VkSubmitInfo submit{};
    submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit.commandBufferCount = 1;
    submit.pCommandBuffers = &command;
    check(vkQueueSubmit(queue, 1, &submit, fence), "vkQueueSubmit");
    check(vkWaitForFences(device, 1, &fence, VK_TRUE, 5'000'000'000ull),
          "vkWaitForFences");

    std::array<std::byte, bytes> output{};
    if (!destination.read(0, output, error)) {
        std::fprintf(stderr, "buffer read failed: %s\n", error.c_str());
        return 6;
    }
    if (!std::equal(input.begin(), input.end(), output.begin())) {
        std::fputs("GPU buffer copy mismatch\n", stderr);
        return 7;
    }
    std::printf("PASS: Vulkan buffer copy/readback on %s (%llu bytes, source flags 0x%x)\n",
        view.properties.deviceName, static_cast<unsigned long long>(bytes),
        source.memory_properties());

    check(vkDeviceWaitIdle(device), "vkDeviceWaitIdle");
    source = xenos_vk::VulkanBuffer{};
    destination = xenos_vk::VulkanBuffer{};
    vkDestroyFence(device, fence, nullptr);
    vkDestroyCommandPool(device, pool, nullptr);
    vkDestroyDevice(device, nullptr);
    vkDestroyInstance(instance, nullptr);
    return 0;
}
