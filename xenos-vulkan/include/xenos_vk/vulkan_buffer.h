#pragma once

#include "xenos_vk/vulkan_device.h"

#include <cstddef>
#include <span>
#include <string>

namespace xenos_vk {

// Host-visible Vulkan allocation for guest-backed vertex/index/storage data.
// On unified-memory GPUs, host-visible + device-local may be one allocation;
// the caller must still issue Vulkan barriers before device reads.
class VulkanBuffer {
public:
    VulkanBuffer() = default;
    ~VulkanBuffer();
    VulkanBuffer(const VulkanBuffer&) = delete;
    VulkanBuffer& operator=(const VulkanBuffer&) = delete;
    VulkanBuffer(VulkanBuffer&& other) noexcept;
    VulkanBuffer& operator=(VulkanBuffer&& other) noexcept;

    bool create(const VulkanDeviceView& device, VkDeviceSize size,
                VkBufferUsageFlags usage, std::string& error);
    bool write(VkDeviceSize offset, std::span<const std::byte> data,
               std::string& error);
    bool read(VkDeviceSize offset, std::span<std::byte> data,
              std::string& error);
    bool flush(VkDeviceSize offset, VkDeviceSize size, std::string& error);
    bool invalidate(VkDeviceSize offset, VkDeviceSize size, std::string& error);

    VkBuffer handle() const noexcept { return buffer_; }
    VkDeviceSize size() const noexcept { return size_; }
    VkMemoryPropertyFlags memory_properties() const noexcept {
        return memory_properties_;
    }

private:
    void reset() noexcept;
    bool sync_range(VkDeviceSize offset, VkDeviceSize size, bool flush,
                    std::string& error);

    VkDevice device_{VK_NULL_HANDLE};
    VkBuffer buffer_{VK_NULL_HANDLE};
    VkDeviceMemory memory_{VK_NULL_HANDLE};
    VkDeviceSize size_{};
    VkDeviceSize allocation_size_{};
    VkDeviceSize atom_size_{1};
    VkMemoryPropertyFlags memory_properties_{};
    std::byte* mapped_{};
};

}  // namespace xenos_vk
