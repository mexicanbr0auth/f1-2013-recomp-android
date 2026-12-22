// vk_fixture — HONEST offline Vulkan render fixture (NOT an F1 frame).
// Renders one RGB-interpolated triangle from a vertex buffer + SPIR-V
// (GLSL in shaders/, compiled by glslangValidator --target-env vulkan1.1,
// validated by spirv-val) into a 256x256 RGBA8 offscreen image on the host
// Vulkan device (lavapipe in this VM), copies pixels back, checks
// color/position, writes PPM + raw RGBA and prints SHA-256 (via caller).
// Purpose: validate the host chain Vulkan 1.1 -> pipeline -> draw -> image
// -> readback that the future Xenos draw path will plug into. It validates
// nothing about Xenos state, shaders, textures or EDRAM.
//
// Usage: vk_fixture <triangle.vert.spv> <triangle.frag.spv> <out.ppm> <out.rgba>
//        vk_fixture --probe   (list devices only)

#include <vulkan/vulkan.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

namespace {
constexpr uint32_t kW = 256, kH = 256;
int g_fail = 0;
void check(bool ok, const std::string& what) {
    std::printf("%s %s\n", ok ? "PASS" : "FAIL", what.c_str());
    if (!ok) ++g_fail;
}
[[noreturn]] void die(const char* what, VkResult r) {
    std::fprintf(stderr, "FATAL %s VkResult=%d\n", what, static_cast<int>(r));
    std::exit(2);
}
void vk(VkResult r, const char* what) {
    if (r != VK_SUCCESS) die(what, r);
}
std::vector<char> read_file(const char* path) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in) { std::fprintf(stderr, "FATAL cannot open %s\n", path); std::exit(2); }
    std::vector<char> data(static_cast<size_t>(in.tellg()));
    in.seekg(0);
    in.read(data.data(), static_cast<std::streamsize>(data.size()));
    return data;
}
uint32_t find_mem(VkPhysicalDevice phys, uint32_t type_bits,
                  VkMemoryPropertyFlags want) {
    VkPhysicalDeviceMemoryProperties mp{};
    vkGetPhysicalDeviceMemoryProperties(phys, &mp);
    for (uint32_t i = 0; i < mp.memoryTypeCount; ++i)
        if ((type_bits & (1u << i)) &&
            (mp.memoryTypes[i].propertyFlags & want) == want)
            return i;
    std::fprintf(stderr, "FATAL no memory type\n");
    std::exit(2);
}
struct Vertex { float x, y, r, g, b; };
}  // namespace

