#pragma once

#include "xenos_vk/vulkan_device.h"

#include <mutex>
#include <string>

namespace xenos_vk {

// A queue fence for the single GPU worker. Any other backend submission to the
// same VkQueue must hold queue_mutex() to satisfy Vulkan host synchronization.
class VulkanQueueFence {
public:
    VulkanQueueFence() = default;
    ~VulkanQueueFence();
    VulkanQueueFence(const VulkanQueueFence&) = delete;
    VulkanQueueFence& operator=(const VulkanQueueFence&) = delete;

    bool initialize(const VulkanDeviceView& device, std::string& error);
    bool wait_for_prior_submissions(std::string& error);
    void reset() noexcept;
    std::mutex& queue_mutex() noexcept {
        return external_queue_mutex_ ? *external_queue_mutex_ : owned_queue_mutex_;
    }

private:
    VkDevice device_{VK_NULL_HANDLE};
    VkQueue queue_{VK_NULL_HANDLE};
    VkFence fence_{VK_NULL_HANDLE};
    bool submission_pending_{};
    std::mutex owned_queue_mutex_;
    std::mutex* external_queue_mutex_{};
};

}  // namespace xenos_vk
