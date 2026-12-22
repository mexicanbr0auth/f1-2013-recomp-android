#include "xenos_vk/vulkan_device.h"
#include "xenos_vk/vulkan_queue_fence.h"

#include <cstdio>
#include <chrono>
#include <future>
#include <mutex>
#include <thread>
#include <cstdlib>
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
    app.pApplicationName = "Xenos Vulkan attach smoke";
    app.apiVersion = VK_API_VERSION_1_0;
    VkInstanceCreateInfo instance_info{};
    instance_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instance_info.pApplicationInfo = &app;
    VkInstance instance = VK_NULL_HANDLE;
    check(vkCreateInstance(&instance_info, nullptr, &instance), "vkCreateInstance");

    uint32_t device_count = 0;
    check(vkEnumeratePhysicalDevices(instance, &device_count, nullptr),
          "vkEnumeratePhysicalDevices(count)");
    std::vector<VkPhysicalDevice> devices(device_count);
    check(vkEnumeratePhysicalDevices(instance, &device_count, devices.data()),
          "vkEnumeratePhysicalDevices(list)");

    VkPhysicalDevice physical = VK_NULL_HANDLE;
    uint32_t family_index = 0;
    for (auto candidate : devices) {
        uint32_t count = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(candidate, &count, nullptr);
        std::vector<VkQueueFamilyProperties> families(count);
        vkGetPhysicalDeviceQueueFamilyProperties(candidate, &count, families.data());
        for (uint32_t i = 0; i < count; ++i) {
            if (families[i].queueCount &&
                (families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)) {
                physical = candidate;
                family_index = i;
                break;
            }
        }
        if (physical) break;
    }
    if (!physical) {
        std::fputs("No graphics queue available\n", stderr);
        return 2;
    }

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
    std::mutex shared_queue_mutex;
    std::string error;
    if (!xenos_vk::VulkanDeviceView::attach(physical, device, queue, family_index,
                                             view, error, &shared_queue_mutex)) {
        std::fprintf(stderr, "VulkanDeviceView::attach failed: %s\n", error.c_str());
        vkDestroyDevice(device, nullptr);
        vkDestroyInstance(instance, nullptr);
        return 3;
    }
    if (view.graphics_queue_mutex != &shared_queue_mutex) {
        std::fputs("VulkanDeviceView did not retain the host queue mutex\n", stderr);
        vkDestroyDevice(device, nullptr);
        vkDestroyInstance(instance, nullptr);
        return 4;
    }
    xenos_vk::VulkanQueueFence fence;
    if (!fence.initialize(view, error)) {
        std::fprintf(stderr, "VulkanQueueFence::initialize failed: %s\n", error.c_str());
        vkDestroyDevice(device, nullptr);
        vkDestroyInstance(instance, nullptr);
        return 5;
    }
    std::promise<std::string> completion;
    auto result_future = completion.get_future();
    {
        std::unique_lock queue_lock(shared_queue_mutex);
        std::thread submitter([&fence, &completion] {
            std::string submit_error;
            const bool ok = fence.wait_for_prior_submissions(submit_error);
            completion.set_value(ok ? std::string{} : submit_error);
        });
        if (result_future.wait_for(std::chrono::milliseconds(50)) !=
            std::future_status::timeout) {
            submitter.join();
            std::fputs("fence bypassed the host-owned queue mutex\n", stderr);
            return 6;
        }
        // Destruction of this scope unlocks the host queue for the fence submit.
        queue_lock.unlock();
        if (submitter.joinable()) submitter.join();
    }
    const std::string submit_error = result_future.get();
    if (!submit_error.empty()) {
        std::fprintf(stderr, "shared-queue fence submission failed: %s\n", submit_error.c_str());
        return 7;
    }
    fence.reset();
    std::printf("PASS: %s queue family %u, host/runtime shared queue mutex serialized a Vulkan fence submit; no optional extensions enabled\n",
        view.properties.deviceName, view.graphics_queue_family);
    vkDestroyDevice(device, nullptr);
    vkDestroyInstance(instance, nullptr);
    return 0;
}
