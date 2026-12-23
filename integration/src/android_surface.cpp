#include "xenos_vk/android_surface.h"

#include "f1_draw_integration.h"  // choose_present_pre_transform (rodada13)

#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstring>
#include <utility>

namespace xenos_vk {

AndroidSurface::~AndroidSurface() { reset(); }

AndroidSurface::AndroidSurface(AndroidSurface&& other) noexcept
    : instance_(std::exchange(other.instance_, VK_NULL_HANDLE)),
      physical_(std::exchange(other.physical_, VK_NULL_HANDLE)),
      surface_(std::exchange(other.surface_, VK_NULL_HANDLE)) {}

AndroidSurface& AndroidSurface::operator=(AndroidSurface&& other) noexcept {
    if (this == &other) return *this;
    reset();
    instance_ = std::exchange(other.instance_, VK_NULL_HANDLE);
    physical_ = std::exchange(other.physical_, VK_NULL_HANDLE);
    surface_ = std::exchange(other.surface_, VK_NULL_HANDLE);
    return *this;
}

void AndroidSurface::reset() noexcept {
    if (surface_ && instance_) vkDestroySurfaceKHR(instance_, surface_, nullptr);
    surface_ = VK_NULL_HANDLE;
    physical_ = VK_NULL_HANDLE;
    instance_ = VK_NULL_HANDLE;
}

bool AndroidSurface::create(VkInstance instance, VkPhysicalDevice physical,
                            uint32_t present_queue_family,
                            ANativeWindow* window, std::string& error) {
    if (!instance || !physical || !window) {
        error = "Vulkan instance, physical device, and ANativeWindow are required";
        return false;
    }
    VkAndroidSurfaceCreateInfoKHR info{};
    info.sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR;
    info.window = window;
    VkSurfaceKHR candidate = VK_NULL_HANDLE;
    VkResult result = vkCreateAndroidSurfaceKHR(instance, &info, nullptr, &candidate);
    if (result != VK_SUCCESS) {
        error = "vkCreateAndroidSurfaceKHR failed: " + std::to_string(result);
        return false;
    }
    VkBool32 supported = VK_FALSE;
    result = vkGetPhysicalDeviceSurfaceSupportKHR(physical, present_queue_family,
                                                   candidate, &supported);
    if (result != VK_SUCCESS || !supported) {
        vkDestroySurfaceKHR(instance, candidate, nullptr);
        error = result == VK_SUCCESS
            ? "selected queue family cannot present to the Android surface"
            : "vkGetPhysicalDeviceSurfaceSupportKHR failed: " +
                  std::to_string(result);
        return false;
    }
    reset();
    instance_ = instance;
    physical_ = physical;
    surface_ = candidate;
    return true;
}

AndroidSwapchain::~AndroidSwapchain() { reset(); }

AndroidSwapchain::AndroidSwapchain(AndroidSwapchain&& other) noexcept
    : device_(std::exchange(other.device_, VK_NULL_HANDLE)),
      swapchain_(std::exchange(other.swapchain_, VK_NULL_HANDLE)),
      format_(std::exchange(other.format_, VK_FORMAT_UNDEFINED)),
      extent_(std::exchange(other.extent_, VkExtent2D{})),
      current_transform_(std::exchange(
          other.current_transform_, VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR)),
      pre_transform_(std::exchange(
          other.pre_transform_, VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR)),
      images_(std::move(other.images_)),
      transfer_dst_(std::exchange(other.transfer_dst_, false)),
      present_mode_(std::exchange(other.present_mode_,
                                  VK_PRESENT_MODE_FIFO_KHR)) {}

AndroidSwapchain& AndroidSwapchain::operator=(AndroidSwapchain&& other) noexcept {
    if (this == &other) return *this;
    reset();
    device_ = std::exchange(other.device_, VK_NULL_HANDLE);
    swapchain_ = std::exchange(other.swapchain_, VK_NULL_HANDLE);
    format_ = std::exchange(other.format_, VK_FORMAT_UNDEFINED);
    extent_ = std::exchange(other.extent_, VkExtent2D{});
    current_transform_ = std::exchange(
        other.current_transform_, VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR);
    pre_transform_ = std::exchange(other.pre_transform_,
                                   VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR);
    images_ = std::move(other.images_);
    transfer_dst_ = std::exchange(other.transfer_dst_, false);
    present_mode_ = std::exchange(other.present_mode_, VK_PRESENT_MODE_FIFO_KHR);
    return *this;
}

void AndroidSwapchain::reset() noexcept {
    if (swapchain_ && device_) vkDestroySwapchainKHR(device_, swapchain_, nullptr);
    swapchain_ = VK_NULL_HANDLE;
    device_ = VK_NULL_HANDLE;
    format_ = VK_FORMAT_UNDEFINED;
    extent_ = {};
    current_transform_ = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
    pre_transform_ = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
    images_.clear();
    transfer_dst_ = false;
    present_mode_ = VK_PRESENT_MODE_FIFO_KHR;
}

bool AndroidSwapchain::create(VkPhysicalDevice physical, VkDevice device,
                              const AndroidSurface& surface,
                              ANativeWindow* window,
                              uint32_t graphics_queue_family,
                              uint32_t present_queue_family,
                              std::string& error) {
    if (!physical || !device || !surface.handle() || !window ||
        surface.physical_device() != physical) {
        error = "matching physical device, device, surface, and window are required";
        return false;
    }

    VkSurfaceCapabilitiesKHR capabilities{};
    VkResult result = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(
        physical, surface.handle(), &capabilities);
    if (result != VK_SUCCESS) {
        error = "vkGetPhysicalDeviceSurfaceCapabilitiesKHR failed: " +
                std::to_string(result);
        return false;
    }
    if (!(capabilities.supportedUsageFlags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT)) {
        error = "surface images cannot be color attachments";
        return false;
    }

    uint32_t format_count = 0;
    result = vkGetPhysicalDeviceSurfaceFormatsKHR(physical, surface.handle(),
                                                   &format_count, nullptr);
    if (result != VK_SUCCESS || !format_count) {
        error = "surface has no queryable formats";
        return false;
    }
    std::vector<VkSurfaceFormatKHR> formats(format_count);
    result = vkGetPhysicalDeviceSurfaceFormatsKHR(physical, surface.handle(),
                                                   &format_count, formats.data());
    if (result != VK_SUCCESS) {
        error = "vkGetPhysicalDeviceSurfaceFormatsKHR failed: " +
                std::to_string(result);
        return false;
    }
    VkSurfaceFormatKHR chosen = formats.front();
    for (const auto& candidate : formats) {
        if ((candidate.format == VK_FORMAT_R8G8B8A8_UNORM ||
             candidate.format == VK_FORMAT_B8G8R8A8_UNORM) &&
            candidate.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            chosen = candidate;
            break;
        }
    }

    VkExtent2D extent = capabilities.currentExtent;
    if (extent.width == UINT32_MAX || extent.height == UINT32_MAX) {
        const int32_t width = ANativeWindow_getWidth(window);
        const int32_t height = ANativeWindow_getHeight(window);
        if (width <= 0 || height <= 0) {
            error = "Android window has zero or negative dimensions";
            return false;
        }
        extent.width = std::clamp(static_cast<uint32_t>(width),
                                  capabilities.minImageExtent.width,
                                  capabilities.maxImageExtent.width);
        extent.height = std::clamp(static_cast<uint32_t>(height),
                                   capabilities.minImageExtent.height,
                                   capabilities.maxImageExtent.height);
    }
    if (!extent.width || !extent.height) {
        error = "surface reports a zero-sized swapchain extent";
        return false;
    }

    // Rodada54e (tecnica presenter, clean-room): minImageCount>=3
    // (triple buffer) p/ acquire nao travar no compositor com
    // present-on-latch; clamp ao max da superficie. Rollback
    // F1_R54E_SWAPCHAIN_IMAGES=2 (legado min+1 em superficies min=1).
    uint32_t image_count = capabilities.minImageCount + 1;
    {
        const char* e = std::getenv("F1_R54E_SWAPCHAIN_IMAGES");
        const long want = e ? std::atol(e) : 3;
        if (want > 0)
            image_count = std::max(image_count, uint32_t(want));
    }
    if (capabilities.maxImageCount && image_count > capabilities.maxImageCount)
        image_count = capabilities.maxImageCount;
    VkCompositeAlphaFlagBitsKHR composite = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    if (!(capabilities.supportedCompositeAlpha & composite)) {
        constexpr std::array<VkCompositeAlphaFlagBitsKHR, 4> candidates{
            VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR,
            VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR,
            VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR,
            VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR};
        bool found = false;
        for (auto candidate : candidates) {
            if (capabilities.supportedCompositeAlpha & candidate) {
                composite = candidate;
                found = true;
                break;
            }
        }
        if (!found) {
            error = "surface reports no supported composite alpha mode";
            return false;
        }
    }

    const uint32_t queue_families[] = {graphics_queue_family,
                                       present_queue_family};
    VkSwapchainCreateInfoKHR info{};
    info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    info.surface = surface.handle();
    info.minImageCount = image_count;
    info.imageFormat = chosen.format;
    info.imageColorSpace = chosen.colorSpace;
    info.imageExtent = extent;
    info.imageArrayLayers = 1;
    info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    // v193 integração: blit host RT -> swapchain quando a superfície permite.
    const bool transfer_dst =
        (capabilities.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT) != 0;
    if (transfer_dst) info.imageUsage |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    if (graphics_queue_family != present_queue_family) {
        info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        info.queueFamilyIndexCount = 2;
        info.pQueueFamilyIndices = queue_families;
    } else {
        info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }
    // Rodada13 (bug real G57: LOADING deitado/espremido no centro):
    // preTransform=currentTransform promete pré-rotação, que exige
    // extent identity (w/h trocados em 90/270) + conteúdo rotacionado.
    // Aqui extent=currentExtent (landscape) e conteúdo sem rotação, logo
    // o correto é IDENTITY e o compositor rotaciona. Ver
    // f1_integration::choose_present_pre_transform.
    const VkSurfaceTransformFlagBitsKHR pre_transform =
        f1_integration::choose_present_pre_transform(
            capabilities.supportedTransforms, capabilities.currentTransform);
    info.preTransform = pre_transform;
    info.compositeAlpha = composite;
    // Rodada54e (tecnica presenter, clean-room; sem codigo copiado):
    // MAILBOX -> FIFO_RELAXED -> FIFO. MAILBOX descarta frame
    // enfileirado velho (latest wins), sem fila de present cheia
    // atrasando o latch novo (device v234: FIFO 90Hz re-blit
    // saturava BLASTBufferQueue). Com present-on-latch no host,
    // present so acontece em frame novo. Rollback
    // F1_R54E_PRESENT_MODE=fifo|fifo_relaxed|mailbox.
    VkPresentModeKHR present_mode = VK_PRESENT_MODE_FIFO_KHR;
    {
        uint32_t mode_count = 0;
        if (vkGetPhysicalDeviceSurfacePresentModesKHR(
                physical, surface.handle(), &mode_count, nullptr) ==
                VK_SUCCESS &&
            mode_count) {
            std::vector<VkPresentModeKHR> modes(mode_count);
            if (vkGetPhysicalDeviceSurfacePresentModesKHR(
                    physical, surface.handle(), &mode_count,
                    modes.data()) == VK_SUCCESS) {
                const char* e = std::getenv("F1_R54E_PRESENT_MODE");
                const VkPresentModeKHR wanted[] = {
                    VK_PRESENT_MODE_MAILBOX_KHR,
                    VK_PRESENT_MODE_FIFO_RELAXED_KHR,
                    VK_PRESENT_MODE_FIFO_KHR};
                for (VkPresentModeKHR candidate : wanted) {
                    if (e && std::strcmp(e, "fifo") == 0 &&
                        candidate != VK_PRESENT_MODE_FIFO_KHR)
                        continue;
                    if (e && std::strcmp(e, "fifo_relaxed") == 0 &&
                        candidate == VK_PRESENT_MODE_MAILBOX_KHR)
                        continue;
                    if (std::find(modes.begin(), modes.end(), candidate) !=
                        modes.end()) {
                        present_mode = candidate;
                        break;
                    }
                }
            }
        }
    }
    info.presentMode = present_mode;
    info.clipped = VK_TRUE;

    VkSwapchainKHR candidate = VK_NULL_HANDLE;
    result = vkCreateSwapchainKHR(device, &info, nullptr, &candidate);
    if (result != VK_SUCCESS) {
        error = "vkCreateSwapchainKHR failed: " + std::to_string(result);
        return false;
    }
    uint32_t actual_count = 0;
    result = vkGetSwapchainImagesKHR(device, candidate, &actual_count, nullptr);
    if (result == VK_SUCCESS) {
        std::vector<VkImage> images(actual_count);
        result = vkGetSwapchainImagesKHR(device, candidate, &actual_count,
                                         images.data());
        if (result == VK_SUCCESS) {
            reset();
            device_ = device;
            swapchain_ = candidate;
            format_ = chosen.format;
            extent_ = extent;
            current_transform_ = capabilities.currentTransform;
            pre_transform_ = pre_transform;
            images_ = std::move(images);
            transfer_dst_ = transfer_dst;
            present_mode_ = present_mode;
            return true;
        }
    }
    vkDestroySwapchainKHR(device, candidate, nullptr);
    error = "vkGetSwapchainImagesKHR failed: " + std::to_string(result);
    return false;
}

}  // namespace xenos_vk
