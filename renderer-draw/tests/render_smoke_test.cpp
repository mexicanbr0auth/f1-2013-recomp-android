// Smoke de render offline (lavapipe ou qualquer device Vulkan 1.1):
// fixture PM4 -> PreparedDraw -> record_draw em host RT 64x64 -> readback.
// Sem device: sai com código 77 (skip), não finge PASS.
#include <cstdio>
#include <cstring>
#include <string>
#include <tuple>
#include <vector>

#include "fixture_common.h"
#include "xenos_draw/vulkan_backend.h"

using namespace xenos_draw;

int main() {
  PreparedDraw draw;
  std::string error;
  if (!fixture::build_prepared_draw(draw, error)) {
    std::fprintf(stderr, "fixture: %s\n", error.c_str());
    return 1;
  }
  VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
  app.apiVersion = VK_API_VERSION_1_1;
  VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
  ici.pApplicationInfo = &app;
  VkInstance instance;
  if (vkCreateInstance(&ici, nullptr, &instance) != VK_SUCCESS) {
    std::printf("SKIP sem instance Vulkan\n");
    return 77;
  }
  uint32_t count = 0;
  vkEnumeratePhysicalDevices(instance, &count, nullptr);
  if (!count) {
    std::printf("SKIP sem device Vulkan\n");
    return 77;
  }
  std::vector<VkPhysicalDevice> devices(count);
  vkEnumeratePhysicalDevices(instance, &count, devices.data());
  VkPhysicalDevice physical = devices[0];
  VkPhysicalDeviceProperties props;
  vkGetPhysicalDeviceProperties(physical, &props);
  std::printf("device: %s api %u.%u\n", props.deviceName,
              VK_API_VERSION_MAJOR(props.apiVersion),
              VK_API_VERSION_MINOR(props.apiVersion));
  uint32_t qcount = 0;
  vkGetPhysicalDeviceQueueFamilyProperties(physical, &qcount, nullptr);
  std::vector<VkQueueFamilyProperties> qprops(qcount);
  vkGetPhysicalDeviceQueueFamilyProperties(physical, &qcount, qprops.data());
  uint32_t qfamily = UINT32_MAX;
  for (uint32_t i = 0; i < qcount; ++i)
    if (qprops[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) qfamily = i;
  if (qfamily == UINT32_MAX) return 77;
  float prio = 1.0f;
  VkDeviceQueueCreateInfo qci{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
  qci.queueFamilyIndex = qfamily;
  qci.queueCount = 1;
  qci.pQueuePriorities = &prio;
  VkDeviceCreateInfo dci{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
  dci.queueCreateInfoCount = 1;
  dci.pQueueCreateInfos = &qci;
  VkDevice device;
  if (vkCreateDevice(physical, &dci, nullptr, &device) != VK_SUCCESS) return 77;
  VkQueue queue;
  vkGetDeviceQueue(device, qfamily, 0, &queue);

  VulkanDrawRenderer renderer;
  if (!renderer.attach(physical, device, error)) {
    std::fprintf(stderr, "attach: %s\n", error.c_str());
    return 1;
  }
  HostRenderTarget rt;
  if (!renderer.create_host_rt(64, 64, VK_FORMAT_R8G8B8A8_UNORM,
                               VK_FORMAT_D24_UNORM_S8_UINT, rt, error)) {
    std::fprintf(stderr, "host_rt: %s\n", error.c_str());
    return 1;
  }
  VkCommandPoolCreateInfo pool_info{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
  pool_info.queueFamilyIndex = qfamily;
  VkCommandPool pool;
  vkCreateCommandPool(device, &pool_info, nullptr, &pool);
  VkCommandBufferAllocateInfo alloc{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
  alloc.commandPool = pool;
  alloc.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
  alloc.commandBufferCount = 1;
  VkCommandBuffer cmd;
  vkAllocateCommandBuffers(device, &alloc, &cmd);
  VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
  vkBeginCommandBuffer(cmd, &begin);
  // Host RT declara initialLayout TRANSFER_SRC/DEPTH_ATTACHMENT p/ acumular
  // draws; primeira utilização transiciona de UNDEFINED.
  for (auto [image, layout, aspect] :
       {std::tuple{rt.color_image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                   VkImageAspectFlags(VK_IMAGE_ASPECT_COLOR_BIT)},
        std::tuple{rt.depth_image,
                   VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
                   VkImageAspectFlags(VK_IMAGE_ASPECT_DEPTH_BIT |
                                      VK_IMAGE_ASPECT_STENCIL_BIT)}}) {
    VkImageMemoryBarrier barrier{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
    barrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    barrier.newLayout = layout;
    barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.image = image;
    barrier.subresourceRange = {aspect, 0, 1, 0, 1};
    barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT |
                            VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                         VK_PIPELINE_STAGE_TRANSFER_BIT |
                             VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
                         0, 0, nullptr, 0, nullptr, 1, &barrier);
  }
  DrawResources resources;
  if (!renderer.record_draw(cmd, rt.render_pass, rt.framebuffer, rt.extent,
                            rt.color_format, rt.depth_format, draw,
                            true, {0, 0, 0, 1}, 1.0f, resources, error)) {
    std::fprintf(stderr, "record_draw: %s\n", error.c_str());
    return 1;
  }
  // readback: RT finalLayout = TRANSFER_SRC; copia p/ buffer host
  VkBufferCreateInfo bci{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
  bci.size = 64 * 64 * 4;
  bci.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
  VkBuffer readback;
  vkCreateBuffer(device, &bci, nullptr, &readback);
  VkMemoryRequirements req;
  vkGetBufferMemoryRequirements(device, readback, &req);
  VkPhysicalDeviceMemoryProperties mem_props;
  vkGetPhysicalDeviceMemoryProperties(physical, &mem_props);
  uint32_t mem_type = UINT32_MAX;
  for (uint32_t i = 0; i < mem_props.memoryTypeCount; ++i)
    if ((req.memoryTypeBits & (1u << i)) &&
        (mem_props.memoryTypes[i].propertyFlags &
         (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
          VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) ==
            (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
             VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
      mem_type = i;
  VkMemoryAllocateInfo mai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
  mai.allocationSize = req.size;
  mai.memoryTypeIndex = mem_type;
  VkDeviceMemory readback_mem;
  vkAllocateMemory(device, &mai, nullptr, &readback_mem);
  vkBindBufferMemory(device, readback, readback_mem, 0);
  VkBufferImageCopy copy{};
  copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
  copy.imageExtent = {64, 64, 1};
  vkCmdCopyImageToBuffer(cmd, rt.color_image,
                         VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, readback, 1,
                         &copy);
  vkEndCommandBuffer(cmd);
  VkSubmitInfo submit{VK_STRUCTURE_TYPE_SUBMIT_INFO};
  submit.commandBufferCount = 1;
  submit.pCommandBuffers = &cmd;
  VkFenceCreateInfo fence_info{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
  VkFence fence;
  vkCreateFence(device, &fence_info, nullptr, &fence);
  vkQueueSubmit(queue, 1, &submit, fence);
  const VkResult wait = vkWaitForFences(device, 1, &fence, VK_TRUE, 10'000'000'000ull);
  if (wait != VK_SUCCESS) {
    std::fprintf(stderr, "fence timeout/erro %d\n", int(wait));
    return 1;
  }
  uint8_t* pixels;
  vkMapMemory(device, readback_mem, 0, 64 * 64 * 4, 0,
              reinterpret_cast<void**>(&pixels));
  auto px = [&](uint32_t x, uint32_t y) { return pixels + (y * 64 + x) * 4; };
  const uint8_t* center = px(32, 32);
  const uint8_t* corner = px(2, 2);
  std::printf("center RGBA=%u,%u,%u,%u corner=%u,%u,%u,%u\n", center[0],
              center[1], center[2], center[3], corner[0], corner[1],
              corner[2], corner[3]);
  // Triângulo cobre o centro; cor = interpolador * textura vermelha =>
  // R dominante, G/B baixos. Canto = clear preto.
  const bool ok = center[0] > 40 && center[0] > center[1] &&
                  center[0] > center[2] && corner[0] < 10 && corner[1] < 10;
  vkUnmapMemory(device, readback_mem);
  resources.destroy(device);
  renderer.destroy_host_rt(rt);
  renderer.shutdown();
  vkDestroyBuffer(device, readback, nullptr);
  vkFreeMemory(device, readback_mem, nullptr);
  vkDestroyFence(device, fence, nullptr);
  vkDestroyCommandPool(device, pool, nullptr);
  vkDestroyDevice(device, nullptr);
  vkDestroyInstance(instance, nullptr);
  if (!ok) {
    std::fprintf(stderr, "FAIL pixel inesperado\n");
    return 1;
  }
  std::printf("render_smoke_test PASS\n");
  return 0;
}
