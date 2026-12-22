#include <vulkan/vulkan.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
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
    app.pApplicationName = "Xenos Vulkan capability audit";
    app.applicationVersion = 1;
    app.apiVersion = VK_API_VERSION_1_0;
    VkInstanceCreateInfo create{};
    create.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    create.pApplicationInfo = &app;
    VkInstance instance = VK_NULL_HANDLE;
    check(vkCreateInstance(&create, nullptr, &instance), "vkCreateInstance");

    uint32_t count = 0;
    check(vkEnumeratePhysicalDevices(instance, &count, nullptr),
          "vkEnumeratePhysicalDevices(count)");
    std::vector<VkPhysicalDevice> devices(count);
    check(vkEnumeratePhysicalDevices(instance, &count, devices.data()),
          "vkEnumeratePhysicalDevices(list)");
    if (devices.empty()) {
        std::puts("No Vulkan physical devices");
        vkDestroyInstance(instance, nullptr);
        return 2;
    }

    for (VkPhysicalDevice device : devices) {
        VkPhysicalDeviceProperties properties{};
        VkPhysicalDeviceFeatures features{};
        VkPhysicalDeviceMemoryProperties memory{};
        vkGetPhysicalDeviceProperties(device, &properties);
        vkGetPhysicalDeviceFeatures(device, &features);
        vkGetPhysicalDeviceMemoryProperties(device, &memory);
        std::printf("Device: %s\n", properties.deviceName);
        std::printf("API: %u.%u.%u vendor=0x%04x device=0x%04x type=%u\n",
            VK_VERSION_MAJOR(properties.apiVersion), VK_VERSION_MINOR(properties.apiVersion),
            VK_VERSION_PATCH(properties.apiVersion), properties.vendorID,
            properties.deviceID, unsigned(properties.deviceType));
        std::printf("limits: maxImage2D=%u maxStorageBufferRange=%u maxPushConstants=%u "
                    "colorSamples=0x%x depthSamples=0x%x\n",
            properties.limits.maxImageDimension2D,
            properties.limits.maxStorageBufferRange,
            properties.limits.maxPushConstantsSize,
            properties.limits.framebufferColorSampleCounts,
            properties.limits.framebufferDepthSampleCounts);
        std::printf("memory: heaps=%u types=%u\n", memory.memoryHeapCount,
                    memory.memoryTypeCount);
        for (uint32_t i = 0; i < memory.memoryHeapCount; ++i)
            std::printf("  heap[%u]=%llu MiB flags=0x%x\n", i,
                static_cast<unsigned long long>(memory.memoryHeaps[i].size / (1024 * 1024)),
                memory.memoryHeaps[i].flags);
        std::printf("core features: geometryShader=%u tessellationShader=%u "
                    "independentBlend=%u sampleRateShading=%u storageImageReadWithoutFormat=%u\n",
            features.geometryShader, features.tessellationShader,
            features.independentBlend, features.sampleRateShading,
            features.shaderStorageImageReadWithoutFormat);

        uint32_t family_count = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(device, &family_count, nullptr);
        std::vector<VkQueueFamilyProperties> families(family_count);
        vkGetPhysicalDeviceQueueFamilyProperties(device, &family_count, families.data());
        for (uint32_t i = 0; i < family_count; ++i)
            std::printf("queue[%u]: count=%u flags=0x%x\n", i,
                families[i].queueCount, families[i].queueFlags);

        uint32_t ext_count = 0;
        check(vkEnumerateDeviceExtensionProperties(device, nullptr, &ext_count, nullptr),
              "vkEnumerateDeviceExtensionProperties(count)");
        std::vector<VkExtensionProperties> extensions(ext_count);
        check(vkEnumerateDeviceExtensionProperties(device, nullptr, &ext_count,
              extensions.data()), "vkEnumerateDeviceExtensionProperties(list)");
        for (const char* queried : {VK_KHR_SWAPCHAIN_EXTENSION_NAME,
                                    VK_KHR_MAINTENANCE1_EXTENSION_NAME,
                                    VK_KHR_SHADER_FLOAT16_INT8_EXTENSION_NAME}) {
            const bool found = std::any_of(extensions.begin(), extensions.end(),
                [queried](const auto& ext) { return std::strcmp(ext.extensionName, queried) == 0; });
            std::printf("extension %s: %s\n", queried, found ? "yes" : "no");
        }
        const VkFormat formats[] = {VK_FORMAT_R8G8B8A8_UNORM,
                                    VK_FORMAT_B8G8R8A8_UNORM,
                                    VK_FORMAT_D32_SFLOAT,
                                    VK_FORMAT_D24_UNORM_S8_UINT};
        for (VkFormat format : formats) {
            VkFormatProperties fp{};
            vkGetPhysicalDeviceFormatProperties(device, format, &fp);
            std::printf("format %d optimalTiling=0x%x\n", int(format),
                        fp.optimalTilingFeatures);
        }
    }
    vkDestroyInstance(instance, nullptr);
    return 0;
}
