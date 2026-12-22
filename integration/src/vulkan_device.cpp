#include "xenos_vk/vulkan_device.h"

#include <algorithm>
#include <cstring>

namespace xenos_vk {

bool VulkanDeviceView::attach(VkPhysicalDevice physical, VkDevice device,
                              VkQueue graphics_queue, uint32_t queue_family,
                              VulkanDeviceView& out, std::string& error,
                              std::mutex* graphics_queue_mutex) {
    if (!physical || !device || !graphics_queue) {
        error = "Vulkan physical device, device, and graphics queue are required";
        return false;
    }

    VkPhysicalDeviceProperties properties{};
    VkPhysicalDeviceMemoryProperties memory{};
    vkGetPhysicalDeviceProperties(physical, &properties);
    vkGetPhysicalDeviceMemoryProperties(physical, &memory);
    if (properties.apiVersion < VK_API_VERSION_1_0) {
        error = "Vulkan 1.0 is required";
        return false;
    }

    uint32_t family_count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &family_count, nullptr);
    std::vector<VkQueueFamilyProperties> families(family_count);
    vkGetPhysicalDeviceQueueFamilyProperties(physical, &family_count, families.data());
    if (queue_family >= families.size() || !families[queue_family].queueCount ||
        !(families[queue_family].queueFlags & VK_QUEUE_GRAPHICS_BIT)) {
        error = "provided queue family does not support graphics";
        return false;
    }

    uint32_t extension_count = 0;
    VkResult result = vkEnumerateDeviceExtensionProperties(physical, nullptr,
                                                            &extension_count, nullptr);
    if (result != VK_SUCCESS) {
        error = "vkEnumerateDeviceExtensionProperties failed";
        return false;
    }
    std::vector<VkExtensionProperties> extensions(extension_count);
    result = vkEnumerateDeviceExtensionProperties(physical, nullptr,
                                                   &extension_count,
                                                   extensions.data());
    if (result != VK_SUCCESS) {
        error = "vkEnumerateDeviceExtensionProperties failed while reading extensions";
        return false;
    }

    VulkanDeviceView candidate{};
    candidate.physical = physical;
    candidate.device = device;
    candidate.graphics_queue = graphics_queue;
    candidate.graphics_queue_family = queue_family;
    candidate.graphics_queue_mutex = graphics_queue_mutex;
    candidate.properties = properties;
    candidate.memory = memory;
    candidate.extensions = std::move(extensions);
    out = std::move(candidate);
    return true;
}

VulkanDeviceOwner::~VulkanDeviceOwner() { shutdown(); }

bool VulkanDeviceOwner::create_headless(VulkanDeviceView& out,
                                        std::string& error) {
    if (instance_ || device_) {
        error = "headless Vulkan owner is already initialized";
        return false;
    }
    VkApplicationInfo app{};
    app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.pApplicationName = "F1 Xenos runtime";
    app.apiVersion = VK_API_VERSION_1_1;  // v193: SPIR-V 1.3 do draw
    VkInstanceCreateInfo instance_info{};
    instance_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instance_info.pApplicationInfo = &app;
    VkResult result = vkCreateInstance(&instance_info, nullptr, &instance_);
    if (result != VK_SUCCESS) {
        error = "vkCreateInstance failed: " + std::to_string(result);
        shutdown();
        return false;
    }
    uint32_t physical_count = 0;
    result = vkEnumeratePhysicalDevices(instance_, &physical_count, nullptr);
    if (result != VK_SUCCESS || !physical_count) {
        error = "no Vulkan physical device is available";
        shutdown();
        return false;
    }
    std::vector<VkPhysicalDevice> physical_devices(physical_count);
    result = vkEnumeratePhysicalDevices(instance_, &physical_count,
                                         physical_devices.data());
    if (result != VK_SUCCESS) {
        error = "vkEnumeratePhysicalDevices failed while reading devices";
        shutdown();
        return false;
    }
    for (VkPhysicalDevice candidate : physical_devices) {
        uint32_t family_count = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(candidate, &family_count, nullptr);
        std::vector<VkQueueFamilyProperties> families(family_count);
        vkGetPhysicalDeviceQueueFamilyProperties(candidate, &family_count,
                                                   families.data());
        for (uint32_t family = 0; family < family_count; ++family) {
            if (families[family].queueCount &&
                (families[family].queueFlags & VK_QUEUE_GRAPHICS_BIT)) {
                physical_ = candidate;
                queue_family_ = family;
                break;
            }
        }
        if (physical_) break;
    }
    if (!physical_) {
        error = "no Vulkan graphics queue family is available";
        shutdown();
        return false;
    }
    constexpr float priority = 1.0f;
    VkDeviceQueueCreateInfo queue_info{};
    queue_info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queue_info.queueFamilyIndex = queue_family_;
    queue_info.queueCount = 1;
    queue_info.pQueuePriorities = &priority;
    VkDeviceCreateInfo device_info{};
    device_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    device_info.queueCreateInfoCount = 1;
    device_info.pQueueCreateInfos = &queue_info;
    result = vkCreateDevice(physical_, &device_info, nullptr, &device_);
    if (result != VK_SUCCESS) {
        error = "vkCreateDevice failed: " + std::to_string(result);
        shutdown();
        return false;
    }
    vkGetDeviceQueue(device_, queue_family_, 0, &queue_);
    if (!VulkanDeviceView::attach(physical_, device_, queue_, queue_family_,
                                   out, error)) {
        shutdown();
        return false;
    }
    return true;
}

void VulkanDeviceOwner::shutdown() noexcept {
    if (device_) {
        (void)vkDeviceWaitIdle(device_);
        vkDestroyDevice(device_, nullptr);
    }
    if (instance_) vkDestroyInstance(instance_, nullptr);
    instance_ = VK_NULL_HANDLE;
    physical_ = VK_NULL_HANDLE;
    device_ = VK_NULL_HANDLE;
    queue_ = VK_NULL_HANDLE;
    queue_family_ = 0;
}

bool VulkanDeviceView::supports_extension(const char* name) const noexcept {
    if (!name) return false;
    return std::any_of(extensions.begin(), extensions.end(), [name](const auto& ext) {
        return std::strcmp(ext.extensionName, name) == 0;
    });
}


}  // namespace xenos_vk
