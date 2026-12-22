#include "xenos_vk/vulkan_buffer.h"

#include <algorithm>
#include <limits>
#include <utility>

namespace xenos_vk {
namespace {

uint32_t choose_memory_type(const VulkanDeviceView& device, uint32_t type_bits,
                            VkMemoryPropertyFlags required,
                            VkMemoryPropertyFlags preferred) {
    uint32_t fallback = UINT32_MAX;
    for (uint32_t i = 0; i < device.memory.memoryTypeCount; ++i) {
        if (!(type_bits & (uint32_t{1} << i))) continue;
        const auto flags = device.memory.memoryTypes[i].propertyFlags;
        if ((flags & required) != required) continue;
        if ((flags & preferred) == preferred) return i;
        if (fallback == UINT32_MAX) fallback = i;
    }
    return fallback;
}

}  // namespace

VulkanBuffer::~VulkanBuffer() { reset(); }

VulkanBuffer::VulkanBuffer(VulkanBuffer&& other) noexcept
    : device_(std::exchange(other.device_, VK_NULL_HANDLE)),
      buffer_(std::exchange(other.buffer_, VK_NULL_HANDLE)),
      memory_(std::exchange(other.memory_, VK_NULL_HANDLE)),
      size_(std::exchange(other.size_, 0)),
      allocation_size_(std::exchange(other.allocation_size_, 0)),
      atom_size_(std::exchange(other.atom_size_, 1)),
      memory_properties_(std::exchange(other.memory_properties_, 0)),
      mapped_(std::exchange(other.mapped_, nullptr)) {}

VulkanBuffer& VulkanBuffer::operator=(VulkanBuffer&& other) noexcept {
    if (this == &other) return *this;
    reset();
    device_ = std::exchange(other.device_, VK_NULL_HANDLE);
    buffer_ = std::exchange(other.buffer_, VK_NULL_HANDLE);
    memory_ = std::exchange(other.memory_, VK_NULL_HANDLE);
    size_ = std::exchange(other.size_, 0);
    allocation_size_ = std::exchange(other.allocation_size_, 0);
    atom_size_ = std::exchange(other.atom_size_, 1);
    memory_properties_ = std::exchange(other.memory_properties_, 0);
    mapped_ = std::exchange(other.mapped_, nullptr);
    return *this;
}

void VulkanBuffer::reset() noexcept {
    if (mapped_ && memory_ && device_) vkUnmapMemory(device_, memory_);
    if (buffer_ && device_) vkDestroyBuffer(device_, buffer_, nullptr);
    if (memory_ && device_) vkFreeMemory(device_, memory_, nullptr);
    device_ = VK_NULL_HANDLE;
    buffer_ = VK_NULL_HANDLE;
    memory_ = VK_NULL_HANDLE;
    size_ = 0;
    allocation_size_ = 0;
    atom_size_ = 1;
    memory_properties_ = 0;
    mapped_ = nullptr;
}

bool VulkanBuffer::create(const VulkanDeviceView& device, VkDeviceSize size,
                          VkBufferUsageFlags usage, std::string& error) {
    if (!device.device || !device.physical || !size || !usage) {
        error = "valid Vulkan device, nonzero buffer size, and usage are required";
        return false;
    }
    reset();
    device_ = device.device;
    VkBufferCreateInfo buffer_info{};
    buffer_info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    buffer_info.size = size;
    buffer_info.usage = usage;
    buffer_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    VkResult result = vkCreateBuffer(device.device, &buffer_info, nullptr, &buffer_);
    if (result != VK_SUCCESS) {
        error = "vkCreateBuffer failed: " + std::to_string(result);
        reset();
        return false;
    }

    VkMemoryRequirements requirements{};
    vkGetBufferMemoryRequirements(device.device, buffer_, &requirements);
    constexpr VkMemoryPropertyFlags required = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
    constexpr VkMemoryPropertyFlags preferred = VK_MEMORY_PROPERTY_HOST_COHERENT_BIT |
                                                 VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
    const uint32_t memory_type = choose_memory_type(
        device, requirements.memoryTypeBits, required, preferred);
    if (memory_type == UINT32_MAX) {
        error = "no host-visible Vulkan memory type for this buffer";
        reset();
        return false;
    }
    memory_properties_ = device.memory.memoryTypes[memory_type].propertyFlags;
    allocation_size_ = requirements.size;
    VkMemoryAllocateInfo allocation_info{};
    allocation_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocation_info.allocationSize = allocation_size_;
    allocation_info.memoryTypeIndex = memory_type;
    result = vkAllocateMemory(device.device, &allocation_info, nullptr, &memory_);
    if (result != VK_SUCCESS) {
        error = "vkAllocateMemory for buffer failed: " + std::to_string(result);
        reset();
        return false;
    }
    result = vkBindBufferMemory(device.device, buffer_, memory_, 0);
    if (result != VK_SUCCESS) {
        error = "vkBindBufferMemory failed: " + std::to_string(result);
        reset();
        return false;
    }
    void* mapped = nullptr;
    result = vkMapMemory(device.device, memory_, 0, allocation_size_, 0, &mapped);
    if (result != VK_SUCCESS) {
        error = "vkMapMemory for buffer failed: " + std::to_string(result);
        reset();
        return false;
    }
    device_ = device.device;
    size_ = size;
    atom_size_ = std::max<VkDeviceSize>(1, device.properties.limits.nonCoherentAtomSize);
    mapped_ = static_cast<std::byte*>(mapped);
    return true;
}

bool VulkanBuffer::sync_range(VkDeviceSize offset, VkDeviceSize size,
                              bool do_flush, std::string& error) {
    if (!device_ || !memory_ || !mapped_ || offset > size_ ||
        size > size_ - offset) {
        error = "buffer synchronization range is invalid";
        return false;
    }
    if (!size || (memory_properties_ & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
        return true;

    const VkDeviceSize begin = offset - (offset % atom_size_);
    const VkDeviceSize requested_end = offset + size;
    VkDeviceSize end = requested_end;
    const VkDeviceSize remainder = requested_end % atom_size_;
    if (remainder) {
        const VkDeviceSize padding = atom_size_ - remainder;
        end = padding > allocation_size_ - requested_end
            ? allocation_size_ : requested_end + padding;
    }
    VkMappedMemoryRange range{};
    range.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
    range.memory = memory_;
    range.offset = begin;
    range.size = end == allocation_size_ ? VK_WHOLE_SIZE : end - begin;
    const VkResult result = do_flush
        ? vkFlushMappedMemoryRanges(device_, 1, &range)
        : vkInvalidateMappedMemoryRanges(device_, 1, &range);
    if (result != VK_SUCCESS) {
        error = std::string(do_flush ? "vkFlushMappedMemoryRanges" :
                                      "vkInvalidateMappedMemoryRanges") +
                " failed: " + std::to_string(result);
        return false;
    }
    return true;
}

bool VulkanBuffer::flush(VkDeviceSize offset, VkDeviceSize size,
                         std::string& error) {
    return sync_range(offset, size, true, error);
}

bool VulkanBuffer::invalidate(VkDeviceSize offset, VkDeviceSize size,
                              std::string& error) {
    return sync_range(offset, size, false, error);
}

bool VulkanBuffer::write(VkDeviceSize offset, std::span<const std::byte> data,
                         std::string& error) {
    if (!mapped_ || offset > size_ || data.size() > size_ - offset) {
        error = "buffer write range is invalid";
        return false;
    }
    std::copy(data.begin(), data.end(), mapped_ + offset);
    return flush(offset, data.size(), error);
}

bool VulkanBuffer::read(VkDeviceSize offset, std::span<std::byte> data,
                        std::string& error) {
    if (!mapped_ || offset > size_ || data.size() > size_ - offset) {
        error = "buffer read range is invalid";
        return false;
    }
    if (!invalidate(offset, data.size(), error)) return false;
    std::copy_n(mapped_ + offset, data.size(), data.begin());
    return true;
}

}  // namespace xenos_vk