int main(int argc, char** argv) {
    const bool probe = argc >= 2 && std::strcmp(argv[1], "--probe") == 0;
    if (!probe && argc < 5) {
        std::fprintf(stderr, "usage: vk_fixture <vert.spv> <frag.spv> "
                             "<out.ppm> <out.rgba> | --probe\n");
        return 2;
    }
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
    app.pApplicationName = "f1-validation-fixture";
    app.apiVersion = VK_API_VERSION_1_1;  // same ceiling as Mali-G57 target
    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    ici.pApplicationInfo = &app;
    VkInstance inst = VK_NULL_HANDLE;
    vk(vkCreateInstance(&ici, nullptr, &inst), "vkCreateInstance");

    uint32_t ndev = 0;
    vk(vkEnumeratePhysicalDevices(inst, &ndev, nullptr), "enumerate");
    std::vector<VkPhysicalDevice> devs(ndev);
    vk(vkEnumeratePhysicalDevices(inst, &ndev, devs.data()), "enumerate2");
    std::printf("physical devices: %u\n", ndev);
    VkPhysicalDevice phys = VK_NULL_HANDLE;
    uint32_t qfam = UINT32_MAX;
    for (VkPhysicalDevice d : devs) {
        VkPhysicalDeviceProperties p{};
        vkGetPhysicalDeviceProperties(d, &p);
        std::printf("  device: %s type=%d api=%u.%u.%u driver=0x%x\n",
                    p.deviceName, static_cast<int>(p.deviceType),
                    VK_VERSION_MAJOR(p.apiVersion),
                    VK_VERSION_MINOR(p.apiVersion),
                    VK_VERSION_PATCH(p.apiVersion), p.driverVersion);
        uint32_t nq = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(d, &nq, nullptr);
        std::vector<VkQueueFamilyProperties> q(nq);
        vkGetPhysicalDeviceQueueFamilyProperties(d, &nq, q.data());
        for (uint32_t i = 0; i < nq && phys == VK_NULL_HANDLE; ++i)
            if (q[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
                phys = d;
                qfam = i;
            }
    }
    check(phys != VK_NULL_HANDLE, "device com fila grafica encontrada");
    if (probe || g_fail) return g_fail ? 1 : 0;

    const float prio = 1.0f;
    VkDeviceQueueCreateInfo qci{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
    qci.queueFamilyIndex = qfam;
    qci.queueCount = 1;
    qci.pQueuePriorities = &prio;
    VkDeviceCreateInfo dci{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    dci.queueCreateInfoCount = 1;
    dci.pQueueCreateInfos = &qci;
    VkDevice dev = VK_NULL_HANDLE;
    vk(vkCreateDevice(phys, &dci, nullptr, &dev), "vkCreateDevice");
    VkQueue queue = VK_NULL_HANDLE;
    vkGetDeviceQueue(dev, qfam, 0, &queue);

    // Offscreen color image.
    VkImageCreateInfo img{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    img.imageType = VK_IMAGE_TYPE_2D;
    img.format = VK_FORMAT_R8G8B8A8_UNORM;
    img.extent = {kW, kH, 1};
    img.mipLevels = 1;
    img.arrayLayers = 1;
    img.samples = VK_SAMPLE_COUNT_1_BIT;
    img.tiling = VK_IMAGE_TILING_OPTIMAL;
    img.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    img.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkImage image = VK_NULL_HANDLE;
    vk(vkCreateImage(dev, &img, nullptr, &image), "vkCreateImage");
    VkMemoryRequirements mr{};
    vkGetImageMemoryRequirements(dev, image, &mr);
    VkMemoryAllocateInfo mai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    mai.allocationSize = mr.size;
    mai.memoryTypeIndex =
        find_mem(phys, mr.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    VkDeviceMemory img_mem = VK_NULL_HANDLE;
    vk(vkAllocateMemory(dev, &mai, nullptr, &img_mem), "alloc image");
    vk(vkBindImageMemory(dev, image, img_mem, 0), "bind image");
    VkImageViewCreateInfo iv{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    iv.image = image;
    iv.viewType = VK_IMAGE_VIEW_TYPE_2D;
    iv.format = img.format;
    iv.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    VkImageView view = VK_NULL_HANDLE;
    vk(vkCreateImageView(dev, &iv, nullptr, &view), "vkCreateImageView");

    // Host-visible vertex + readback buffers.
    auto make_buffer = [&](VkDeviceSize size, VkBufferUsageFlags usage,
                           VkBuffer& buf, VkDeviceMemory& mem) {
        VkBufferCreateInfo bci{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
        bci.size = size;
        bci.usage = usage;
        vk(vkCreateBuffer(dev, &bci, nullptr, &buf), "vkCreateBuffer");
        VkMemoryRequirements bmr{};
        vkGetBufferMemoryRequirements(dev, buf, &bmr);
        VkMemoryAllocateInfo bmai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        bmai.allocationSize = bmr.size;
        bmai.memoryTypeIndex = find_mem(
            phys, bmr.memoryTypeBits,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        vk(vkAllocateMemory(dev, &bmai, nullptr, &mem), "alloc buffer");
        vk(vkBindBufferMemory(dev, buf, mem, 0), "bind buffer");
    };
    const Vertex verts[3] = {{-0.5f, -0.5f, 1, 0, 0},
                             {0.5f, -0.5f, 0, 1, 0},
                             {0.0f, 0.5f, 0, 0, 1}};
    VkBuffer vbuf = VK_NULL_HANDLE, rbuf = VK_NULL_HANDLE;
    VkDeviceMemory vmem = VK_NULL_HANDLE, rmem = VK_NULL_HANDLE;
    make_buffer(sizeof verts, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, vbuf, vmem);
    make_buffer(kW * kH * 4, VK_BUFFER_USAGE_TRANSFER_DST_BIT, rbuf, rmem);
    void* mapped = nullptr;
    vk(vkMapMemory(dev, vmem, 0, sizeof verts, 0, &mapped), "map vbuf");
    std::memcpy(mapped, verts, sizeof verts);
    vkUnmapMemory(dev, vmem);

    // Shader modules from SPIR-V files.
    auto make_module = [&](const char* path) {
        const std::vector<char> code = read_file(path);
        VkShaderModuleCreateInfo sm{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
        sm.codeSize = code.size();
        sm.pCode = reinterpret_cast<const uint32_t*>(code.data());
        VkShaderModule mod = VK_NULL_HANDLE;
        vk(vkCreateShaderModule(dev, &sm, nullptr, &mod), "shader module");
        std::printf("shader %s: %zu bytes SPIR-V\n", path, code.size());
        return mod;
    };
    VkShaderModule vs = make_module(argv[1]);
    VkShaderModule fs = make_module(argv[2]);

    VkAttachmentDescription att{};
    att.format = img.format;
    att.samples = VK_SAMPLE_COUNT_1_BIT;
    att.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    att.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    att.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    att.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    att.finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    VkAttachmentReference ref{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    VkSubpassDescription sub{};
    sub.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    sub.colorAttachmentCount = 1;
    sub.pColorAttachments = &ref;
    VkRenderPassCreateInfo rp{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
    rp.attachmentCount = 1;
    rp.pAttachments = &att;
    rp.subpassCount = 1;
    rp.pSubpasses = &sub;
    VkRenderPass pass = VK_NULL_HANDLE;
    vk(vkCreateRenderPass(dev, &rp, nullptr, &pass), "renderpass");
    VkFramebufferCreateInfo fb{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
    fb.renderPass = pass;
    fb.attachmentCount = 1;
    fb.pAttachments = &view;
    fb.width = kW;
    fb.height = kH;
    fb.layers = 1;
    VkFramebuffer frame = VK_NULL_HANDLE;
    vk(vkCreateFramebuffer(dev, &fb, nullptr, &frame), "framebuffer");

    VkPipelineShaderStageCreateInfo stages[2]{};
    stages[0] = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO};
    stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    stages[0].module = vs;
    stages[0].pName = "main";
    stages[1] = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO};
    stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stages[1].module = fs;
    stages[1].pName = "main";
    VkVertexInputBindingDescription bind{0, sizeof(Vertex),
                                         VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription attrs[2] = {
        {0, 0, VK_FORMAT_R32G32_SFLOAT, 0},
        {1, 0, VK_FORMAT_R32G32B32_SFLOAT, 8}};
    VkPipelineVertexInputStateCreateInfo vin{
        VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    vin.vertexBindingDescriptionCount = 1;
    vin.pVertexBindingDescriptions = &bind;
    vin.vertexAttributeDescriptionCount = 2;
    vin.pVertexAttributeDescriptions = attrs;
    VkPipelineInputAssemblyStateCreateInfo ia{
        VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    VkViewport vp{0, 0, static_cast<float>(kW), static_cast<float>(kH), 0, 1};
    VkRect2D sc{{0, 0}, {kW, kH}};
    VkPipelineViewportStateCreateInfo vps{
        VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    vps.viewportCount = 1;
    vps.pViewports = &vp;
    vps.scissorCount = 1;
    vps.pScissors = &sc;
    VkPipelineRasterizationStateCreateInfo rs{
        VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    rs.polygonMode = VK_POLYGON_MODE_FILL;
    rs.cullMode = VK_CULL_MODE_NONE;
    rs.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rs.lineWidth = 1.0f;
    VkPipelineMultisampleStateCreateInfo ms{
        VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    VkPipelineColorBlendAttachmentState cba{};
    cba.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                         VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    VkPipelineColorBlendStateCreateInfo cb{
        VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    cb.attachmentCount = 1;
    cb.pAttachments = &cba;
    VkPipelineLayoutCreateInfo pl{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    VkPipelineLayout layout = VK_NULL_HANDLE;
    vk(vkCreatePipelineLayout(dev, &pl, nullptr, &layout), "pipeline layout");
    VkGraphicsPipelineCreateInfo gp{
        VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    gp.stageCount = 2;
    gp.pStages = stages;
    gp.pVertexInputState = &vin;
    gp.pInputAssemblyState = &ia;
    gp.pViewportState = &vps;
    gp.pRasterizationState = &rs;
    gp.pMultisampleState = &ms;
    gp.pColorBlendState = &cb;
    gp.layout = layout;
    gp.renderPass = pass;
    VkPipeline pipe = VK_NULL_HANDLE;
    vk(vkCreateGraphicsPipelines(dev, VK_NULL_HANDLE, 1, &gp, nullptr, &pipe),
       "graphics pipeline");

    VkCommandPoolCreateInfo cp{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
    cp.queueFamilyIndex = qfam;
    VkCommandPool pool = VK_NULL_HANDLE;
    vk(vkCreateCommandPool(dev, &cp, nullptr, &pool), "command pool");
    VkCommandBufferAllocateInfo cba2{
        VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
    cba2.commandPool = pool;
    cba2.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    cba2.commandBufferCount = 1;
    VkCommandBuffer cmd = VK_NULL_HANDLE;
    vk(vkAllocateCommandBuffers(dev, &cba2, &cmd), "alloc cmd");
    VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vk(vkBeginCommandBuffer(cmd, &begin), "begin cmd");
    VkClearValue clear{};
    clear.color = {{0.05f, 0.05f, 0.20f, 1.0f}};
    VkRenderPassBeginInfo rpb{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO};
    rpb.renderPass = pass;
    rpb.framebuffer = frame;
    rpb.renderArea = {{0, 0}, {kW, kH}};
    rpb.clearValueCount = 1;
    rpb.pClearValues = &clear;
    vkCmdBeginRenderPass(cmd, &rpb, VK_SUBPASS_CONTENTS_INLINE);
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipe);
    const VkDeviceSize voff = 0;
    vkCmdBindVertexBuffers(cmd, 0, 1, &vbuf, &voff);
    vkCmdDraw(cmd, 3, 1, 0, 0);
    vkCmdEndRenderPass(cmd);
    VkBufferImageCopy copy{};
    copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    copy.imageExtent = {kW, kH, 1};
    vkCmdCopyImageToBuffer(cmd, image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           rbuf, 1, &copy);
    vk(vkEndCommandBuffer(cmd), "end cmd");
    VkSubmitInfo submit{VK_STRUCTURE_TYPE_SUBMIT_INFO};
    submit.commandBufferCount = 1;
    submit.pCommandBuffers = &cmd;
    VkFenceCreateInfo fci{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    VkFence fence = VK_NULL_HANDLE;
    vk(vkCreateFence(dev, &fci, nullptr, &fence), "fence");
    vk(vkQueueSubmit(queue, 1, &submit, fence), "submit");
    vk(vkWaitForFences(dev, 1, &fence, VK_TRUE, 10'000'000'000ull), "wait");

    vk(vkMapMemory(dev, rmem, 0, kW * kH * 4, 0, &mapped), "map readback");
    std::vector<uint8_t> px(static_cast<size_t>(kW) * kH * 4);
    std::memcpy(px.data(), mapped, px.size());
    vkUnmapMemory(dev, rmem);

    auto pixel = [&](uint32_t x, uint32_t y) {
        return &px[(static_cast<size_t>(y) * kW + x) * 4];
    };
    // Clear color (0.05,0.05,0.20) -> approx (13,13,51,255).
    auto is_clear = [&](const uint8_t* p) {
        return std::abs(p[0] - 13) <= 1 && std::abs(p[1] - 13) <= 1 &&
               std::abs(p[2] - 51) <= 1 && p[3] == 255;
    };
    char buf[192];
    const uint8_t* tl = pixel(2, 2);
    std::snprintf(buf, sizeof buf, "canto (2,2) = clear (%u,%u,%u,%u)", tl[0],
                  tl[1], tl[2], tl[3]);
    check(is_clear(tl), buf);
    const uint8_t* br = pixel(kW - 3, kH - 3);
    std::snprintf(buf, sizeof buf, "canto (%u,%u) = clear (%u,%u,%u,%u)",
                  kW - 3, kH - 3, br[0], br[1], br[2], br[3]);
    check(is_clear(br), buf);
    // Vulkan NDC y down in framebuffer: vertex (0,+0.5) blue is lower half,
    // base (-0.5,-0.5)red/(+0.5,-0.5)green is upper half. Center (128,128)
    // is inside, barycentric approx R=G=0.25,B=0.5 -> (64,64,128).
    const uint8_t* c = pixel(128, 128);
    std::snprintf(buf, sizeof buf,
                  "centro (128,128) dentro do triangulo (%u,%u,%u,%u) "
                  "esperado ~(64,64,128,255)",
                  c[0], c[1], c[2], c[3]);
    check(std::abs(c[0] - 64) <= 4 && std::abs(c[1] - 64) <= 4 &&
              std::abs(c[2] - 128) <= 4 && c[3] == 255,
          buf);
    // Near blue apex (128, 128+0.45*128=186): blue dominant.
    const uint8_t* apex = pixel(128, 186);
    std::snprintf(buf, sizeof buf, "perto do vertice azul (128,186) = "
                                   "(%u,%u,%u,%u), B dominante",
                  apex[0], apex[1], apex[2], apex[3]);
    check(apex[2] > 200 && apex[2] > apex[0] + 100, buf);
    // Near red vertex: NDC (-0.5,-0.5) -> px (64,64); (80,80) is inside,
    // red dominant. Near green vertex NDC (0.5,-0.5) -> px (192,64).
    const uint8_t* red = pixel(80, 80);
    std::snprintf(buf, sizeof buf, "perto do vertice vermelho (80,80) = "
                                   "(%u,%u,%u,%u), R dominante",
                  red[0], red[1], red[2], red[3]);
    check(red[0] > 150 && red[0] > red[1] + 80, buf);
    const uint8_t* green = pixel(180, 70);
    std::snprintf(buf, sizeof buf, "perto do vertice verde (180,70) = "
                                   "(%u,%u,%u,%u), G dominante",
                  green[0], green[1], green[2], green[3]);
    check(green[1] > 150 && green[1] > green[0] + 80, buf);
    size_t non_clear = 0;
    for (size_t i = 0; i < px.size(); i += 4)
        if (!is_clear(&px[i])) ++non_clear;
    // Triangle area = 0.5*base(128px)*height(128px) = 8192 px approx.
    std::snprintf(buf, sizeof buf,
                  "pixels nao-clear = %zu (esperado ~8192, faixa 7000..9500)",
                  non_clear);
    check(non_clear > 7000 && non_clear < 9500, buf);

    std::ofstream ppm(argv[3], std::ios::binary);
    ppm << "P6\n" << kW << " " << kH << "\n255\n";
    for (size_t i = 0; i < px.size(); i += 4) ppm.write(
        reinterpret_cast<const char*>(&px[i]), 3);
    std::ofstream raw(argv[4], std::ios::binary);
    raw.write(reinterpret_cast<const char*>(px.data()),
              static_cast<std::streamsize>(px.size()));
    std::printf("wrote %s (PPM) e %s (RGBA cru %zu bytes)\n", argv[3], argv[4],
                px.size());
    std::printf("%s (%d falhas) [fixture sintetico, NAO e frame do F1]\n",
                g_fail ? "FIXTURE FAIL" : "FIXTURE PASS", g_fail);
    return g_fail ? 1 : 0;
}
