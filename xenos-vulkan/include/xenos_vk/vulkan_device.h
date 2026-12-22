#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

namespace xenos_vk {

// Non-owning view of the host Vulkan device. The Android/runtime owner creates
// and destroys VkInstance/VkDevice, allowing surface and lifecycle ownership to
// remain in the application instead of this reusable library.
struct VulkanDeviceView {
    VkPhysicalDevice physical{VK_NULL_HANDLE};
    VkDevice device{VK_NULL_HANDLE};
    VkQueue graphics_queue{VK_NULL_HANDLE};
    uint32_t graphics_queue_family{};
    // Optional application-owned mutex shared by every user of this VkQueue.
    // The owner must outlive all attached views and queue submissions.
    std::mutex* graphics_queue_mutex{};
    VkPhysicalDeviceProperties properties{};
    VkPhysicalDeviceMemoryProperties memory{};
    std::vector<VkExtensionProperties> extensions;

    static bool attach(VkPhysicalDevice physical, VkDevice device,
                       VkQueue graphics_queue, uint32_t queue_family,
                       VulkanDeviceView& out, std::string& error,
                       std::mutex* graphics_queue_mutex = nullptr);
    bool supports_extension(const char* name) const noexcept;
};

// Minimal owning Vulkan device for native command-line/runtime hosts. It is
// headless: Android surface and swapchain ownership remain separate.
class VulkanDeviceOwner {
public:
    VulkanDeviceOwner() = default;
    ~VulkanDeviceOwner();
    VulkanDeviceOwner(const VulkanDeviceOwner&) = delete;
    VulkanDeviceOwner& operator=(const VulkanDeviceOwner&) = delete;

    bool create_headless(VulkanDeviceView& out, std::string& error);
    void shutdown() noexcept;

private:
    VkInstance instance_{VK_NULL_HANDLE};
    VkPhysicalDevice physical_{VK_NULL_HANDLE};
    VkDevice device_{VK_NULL_HANDLE};
    VkQueue queue_{VK_NULL_HANDLE};
    uint32_t queue_family_{};
};

struct VirtualGpuInfo {
    const char* name{"Xbox 360 Xenos"};
    uint32_t edram_bytes{10u * 1024u * 1024u};
    uint32_t edram_samples{4};
};

// Configuration-only virtual device state. Engine readiness is deliberately
// not represented until actual Xenos execution resources exist.

}  // namespace xenos_vk
