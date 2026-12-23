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
    // Rodada13: transforms p/ log/diagnóstico de rotação. extent_ é o
    // currentExtent (janela na orientação de exibição, ex. 2400x1080
    // landscape) e pre_transform_ é IDENTITY quando suportado (sem
    // pré-rotação: compositor rotaciona; ver choose_present_pre_transform).
    VkSurfaceTransformFlagBitsKHR current_transform() const noexcept {
        return current_transform_;
    }
    VkSurfaceTransformFlagBitsKHR pre_transform() const noexcept {
        return pre_transform_;
    }
    const std::vector<VkImage>& images() const noexcept { return images_; }
    // v193 integração: swapchain aceita blit (TRANSFER_DST) do host RT.
    bool transfer_dst_supported() const noexcept { return transfer_dst_; }
    // Rodada54e: modo de present escolhido (MAILBOX->FIFO_RELAXED->FIFO).
    VkPresentModeKHR present_mode() const noexcept { return present_mode_; }

private:
    void reset() noexcept;
    VkDevice device_{VK_NULL_HANDLE};
    VkSwapchainKHR swapchain_{VK_NULL_HANDLE};
    VkFormat format_{VK_FORMAT_UNDEFINED};
    VkExtent2D extent_{};
    VkSurfaceTransformFlagBitsKHR current_transform_{
        VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR};
    VkSurfaceTransformFlagBitsKHR pre_transform_{
        VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR};
    std::vector<VkImage> images_;
    bool transfer_dst_{};
    VkPresentModeKHR present_mode_{VK_PRESENT_MODE_FIFO_KHR};
};

}  // namespace xenos_vk
