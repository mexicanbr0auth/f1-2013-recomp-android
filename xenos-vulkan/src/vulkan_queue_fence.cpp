#include "xenos_vk/vulkan_queue_fence.h"

namespace xenos_vk {

VulkanQueueFence::~VulkanQueueFence() { reset(); }

bool VulkanQueueFence::initialize(const VulkanDeviceView& device,
                                  std::string& error) {
    reset();
    if (!device.device || !device.graphics_queue) {
        error = "Vulkan device and graphics queue are required for GPU fences";
        return false;
    }
    VkFenceCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    const VkResult result = vkCreateFence(device.device, &info, nullptr, &fence_);
    if (result != VK_SUCCESS) {
        error = "vkCreateFence failed: " + std::to_string(result);
        return false;
    }
    device_ = device.device;
    queue_ = device.graphics_queue;
    external_queue_mutex_ = device.graphics_queue_mutex;
    return true;
}

bool VulkanQueueFence::wait_for_prior_submissions(std::string& error) {
    if (!device_ || !queue_ || !fence_) {
        error = "Vulkan queue fence is not initialized";
        return false;
    }
    std::lock_guard lock(queue_mutex());
    VkResult result = vkResetFences(device_, 1, &fence_);
    if (result != VK_SUCCESS) {
        error = "vkResetFences failed: " + std::to_string(result);
        return false;
    }
    VkSubmitInfo submit{};
    submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    result = vkQueueSubmit(queue_, 1, &submit, fence_);
    if (result != VK_SUCCESS) {
        error = "vkQueueSubmit fence marker failed: " + std::to_string(result);
        return false;
    }
    submission_pending_ = true;
    result = vkWaitForFences(device_, 1, &fence_, VK_TRUE, 30'000'000'000ull);
    if (result != VK_SUCCESS) {
        error = result == VK_TIMEOUT
            ? "Vulkan queue fence timed out after 30 seconds"
            : "vkWaitForFences failed: " + std::to_string(result);
        return false;
    }
    submission_pending_ = false;
    return true;
}

void VulkanQueueFence::reset() noexcept {
    if (device_ && fence_) {
        std::lock_guard lock(queue_mutex());
        if (submission_pending_ && queue_) (void)vkQueueWaitIdle(queue_);
        vkDestroyFence(device_, fence_, nullptr);
    }
    fence_ = VK_NULL_HANDLE;
    queue_ = VK_NULL_HANDLE;
    device_ = VK_NULL_HANDLE;
    external_queue_mutex_ = nullptr;
    submission_pending_ = false;
}

}  // namespace xenos_vk
