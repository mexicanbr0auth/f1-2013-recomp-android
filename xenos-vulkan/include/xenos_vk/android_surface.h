#pragma once

#if !defined(__ANDROID__)
#error "AndroidSurface is available only in Android builds"
#endif

#include <android/native_window.h>
#include <vulkan/vulkan.h>

#include <cstdint>
#include <string>
#include <vector>

namespace xenos_vk {

// Owns VkSurfaceKHR only. The Android activity keeps ANativeWindow alive and
// owns VkInstance/VkDevice; destruction must happen before those objects die.
class AndroidSurface {
public:
    AndroidSurface() = default;
    ~AndroidSurface();
    AndroidSurface(const AndroidSurface&) = delete;
    AndroidSurface& operator=(const AndroidSurface&) = delete;
    AndroidSurface(AndroidSurface&& other) noexcept;
    AndroidSurface& operator=(AndroidSurface&& other) noexcept;

    bool create(VkInstance instance, VkPhysicalDevice physical,
                uint32_t present_queue_family, ANativeWindow* window,
                std::string& error);
    VkSurfaceKHR handle() const noexcept { return surface_; }
    VkInstance instance() const noexcept { return instance_; }
    VkPhysicalDevice physical_device() const noexcept { return physical_; }

private:
    void reset() noexcept;
    VkInstance instance_{VK_NULL_HANDLE};
    VkPhysicalDevice physical_{VK_NULL_HANDLE};
    VkSurfaceKHR surface_{VK_NULL_HANDLE};
};

class AndroidSwapchain {
public:
    AndroidSwapchain() = default;
    ~AndroidSwapchain();
    AndroidSwapchain(const AndroidSwapchain&) = delete;
    AndroidSwapchain& operator=(const AndroidSwapchain&) = delete;
    AndroidSwapchain(AndroidSwapchain&& other) noexcept;
    AndroidSwapchain& operator=(AndroidSwapchain&& other) noexcept;

    bool create(VkPhysicalDevice physical, VkDevice device,
                const AndroidSurface& surface, ANativeWindow* window,
                uint32_t graphics_queue_family, uint32_t present_queue_family,
                std::string& error);
    VkSwapchainKHR handle() const noexcept { return swapchain_; }
    VkFormat format() const noexcept { return format_; }
    VkExtent2D extent() const noexcept { return extent_; }
    const std::vector<VkImage>& images() const noexcept { return images_; }

private:
    void reset() noexcept;
    VkDevice device_{VK_NULL_HANDLE};
    VkSwapchainKHR swapchain_{VK_NULL_HANDLE};
    VkFormat format_{VK_FORMAT_UNDEFINED};
    VkExtent2D extent_{};
    std::vector<VkImage> images_;
};

}  // namespace xenos_vk
