#include <jni.h>
#include <android/native_window_jni.h>
#include <android/log.h>
#include <vulkan/vulkan.h>

#include "xenos_vk/android_surface.h"
#include "xenos_vk/vulkan_device.h"
#include "runner_vulkan_bridge.h"
#include "f1_draw_integration.h"
#include "f1_xexgen.h"

#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <dlfcn.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <unistd.h>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace {

class DiagnosticSurface {
public:
    ~DiagnosticSurface() { stop(); }

    // v198 (rodada 8B): reexecutar sem fechar o app. start/stop são
    // serializados por lifecycle_mutex_ (UI thread no processo principal,
    // worker no :runner, mas surfaceDestroyed/restore podem se cruzar) e
    // todo start começa de teardown completo — nunca reusa instance/
    // device/surface/swapchain da execução anterior. Consome a referência
    // de `window` sempre (inclusive em falha: cleanup libera).
    std::string start(ANativeWindow* window) {
        std::lock_guard lifecycle_lock(lifecycle_mutex_);
        stop_locked();
        if (!window) return set_error("ANativeWindow nula (surface destruída?)");
        window_ = window; // owns the reference returned by ANativeWindow_fromSurface
        const int32_t width = ANativeWindow_getWidth(window_);
        const int32_t height = ANativeWindow_getHeight(window_);
        if (width <= 0 || height <= 0) {
            const std::string result = set_error(
                "ANativeWindow com tamanho inválido " + std::to_string(width) +
                "x" + std::to_string(height) +
                " (surface ainda não pronta ou já destruída)");
            cleanup();
            return result;
        }
        if (!initialize()) {
            const std::string result = status();
            cleanup();
            return result;
        }
        running_.store(true, std::memory_order_release);
        render_thread_ = std::thread([this] { render_loop(); });
        return status();
    }

    void stop() {
        std::lock_guard lifecycle_lock(lifecycle_mutex_);
        stop_locked();
    }

    float fps() const noexcept { return fps_.load(std::memory_order_relaxed); }
    // Rodada19: frames do jogo = sequences latched distintas ja
    // blitadas p/ swapchain (nao refresh da tela nem parse de log:
    // PM4_DRAW_PRESENTED vai p/ logcat e so na 1a vez, HUD lia
    // runner.log e mostrava frames=0/FPS 0 com present funcionando).
    uint64_t game_presented_total() const noexcept {
        return game_presented_total_.load(std::memory_order_relaxed);
    }
    float game_fps() const noexcept {
        return game_fps_.load(std::memory_order_relaxed);
    }

    // Rodada20: present roda no processo :runner, HUD no principal —
    // contador em memoria nunca chegava ao HUD (frames=0 com logo na
    // tela, device v210). Stats vao p/ arquivo ao lado do runner.log,
    // escrito 1x/s pelo render_loop e lido pelo HUD.
    void set_stats_path(std::string path) { stats_path_ = std::move(path); }

    std::string status() const {
        std::lock_guard lock(status_mutex_);
        return status_;
    }

    bool runner_context(F1RunnerVulkanContext& out) {
        std::lock_guard lock(status_mutex_);
        if (!device_ || !physical_ || !queue_ || !device_view_.graphics_queue_mutex)
            return false;
        out.physical_device = physical_;
        out.device = device_;
        out.graphics_queue = queue_;
        out.graphics_queue_family = queue_family_;
        out.graphics_queue_mutex = device_view_.graphics_queue_mutex;
        out.bridge_version = 2;
        out.swapchain_extent = swapchain_.extent();
        out.swapchain_format = swapchain_.format();
        out.shared_frame = &shared_frame_;
        return true;
    }

private:
    static const char* transform_name(VkSurfaceTransformFlagBitsKHR t) {
        switch (t) {
            case VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR: return "IDENTITY";
            case VK_SURFACE_TRANSFORM_ROTATE_90_BIT_KHR: return "ROTATE_90";
            case VK_SURFACE_TRANSFORM_ROTATE_180_BIT_KHR: return "ROTATE_180";
            case VK_SURFACE_TRANSFORM_ROTATE_270_BIT_KHR: return "ROTATE_270";
            case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_BIT_KHR:
                return "H_MIRROR";
            case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_90_BIT_KHR:
                return "H_MIRROR_ROTATE_90";
            case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_180_BIT_KHR:
                return "H_MIRROR_ROTATE_180";
            case VK_SURFACE_TRANSFORM_HORIZONTAL_MIRROR_ROTATE_270_BIT_KHR:
                return "H_MIRROR_ROTATE_270";
            case VK_SURFACE_TRANSFORM_INHERIT_BIT_KHR: return "INHERIT";
            case VK_SURFACE_TRANSFORM_FLAG_BITS_MAX_ENUM_KHR: return "?";
        }
        return "?";
    }

    // Idempotente: stop repetido (surfaceDestroyed + startRunner +
    // onDestroy) é no-op depois do primeiro teardown completo.
    void stop_locked() {
        running_.store(false, std::memory_order_release);
        if (render_thread_.joinable()) render_thread_.join();
        cleanup();
    }

    std::string set_error(std::string message) {
        std::fprintf(stderr, "PRESENT_ERROR %s\n", message.c_str());
        std::lock_guard lock(status_mutex_);
        status_ = "ERROR " + std::move(message);
        return status_;
    }

    bool initialize() {
        const char* instance_extensions[] = {
            VK_KHR_SURFACE_EXTENSION_NAME,
            VK_KHR_ANDROID_SURFACE_EXTENSION_NAME,
        };
        VkApplicationInfo app{};
        app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        app.pApplicationName = "F1-Recomp diagnostic host";
        app.applicationVersion = 1;
        app.pEngineName = "F1-Recomp";
        app.engineVersion = 1;
        app.apiVersion = VK_API_VERSION_1_1;  // v193: SPIR-V 1.3 do draw Xenos
        VkInstanceCreateInfo instance_info{};
        instance_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        instance_info.pApplicationInfo = &app;
        instance_info.enabledExtensionCount = 2;
        instance_info.ppEnabledExtensionNames = instance_extensions;
        VkResult result = vkCreateInstance(&instance_info, nullptr, &instance_);
        if (result != VK_SUCCESS) return fail_vk("vkCreateInstance", result);

        uint32_t physical_count = 0;
        result = vkEnumeratePhysicalDevices(instance_, &physical_count, nullptr);
        if (result != VK_SUCCESS || !physical_count)
            return fail_vk("vkEnumeratePhysicalDevices", result);
        std::vector<VkPhysicalDevice> physical_devices(physical_count);
        result = vkEnumeratePhysicalDevices(instance_, &physical_count, physical_devices.data());
        if (result != VK_SUCCESS) return fail_vk("vkEnumeratePhysicalDevices(list)", result);

        // v198: NÃO engolir o motivo real. Na reexecução o dispositivo
        // existe (rodou 1x); o que falha é criar VkSurfaceKHR/present na
        // mesma ANativeWindow enquanto o produtor anterior (processo
        // :runner morto por _Exit, ou swapchain diagnóstica) ainda não
        // desconectou do BufferQueue. O erro genérico antigo escondia
        // isso e parecia "GPU sem Vulkan". A correção estrutural (rodada
        // 9) é fila nova por transição + morte do :runner aguardada na
        // Activity; aqui só reporta o motivo real.
        bool selected = false;
        bool any_graphics_swapchain = false;
        std::string last_surface_error;
        for (VkPhysicalDevice candidate : physical_devices) {
            if (!has_device_extension(candidate, VK_KHR_SWAPCHAIN_EXTENSION_NAME)) continue;
            uint32_t family_count = 0;
            vkGetPhysicalDeviceQueueFamilyProperties(candidate, &family_count, nullptr);
            std::vector<VkQueueFamilyProperties> families(family_count);
            vkGetPhysicalDeviceQueueFamilyProperties(candidate, &family_count, families.data());
            for (uint32_t family = 0; family < family_count; ++family) {
                if (!(families[family].queueFlags & VK_QUEUE_GRAPHICS_BIT)) continue;
                any_graphics_swapchain = true;
                std::string surface_error;
                if (!surface_.create(instance_, candidate, family, window_, surface_error)) {
                    last_surface_error = surface_error;
                    continue;
                }
                physical_ = candidate;
                queue_family_ = family;
                selected = true;
                break;
            }
            if (selected) break;
        }
        if (!selected) {
            if (!any_graphics_swapchain)
                return fail_text("nenhum dispositivo Vulkan com graphics + VK_KHR_swapchain");
            return fail_text(
                "dispositivo Vulkan existe, mas a surface/present foi recusada nesta "
                "ANativeWindow (" + last_surface_error +
                "); janela provavelmente ainda conectada à execução anterior");
        }

        const float priority = 1.0f;
        VkDeviceQueueCreateInfo queue_info{};
        queue_info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queue_info.queueFamilyIndex = queue_family_;
        queue_info.queueCount = 1;
        queue_info.pQueuePriorities = &priority;
        const char* device_extensions[] = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
        VkDeviceCreateInfo device_info{};
        device_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        device_info.queueCreateInfoCount = 1;
        device_info.pQueueCreateInfos = &queue_info;
        device_info.enabledExtensionCount = 1;
        device_info.ppEnabledExtensionNames = device_extensions;
        result = vkCreateDevice(physical_, &device_info, nullptr, &device_);
        if (result != VK_SUCCESS) return fail_vk("vkCreateDevice", result);
        vkGetDeviceQueue(device_, queue_family_, 0, &queue_);
        std::string attach_error;
        if (!xenos_vk::VulkanDeviceView::attach(physical_, device_, queue_, queue_family_,
                                                device_view_, attach_error, &queue_mutex_))
            return fail_text("VulkanDeviceView::attach: " + attach_error);
        std::string swapchain_error;
        if (!swapchain_.create(physical_, device_, surface_, window_, queue_family_,
                               queue_family_, swapchain_error))
            return fail_text("AndroidSwapchain: " + swapchain_error);
        // Present sem TRANSFER_DST (ou formato divergente): fullscreen
        // triangle amostrando o host RT. Falha aqui não impede o caminho
        // blit; só volta a ser gate se o blit também não servir.
        std::string present_error;
        present_fallback_ready_ =
            present_fallback_.attach(physical_, device_, present_error);
        if (!present_fallback_ready_)
            __android_log_print(ANDROID_LOG_ERROR, "F1Recomp",
                                "PM4_DRAW_PRESENT_FALLBACK_UNAVAILABLE %s",
                                present_error.c_str());
        if (!create_render_targets()) return false;
        if (!create_frame_sync()) return false;
        VkPhysicalDeviceProperties properties{};
        vkGetPhysicalDeviceProperties(physical_, &properties);
        {
            std::lock_guard lock(status_mutex_);
            status_ = "PRESENT Vulkan swapchain ativa em ANativeWindow — " +
                std::string(properties.deviceName) + " window=" +
                std::to_string(ANativeWindow_getWidth(window_)) + "x" +
                std::to_string(ANativeWindow_getHeight(window_)) +
                " swapchain=" +
                std::to_string(swapchain_.extent().width) + "x" +
                std::to_string(swapchain_.extent().height) +
                " currentTransform=" +
                transform_name(swapchain_.current_transform()) +
                " preTransform=" +
                transform_name(swapchain_.pre_transform()) +
                // Rodada54e: prova device do presenter (modo +
                // imagens + present-on-latch).
                " presentMode=" +
                std::to_string(int(swapchain_.present_mode())) +
                " images=" +
                std::to_string(swapchain_.images().size()) +
                " present_on_latch=" +
                std::string(std::getenv("F1_R54E_PRESENT_ON_LATCH") &&
                                    std::strcmp(std::getenv(
                                                    "F1_R54E_PRESENT_ON_LATCH"),
                                                "0") == 0
                                ? "0"
                                : "1") +
                " (draw Xenos via host RT" +
                (swapchain_.transfer_dst_supported()
                     ? "+blit letterbox"
                     : "+shader fullscreen (swapchain sem TRANSFER_DST)") +
                "; clear diagnóstico até o 1º draw)";
        }
        return true;
    }

    bool has_device_extension(VkPhysicalDevice physical, const char* name) {
        uint32_t count = 0;
        if (vkEnumerateDeviceExtensionProperties(physical, nullptr, &count, nullptr) != VK_SUCCESS)
            return false;
        std::vector<VkExtensionProperties> extensions(count);
        if (vkEnumerateDeviceExtensionProperties(physical, nullptr, &count, extensions.data()) != VK_SUCCESS)
            return false;
        for (const auto& extension : extensions)
            if (std::string(extension.extensionName) == name) return true;
        return false;
    }

    bool create_render_targets() {
        const auto& images = swapchain_.images();
        if (images.empty()) return fail_text("swapchain retornou zero imagens");
        image_views_.resize(images.size());
        framebuffers_.resize(images.size());
        image_fences_.assign(images.size(), VK_NULL_HANDLE);
        for (size_t i = 0; i < images.size(); ++i) {
            VkImageViewCreateInfo view{};
            view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            view.image = images[i];
            view.viewType = VK_IMAGE_VIEW_TYPE_2D;
            view.format = swapchain_.format();
            view.components = {VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY,
                               VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY};
            view.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
            VkResult result = vkCreateImageView(device_, &view, nullptr, &image_views_[i]);
            if (result != VK_SUCCESS) return fail_vk("vkCreateImageView", result);
        }
        VkAttachmentDescription attachment{};
        attachment.format = swapchain_.format();
        attachment.samples = VK_SAMPLE_COUNT_1_BIT;
        attachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        attachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        attachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        attachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        attachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        VkAttachmentReference color{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
        VkSubpassDescription subpass{};
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &color;
        VkSubpassDependency dependency{};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        VkRenderPassCreateInfo pass{};
        pass.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        pass.attachmentCount = 1;
        pass.pAttachments = &attachment;
        pass.subpassCount = 1;
        pass.pSubpasses = &subpass;
        pass.dependencyCount = 1;
        pass.pDependencies = &dependency;
        VkResult result = vkCreateRenderPass(device_, &pass, nullptr, &render_pass_);
        if (result != VK_SUCCESS) return fail_vk("vkCreateRenderPass", result);
        for (size_t i = 0; i < image_views_.size(); ++i) {
            VkFramebufferCreateInfo framebuffer{};
            framebuffer.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
            framebuffer.renderPass = render_pass_;
            framebuffer.attachmentCount = 1;
            framebuffer.pAttachments = &image_views_[i];
            framebuffer.width = swapchain_.extent().width;
            framebuffer.height = swapchain_.extent().height;
            framebuffer.layers = 1;
            result = vkCreateFramebuffer(device_, &framebuffer, nullptr, &framebuffers_[i]);
            if (result != VK_SUCCESS) return fail_vk("vkCreateFramebuffer", result);
        }
        VkCommandPoolCreateInfo pool{};
        pool.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        pool.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        pool.queueFamilyIndex = queue_family_;
        result = vkCreateCommandPool(device_, &pool, nullptr, &command_pool_);
        if (result != VK_SUCCESS) return fail_vk("vkCreateCommandPool", result);
        command_buffers_.resize(images.size());
        VkCommandBufferAllocateInfo allocate{};
        allocate.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocate.commandPool = command_pool_;
        allocate.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocate.commandBufferCount = static_cast<uint32_t>(command_buffers_.size());
        result = vkAllocateCommandBuffers(device_, &allocate, command_buffers_.data());
        if (result != VK_SUCCESS) return fail_vk("vkAllocateCommandBuffers", result);
        return true;
    }

    bool create_frame_sync() {
        VkSemaphoreCreateInfo semaphore{};
        semaphore.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        VkFenceCreateInfo fence{};
        fence.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fence.flags = VK_FENCE_CREATE_SIGNALED_BIT;
        for (size_t i = 0; i < kFramesInFlight; ++i) {
            VkResult result = vkCreateSemaphore(device_, &semaphore, nullptr, &image_available_[i]);
            if (result != VK_SUCCESS) return fail_vk("vkCreateSemaphore(acquire)", result);
            result = vkCreateFence(device_, &fence, nullptr, &frame_fences_[i]);
            if (result != VK_SUCCESS) return fail_vk("vkCreateFence", result);
        }
        // A present wait semaphore is reused only after that swapchain image
        // is acquired again. A frame fence alone does not prove presentation
        // has consumed a per-frame render-finished semaphore.
        render_finished_.resize(swapchain_.images().size());
        for (VkSemaphore& semaphore_handle : render_finished_) {
            VkResult result = vkCreateSemaphore(device_, &semaphore, nullptr, &semaphore_handle);
            if (result != VK_SUCCESS) return fail_vk("vkCreateSemaphore(present)", result);
        }
        return true;
    }

    void render_loop() {
        // Rodada54e (flicker/saturacao device v234): present so em
        // latch novo. O legado re-blitava o mesmo latch a 90,8/s
        // (FIFO 90Hz, BLASTBufferQueue max frames 4 saturado
        // ~88/s) sem frame novo do guest — trabalho GPU/compositor
        // puro e fila de present cheia atrasando o latch novo.
        // Agora: sem sequence nova, nao adquire/submete/presenta;
        // a tela segura o ultimo frame. Clear diagnostico (seq=0)
        // apresenta 1x e espera o 1o latch. Rollback
        // F1_R54E_PRESENT_ON_LATCH=0 = legado re-blit continuo.
        static const bool present_on_latch = [] {
            const char* e = std::getenv("F1_R54E_PRESENT_ON_LATCH");
            return !e || std::strcmp(e, "0") != 0;
        }();
        uint64_t last_presented_seq = UINT64_MAX;
        bool clear_presented = false;
        size_t frame = 0;
        uint64_t presented = 0;
        uint64_t presented_total = 0;
        uint64_t blitted_total = 0;
        uint64_t clear_total = 0;
        uint64_t stats_tick = 0;
        uint64_t last_game_sequence = 0;
        uint64_t game_presented_window = 0;
        auto interval_start = std::chrono::steady_clock::now();
        while (running_.load(std::memory_order_acquire)) {
            if (present_on_latch) {
                uint64_t seq = 0;
                {
                    std::lock_guard frame_lock(shared_frame_.mutex);
                    seq = shared_frame_.sequence;
                }
                const bool nothing_new =
                    (seq == 0 && clear_presented) ||
                    (seq != 0 && seq == last_presented_seq);
                if (nothing_new) {
                    std::this_thread::sleep_for(
                        std::chrono::milliseconds(1));
                    continue;
                }
            }
            VkResult result = vkWaitForFences(device_, 1, &frame_fences_[frame], VK_TRUE, UINT64_MAX);
            if (result != VK_SUCCESS) { set_error("vkWaitForFences: " + std::to_string(result)); break; }
            uint32_t image_index = 0;
            result = vkAcquireNextImageKHR(device_, swapchain_.handle(), UINT64_MAX,
                image_available_[frame], VK_NULL_HANDLE, &image_index);
            if (result == VK_ERROR_OUT_OF_DATE_KHR) { set_error("swapchain obsoleta; recriação pendente"); break; }
            if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
                set_error("vkAcquireNextImageKHR: " + std::to_string(result)); break;
            }
            if (image_fences_[image_index] != VK_NULL_HANDLE) {
                result = vkWaitForFences(device_, 1, &image_fences_[image_index], VK_TRUE, UINT64_MAX);
                if (result != VK_SUCCESS) { set_error("wait image fence: " + std::to_string(result)); break; }
            }
            image_fences_[image_index] = frame_fences_[frame];
            VkCommandBuffer command = command_buffers_[image_index];
            result = vkResetCommandBuffer(command, 0);
            if (result != VK_SUCCESS) { set_error("vkResetCommandBuffer: " + std::to_string(result)); break; }
            VkCommandBufferBeginInfo begin{};
            begin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
            begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
            result = vkBeginCommandBuffer(command, &begin);
            if (result != VK_SUCCESS) { set_error("vkBeginCommandBuffer: " + std::to_string(result)); break; }
            // v193: se o runner já publicou draw no host RT, blita p/ a
            // swapchain; senão, clear diagnóstico. Record+submit sob o
            // mutex do frame p/ serializar com o sink do runner (mesma
            // queue ordena o trabalho de GPU depois do submit).
            {
                std::lock_guard frame_lock(shared_frame_.mutex);
                bool blitted = false;
                if (shared_frame_.image && shared_frame_.sequence > 0) {
                    // Escolha automática por capability/formato; os dois
                    // caminhos recortam a região guest e escalam mantendo
                    // aspect (letterbox).
                    const f1_integration::PresentPlan plan =
                        f1_integration::compute_present_plan(
                            shared_frame_, swapchain_.extent(),
                            swapchain_.format(),
                            swapchain_.transfer_dst_supported());
                    if (!plan.use_shader) {
                        f1_integration::record_present_blit(
                            command, shared_frame_, plan,
                            swapchain_.images()[image_index],
                            swapchain_.extent(), true);
                        blitted = true;
                    } else if (present_fallback_ready_) {
                        std::string present_error;
                        blitted = present_fallback_.record(
                            command, render_pass_, framebuffers_[image_index],
                            swapchain_.extent(), shared_frame_, plan,
                            present_error);
                        if (!blitted && !blit_gate_logged_) {
                            blit_gate_logged_ = true;
                            __android_log_print(ANDROID_LOG_ERROR, "F1Recomp",
                                "PM4_DRAW_PRESENT_GATE shader fullscreen falhou: %s",
                                present_error.c_str());
                        }
                    } else if (!blit_gate_logged_) {
                        blit_gate_logged_ = true;
                        __android_log_print(ANDROID_LOG_ERROR, "F1Recomp",
                            "PM4_DRAW_PRESENT_GATE transfer_dst=%d rt_format=%d swapchain_format=%d fallback indisponivel; draw renderizado mas nao apresentado",
                            swapchain_.transfer_dst_supported() ? 1 : 0,
                            static_cast<int>(shared_frame_.format),
                            static_cast<int>(swapchain_.format()));
                    }
                    if (blitted) {
                        if (!present_path_logged_) {
                            present_path_logged_ = true;
                            __android_log_print(ANDROID_LOG_INFO, "F1Recomp",
                                "PM4_DRAW_PRESENTED path=%s sequence=%llu guest=%ux%u@%d,%d -> dst_rect=%ux%u@%d,%d swapchain=%ux%u currentTransform=%s preTransform=%s transfer_dst=%d",
                                plan.use_shader ? "shader-fullscreen" : "blit",
                                static_cast<unsigned long long>(shared_frame_.sequence),
                                plan.src_rect.extent.width, plan.src_rect.extent.height,
                                plan.src_rect.offset.x, plan.src_rect.offset.y,
                                plan.dst_rect.extent.width, plan.dst_rect.extent.height,
                                plan.dst_rect.offset.x, plan.dst_rect.offset.y,
                                swapchain_.extent().width, swapchain_.extent().height,
                                transform_name(swapchain_.current_transform()),
                                transform_name(swapchain_.pre_transform()),
                                swapchain_.transfer_dst_supported() ? 1 : 0);
                        }
                        shared_frame_.presented_sequence = shared_frame_.sequence;
                        if (shared_frame_.sequence != last_game_sequence) {
                            last_game_sequence = shared_frame_.sequence;
                            game_presented_total_.fetch_add(
                                1, std::memory_order_relaxed);
                            ++game_presented_window;
                        }
                    }
                }
                if (blitted) ++blitted_total; else ++clear_total;
                if (!blitted) {
                    VkClearValue clear{};
                    clear.color = {{0.025f, 0.045f, 0.075f, 1.0f}};
                    VkRenderPassBeginInfo pass{};
                    pass.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
                    pass.renderPass = render_pass_;
                    pass.framebuffer = framebuffers_[image_index];
                    pass.renderArea.extent = swapchain_.extent();
                    pass.clearValueCount = 1;
                    pass.pClearValues = &clear;
                    vkCmdBeginRenderPass(command, &pass, VK_SUBPASS_CONTENTS_INLINE);
                    vkCmdEndRenderPass(command);
                }
                result = vkEndCommandBuffer(command);
                if (result != VK_SUCCESS) { set_error("vkEndCommandBuffer: " + std::to_string(result)); break; }
                vkResetFences(device_, 1, &frame_fences_[frame]);
                const VkPipelineStageFlags wait_stage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
                VkSubmitInfo submit{};
                submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
                submit.waitSemaphoreCount = 1;
                submit.pWaitSemaphores = &image_available_[frame];
                submit.pWaitDstStageMask = &wait_stage;
                submit.commandBufferCount = 1;
                submit.pCommandBuffers = &command;
                submit.signalSemaphoreCount = 1;
                submit.pSignalSemaphores = &render_finished_[image_index];
                std::lock_guard queue_lock(queue_mutex_);
                result = vkQueueSubmit(queue_, 1, &submit, frame_fences_[frame]);
            }
            if (result != VK_SUCCESS) { set_error("vkQueueSubmit: " + std::to_string(result)); break; }
            VkPresentInfoKHR present{};
            present.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
            present.waitSemaphoreCount = 1;
            present.pWaitSemaphores = &render_finished_[image_index];
            present.swapchainCount = 1;
            const VkSwapchainKHR swapchain = swapchain_.handle();
            present.pSwapchains = &swapchain;
            present.pImageIndices = &image_index;
            {
                std::lock_guard queue_lock(queue_mutex_);
                result = vkQueuePresentKHR(queue_, &present);
            }
            if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
                set_error("vkQueuePresentKHR: " + std::to_string(result)); break;
            }
            // Rodada54e: registra o que foi apresentado p/ o gate
            // present-on-latch nao re-blitar a mesma sequence.
            {
                std::lock_guard frame_lock(shared_frame_.mutex);
                if (shared_frame_.sequence == 0)
                    clear_presented = true;
                else
                    last_presented_seq = shared_frame_.presented_sequence;
            }
            ++presented;
            ++presented_total;
            const auto now = std::chrono::steady_clock::now();
            const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - interval_start).count();
            if (elapsed >= 1000) {
                fps_.store(static_cast<float>(presented) * 1000.0f / static_cast<float>(elapsed),
                           std::memory_order_relaxed);
                game_fps_.store(
                    static_cast<float>(game_presented_window) * 1000.0f /
                        static_cast<float>(elapsed),
                    std::memory_order_relaxed);
                presented = 0;
                game_presented_window = 0;
                interval_start = now;
                ++stats_tick;
                uint64_t shared_seq = 0, presented_seq = 0, swaps = 0;
                {
                    std::lock_guard frame_lock(shared_frame_.mutex);
                    shared_seq = shared_frame_.sequence;
                    presented_seq = shared_frame_.presented_sequence;
                    swaps = shared_frame_.swap_count.load(
                        std::memory_order_acquire);
                }
                if (stats_tick % 5 == 0)
                    std::fprintf(stderr,
                        "PRESENT_STATS presented=%llu blitted=%llu "
                        "clear=%llu game_total=%llu shared_seq=%llu "
                        "presented_seq=%llu swap_count=%llu\n",
                        (unsigned long long)presented_total,
                        (unsigned long long)blitted_total,
                        (unsigned long long)clear_total,
                        (unsigned long long)game_presented_total_.load(
                            std::memory_order_relaxed),
                        (unsigned long long)shared_seq,
                        (unsigned long long)presented_seq,
                        (unsigned long long)swaps);
                if (!stats_path_.empty()) {
                    const std::string tmp = stats_path_ + ".tmp";
                    if (FILE* f = std::fopen(tmp.c_str(), "w")) {
                        std::fprintf(f,
                            "game_total=%llu game_fps=%.2f "
                            "presented=%llu blitted=%llu clear=%llu "
                            "shared_seq=%llu presented_seq=%llu "
                            "swap_count=%llu\n",
                            (unsigned long long)game_presented_total_.load(
                                std::memory_order_relaxed),
                            (double)game_fps_.load(
                                std::memory_order_relaxed),
                            (unsigned long long)presented_total,
                            (unsigned long long)blitted_total,
                            (unsigned long long)clear_total,
                            (unsigned long long)shared_seq,
                            (unsigned long long)presented_seq,
                            (unsigned long long)swaps);
                        std::fclose(f);
                        std::rename(tmp.c_str(), stats_path_.c_str());
                    }
                }
            }
            frame = (frame + 1) % kFramesInFlight;
        }
    }

    bool fail_vk(const char* operation, VkResult result) {
        return fail_text(std::string(operation) + " falhou: VkResult=" + std::to_string(result));
    }

    bool fail_text(std::string message) {
        set_error(std::move(message));
        return false;
    }

    void cleanup() {
        const bool had_surface = window_ != nullptr || instance_ != VK_NULL_HANDLE;
        if (device_) {
            std::lock_guard queue_lock(queue_mutex_);
            (void)vkDeviceWaitIdle(device_);
        }
        if (device_) present_fallback_.shutdown();
        present_fallback_ready_ = false;
        if (device_) {
            for (VkFence fence : frame_fences_) if (fence) vkDestroyFence(device_, fence, nullptr);
            for (VkSemaphore semaphore : image_available_) if (semaphore) vkDestroySemaphore(device_, semaphore, nullptr);
            for (VkSemaphore semaphore : render_finished_) if (semaphore) vkDestroySemaphore(device_, semaphore, nullptr);
            for (VkFramebuffer framebuffer : framebuffers_) if (framebuffer) vkDestroyFramebuffer(device_, framebuffer, nullptr);
            if (render_pass_) vkDestroyRenderPass(device_, render_pass_, nullptr);
            for (VkImageView view : image_views_) if (view) vkDestroyImageView(device_, view, nullptr);
            if (command_pool_) vkDestroyCommandPool(device_, command_pool_, nullptr);
        }
        frame_fences_ = {};
        image_available_ = {};
        render_finished_ = {};
        image_fences_.clear();
        framebuffers_.clear();
        image_views_.clear();
        command_buffers_.clear();
        command_pool_ = VK_NULL_HANDLE;
        render_pass_ = VK_NULL_HANDLE;
        // Ordem de teardown: swapchain (desconecta o produtor do
        // BufferQueue) -> surface -> device -> instance -> janela.
        // Sem isso a próxima criação na mesma ANativeWindow é recusada.
        swapchain_ = {};
        surface_ = {};
        if (device_) vkDestroyDevice(device_, nullptr);
        device_ = VK_NULL_HANDLE;
        queue_ = VK_NULL_HANDLE;
        queue_family_ = 0;
        physical_ = VK_NULL_HANDLE;
        device_view_ = {};  // v198: não deixar handles mortos p/ o próximo start
        if (instance_) vkDestroyInstance(instance_, nullptr);
        instance_ = VK_NULL_HANDLE;
        if (window_) ANativeWindow_release(window_);
        window_ = nullptr;
        if (had_surface)
            __android_log_print(ANDROID_LOG_INFO, "F1Recomp",
                "SURFACE_TEARDOWN pid=%d swapchain+surface destruidos, "
                "ANativeWindow liberada", static_cast<int>(getpid()));
        fps_.store(0.0f, std::memory_order_relaxed);
        {
            // Estado limpo p/ reexecutar; o erro de um start que falhou já
            // foi capturado pelo chamador antes do cleanup.
            std::lock_guard lock(status_mutex_);
            status_ = "ANativeWindow aguardando (surface destruída)";
        }
        std::lock_guard frame_lock(shared_frame_.mutex);
        shared_frame_.image = VK_NULL_HANDLE;
        shared_frame_.extent = {};
        shared_frame_.format = VK_FORMAT_UNDEFINED;
        shared_frame_.sequence = 0;
        shared_frame_.presented_sequence = 0;
        // Rodada14 frente D: latch por VdSwap recomeça do zero a cada
        // surface (runner também zera ao ligar o draw).
        shared_frame_.swap_count.store(0, std::memory_order_release);
        shared_frame_.guest_width = 0;
        shared_frame_.guest_height = 0;
        blit_gate_logged_ = false;
        present_path_logged_ = false;
    }

    static constexpr size_t kFramesInFlight = 2;
    std::mutex lifecycle_mutex_;  // serializa start/stop (v198)
    std::atomic<bool> running_{false};
    std::atomic<float> fps_{0.0f};
    std::atomic<uint64_t> game_presented_total_{0};
    std::atomic<float> game_fps_{0.0f};
    mutable std::mutex status_mutex_;
    std::string status_ = "ANativeWindow aguardando";
    std::thread render_thread_;
    ANativeWindow* window_{};
    VkInstance instance_{VK_NULL_HANDLE};
    VkPhysicalDevice physical_{VK_NULL_HANDLE};
    VkDevice device_{VK_NULL_HANDLE};
    VkQueue queue_{VK_NULL_HANDLE};
    uint32_t queue_family_{};
    xenos_vk::AndroidSurface surface_;
    xenos_vk::AndroidSwapchain swapchain_;
    std::mutex queue_mutex_;
    xenos_vk::VulkanDeviceView device_view_;
    VkRenderPass render_pass_{VK_NULL_HANDLE};
    VkCommandPool command_pool_{VK_NULL_HANDLE};
    std::vector<VkImageView> image_views_;
    std::vector<VkFramebuffer> framebuffers_;
    std::vector<VkCommandBuffer> command_buffers_;
    std::array<VkSemaphore, kFramesInFlight> image_available_{};
    std::vector<VkSemaphore> render_finished_;
    std::array<VkFence, kFramesInFlight> frame_fences_{};
    std::vector<VkFence> image_fences_;
    F1SharedFrameState shared_frame_{};
    f1_integration::PresentFallback present_fallback_;
    bool present_fallback_ready_{false};
    std::string stats_path_;
    bool blit_gate_logged_{false};
    bool present_path_logged_{false};
};


// Hub v235: le filesDir/hub.cfg (escrito pelo app Java) ANTES da
// surface/swapchain e do dlopen do runner, traduz a whitelist p/ as env
// flags que host/backend/runner ja leem na inicializacao. Valor fora da
// whitelist = ignorado (default seguro). Loga HUB_CONFIG no runner.log
// (stdout ja redirecionado). Retorna present_res ("native" ou "WxH").
std::string apply_hub_config(const std::string& files_dir) {
    std::string present_res = "native";
    const std::string path = files_dir + "/hub.cfg";
    FILE* f = std::fopen(path.c_str(), "r");
    if (!f) {
        std::fprintf(stderr, "HUB_CONFIG absent (defaults seguros)\n");
        return present_res;
    }
    char buf[8192]{};
    const size_t n = std::fread(buf, 1, sizeof(buf) - 1, f);
    std::fclose(f);
    buf[n] = '\0';
    struct BoolEnv { const char* key; const char* env; };
    static const BoolEnv kBools[] = {
        {"present_on_latch", "F1_R54E_PRESENT_ON_LATCH"},
        {"latch_defer", "F1_R54E_LATCH_DEFER"},
        {"tex_gpu_copy", "F1_R53_TEX_GPU_COPY"},
        {"tex_fast", "F1_R52_TEX_FAST"},
        {"attr_small", "F1_R54_ATTR_SMALL_CACHE"},
        {"fp_one", "F1_R54_FP_ONE"},
        {"hook_dedup", "F1_R54_HOOK_DEDUP"},
        {"lazy_fused", "F1_R54_LAZY_FUSED"},
        {"ssbo_smallmap", "F1_R54_SSBO_SMALLMAP"},
        {"desc_memo", "F1_R54_DESC_MEMO"},
    };
    std::string applied;
    for (char* line = std::strtok(buf, "\n"); line;
         line = std::strtok(nullptr, "\n")) {
        char* eq = std::strchr(line, '=');
        if (!eq || line[0] == '#') continue;
        *eq = '\0';
        const std::string key(line), val(eq + 1);
        auto note = [&](const std::string& what) {
            if (!applied.empty()) applied += ' ';
            applied += key + "=" + what;
        };
        bool handled = false;
        for (const auto& be : kBools) {
            if (key != be.key) continue;
            if (val == "1" || val == "0") {
                setenv(be.env, val.c_str(), 1);
                note(val);
            }
            handled = true;
            break;
        }
        if (handled) continue;
        if (key == "present_mode") {
            if (val == "fifo" || val == "fifo_relaxed") {
                setenv("F1_R54E_PRESENT_MODE", val.c_str(), 1);
                note(val);
            } else if (val == "auto") {
                unsetenv("F1_R54E_PRESENT_MODE");
                note("auto(mailbox-first)");
            }
        } else if (key == "swapchain_images") {
            if (val == "2" || val == "3" || val == "4") {
                setenv("F1_R54E_SWAPCHAIN_IMAGES", val.c_str(), 1);
                note(val);
            }
        } else if (key == "present_res") {
            if (val == "native" || val == "1920x1080" ||
                val == "1280x720" || val == "960x540") {
                present_res = val;
                note(val);
            }
        } else if (key == "pipe_cache" || key == "translate_cache") {
            const char* env = key == "pipe_cache"
                ? "F1_R50_PIPE_CACHE_PATH" : "F1_R50_TRANSLATE_CACHE_PATH";
            if (val == "1") {
                const std::string cache = files_dir +
                    (key == "pipe_cache" ? "/pipe.cache" : "/translate.cache");
                setenv(env, cache.c_str(), 1);
                note("1");
            } else if (val == "0") {
                unsetenv(env);
                note("0");
            }
        } else if (key == "tf_cache") {
            if (val == "1" || val == "0") {
                setenv("F1_R54_TF_MEMO_POPULATE", val.c_str(), 1);
                setenv("F1_R54_TF_STABLE_WINDOW", val.c_str(), 1);
                note(val);
            }
        } else if (key == "diag_timing") {
            // F1_DIAG_TIMING e por presenca da env: OFF = unsetenv.
            if (val == "1") { setenv("F1_DIAG_TIMING", "1", 1); note("1"); }
            else if (val == "0") { unsetenv("F1_DIAG_TIMING"); note("0"); }
        }
        // preset/volume/controles/hud/log: consumidos pelo app Java.
    }
    std::fprintf(stderr, "HUB_CONFIG %s\n",
                 applied.empty() ? "(nenhuma chave valida; defaults)"
                                 : applied.c_str());
    std::fflush(stderr);
    return present_res;
}

DiagnosticSurface surface;

jstring to_java(JNIEnv* env, const std::string& text) {
    return env->NewStringUTF(text.c_str());
}

}  // namespace

extern "C" JNIEXPORT jstring JNICALL
Java_com_f1recomp_MainActivity_nativeCreateSurface(JNIEnv* env, jobject, jobject java_surface) {
    ANativeWindow* window = ANativeWindow_fromSurface(env, java_surface);
    if (!window) return to_java(env, "ERROR ANativeWindow_fromSurface falhou");
    return to_java(env, surface.start(window));
}

extern "C" JNIEXPORT void JNICALL
Java_com_f1recomp_MainActivity_nativeDestroySurface(JNIEnv*, jobject) {
    surface.stop();
}

extern "C" JNIEXPORT jfloat JNICALL
Java_com_f1recomp_MainActivity_nativePresentedFps(JNIEnv*, jobject) {
    return surface.fps();
}

extern "C" JNIEXPORT jlong JNICALL
Java_com_f1recomp_MainActivity_nativeGamePresentedTotal(JNIEnv*, jobject) {
    return static_cast<jlong>(surface.game_presented_total());
}

extern "C" JNIEXPORT jfloat JNICALL
Java_com_f1recomp_MainActivity_nativeGameFps(JNIEnv*, jobject) {
    return surface.game_fps();
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_f1recomp_MainActivity_nativeSurfaceStatus(JNIEnv* env, jobject) {
    return to_java(env, surface.status());
}


// Gera mapped_guest.bin a partir do XEX selecionado (v195: o usuário não
// precisa mais ter o .bin). Retorna "OK ..." ou "ERRO <mensagem p/ tela>".
// Escrita atômica via .tmp + rename; valida que é o título esperado.
extern "C" JNIEXPORT jstring JNICALL
Java_com_f1recomp_MainActivity_nativePrepareMappedImage(JNIEnv* env, jobject,
        jstring xex_path, jstring mapped_path) {
    if (!xex_path || !mapped_path) return to_java(env, "ERRO caminhos vazios");
    const char* xex_chars = env->GetStringUTFChars(xex_path, nullptr);
    const char* mapped_chars = env->GetStringUTFChars(mapped_path, nullptr);
    if (!xex_chars || !mapped_chars) {
        if (xex_chars) env->ReleaseStringUTFChars(xex_path, xex_chars);
        if (mapped_chars) env->ReleaseStringUTFChars(mapped_path, mapped_chars);
        return to_java(env, "ERRO caminhos inválidos");
    }
    const std::string xex(xex_chars), mapped(mapped_chars);
    env->ReleaseStringUTFChars(xex_path, xex_chars);
    env->ReleaseStringUTFChars(mapped_path, mapped_chars);

    std::vector<uint8_t> xex_bytes;
    {
        FILE* f = std::fopen(xex.c_str(), "rb");
        if (!f) return to_java(env, "ERRO não consegui ler o XEX selecionado");
        std::fseek(f, 0, SEEK_END);
        long n = std::ftell(f);
        std::fseek(f, 0, SEEK_SET);
        if (n <= 0 || n > 256L * 1024 * 1024) {
            std::fclose(f);
            return to_java(env, "ERRO tamanho de XEX inválido");
        }
        xex_bytes.resize(size_t(n));
        size_t got = std::fread(xex_bytes.data(), 1, xex_bytes.size(), f);
        std::fclose(f);
        if (got != xex_bytes.size())
            return to_java(env, "ERRO leitura do XEX incompleta");
    }

    std::vector<uint8_t> image;
    f1_xexgen::Result r =
        f1_xexgen::generate_mapped_image(xex_bytes.data(), xex_bytes.size(), image);
    if (!r.ok) return to_java(env, "ERRO " + r.error);
    // O runner recompilado é específico deste título/imagem.
    if (r.image_base != 0x82000000u || r.image_size != 0x14B0000u) {
        char buf[192];
        std::snprintf(buf, sizeof(buf),
                      "ERRO XEX de outro título/versão (base=0x%08x tamanho=%u); "
                      "este port é do F1 2013 (base=0x82000000 tamanho=21692416)",
                      r.image_base, r.image_size);
        return to_java(env, buf);
    }

    const std::string tmp = mapped + ".tmp";
    {
        FILE* f = std::fopen(tmp.c_str(), "wb");
        if (!f) return to_java(env, "ERRO sem espaço/permissão p/ gravar a imagem gerada");
        size_t wrote = std::fwrite(image.data(), 1, image.size(), f);
        bool ok = wrote == image.size() && std::fflush(f) == 0 &&
                  ::fsync(fileno(f)) == 0;
        std::fclose(f);
        if (!ok) {
            std::remove(tmp.c_str());
            return to_java(env, "ERRO falha gravando a imagem gerada (espaço?)");
        }
    }
    if (std::rename(tmp.c_str(), mapped.c_str()) != 0) {
        std::remove(tmp.c_str());
        return to_java(env, "ERRO falha finalizando a imagem gerada");
    }
    char buf[256];
    std::snprintf(buf, sizeof(buf),
                  "OK imagem gerada: %u bytes, base=0x%08x, entry=0x%08x, "
                  "imports=%d, criptografia=%d, compressão=%d",
                  r.image_size, r.image_base, r.entry_point, r.imports_patched,
                  r.encryption_type, r.compression_type);
    __android_log_print(ANDROID_LOG_INFO, "F1Recomp", "MAPPED_GENERATED %s", buf);
    return to_java(env, buf);
}

extern "C" JNIEXPORT jint JNICALL
Java_com_f1recomp_RunnerService_nativeRun(JNIEnv* env, jclass, jobject java_surface,
        jstring mapped_path, jstring xex_path, jstring runner_path, jstring log_path) {
    if (!java_surface || !mapped_path || !xex_path || !runner_path || !log_path)
        return 2;
    const char* mapped_chars = env->GetStringUTFChars(mapped_path, nullptr);
    const char* xex_chars = env->GetStringUTFChars(xex_path, nullptr);
    const char* runner_chars = env->GetStringUTFChars(runner_path, nullptr);
    const char* log_chars = env->GetStringUTFChars(log_path, nullptr);
    if (!mapped_chars || !xex_chars || !runner_chars || !log_chars) {
        if (mapped_chars) env->ReleaseStringUTFChars(mapped_path, mapped_chars);
        if (xex_chars) env->ReleaseStringUTFChars(xex_path, xex_chars);
        if (runner_chars) env->ReleaseStringUTFChars(runner_path, runner_chars);
        if (log_chars) env->ReleaseStringUTFChars(log_path, log_chars);
        return 2;
    }
    const std::string mapped(mapped_chars), xex(xex_chars), runner(runner_chars), log(log_chars);
    env->ReleaseStringUTFChars(mapped_path, mapped_chars);
    env->ReleaseStringUTFChars(xex_path, xex_chars);
    env->ReleaseStringUTFChars(runner_path, runner_chars);
    env->ReleaseStringUTFChars(log_path, log_chars);

    // v198: log ANTES da surface — falha de surface na reexecução tem que
    // cair no runner.log (antes só ia pro logcat e a tela mostrava o erro
    // genérico da restauração diagnóstica).
    {
        const size_t slash = log.rfind('/');
        surface.set_stats_path(
            (slash == std::string::npos ? std::string(".")
                                        : log.substr(0, slash)) +
            "/present.stats");
    }
    FILE* log_file = std::fopen(log.c_str(), "w");
    if (log_file) {
        std::fflush(nullptr);
        (void)dup2(fileno(log_file), STDERR_FILENO);
        (void)dup2(fileno(log_file), STDOUT_FILENO);
        setvbuf(stderr, nullptr, _IOLBF, 0);
        setvbuf(stdout, nullptr, _IOLBF, 0);
    }
    // Hub v235: config do app aplicada antes da surface e do runner.
    std::string hub_files_dir = ".";
    {
        const size_t slash = log.rfind('/');
        if (slash != std::string::npos) hub_files_dir = log.substr(0, slash);
    }
    const std::string hub_present_res = apply_hub_config(hub_files_dir);
    // Rodada 9: a Activity entrega uma SurfaceView NOVA (BufferQueue
    // novo) a cada execução e destrói a diagnóstica antes, então IN_USE
    // aqui só pode ser disconnect ainda propagando no SurfaceFlinger.
    // Retry curto (3x, espelho de SurfaceCycle.MAX_RUNNER_ATTEMPTS) e só
    // p/ VK_ERROR_NATIVE_WINDOW_IN_USE_KHR (-1000000001), com motivo
    // logado; qualquer outro erro falha na hora. start() consome a
    // referência da janela mesmo em falha, então cada tentativa pega uma
    // nova via ANativeWindow_fromSurface.
    std::string surface_status;
    for (int attempt = 1; attempt <= 3; ++attempt) {
        ANativeWindow* window = ANativeWindow_fromSurface(env, java_surface);
        if (window && hub_present_res != "native") {
            // Resolucao de APRESENTACAO (swapchain/compositor); o render
            // interno guest segue 1280x720, o present escala p/ ca.
            int w = 0, h = 0;
            if (std::sscanf(hub_present_res.c_str(), "%dx%d", &w, &h) == 2 &&
                w > 0 && h > 0) {
                const int rc = ANativeWindow_setBuffersGeometry(window, w, h, 0);
                std::fprintf(stderr,
                             "HUB_CONFIG present_res=%s setBuffersGeometry rc=%d\n",
                             hub_present_res.c_str(), rc);
            }
        }
        if (!window) {
            surface_status = "ERROR ANativeWindow_fromSurface falhou (surface inválida/destruída)";
        } else {
            surface_status = surface.start(window);
        }
        if (surface_status.rfind("PRESENT", 0) == 0) break;
        std::fprintf(stderr, "RUNNER_SURFACE_ATTEMPT %d/3 falhou: %s\n",
                     attempt, surface_status.c_str());
        __android_log_print(ANDROID_LOG_ERROR, "F1Recomp",
                            "Runner surface attempt %d: %s", attempt,
                            surface_status.c_str());
        if (surface_status.find("-1000000001") == std::string::npos) break;
        if (attempt < 3) std::this_thread::sleep_for(std::chrono::milliseconds(250));
    }
    if (surface_status.rfind("PRESENT", 0) != 0) {
        std::fprintf(stderr, "RUNNER_SURFACE_ERROR %s\n", surface_status.c_str());
        std::fflush(nullptr);
        if (log_file) std::fclose(log_file);
        return 2;
    }
    F1RunnerVulkanContext context{};
    if (!surface.runner_context(context)) {
        std::fprintf(stderr, "RUNNER_SURFACE_ERROR contexto Vulkan incompleto após PRESENT\n");
        std::fflush(nullptr);
        surface.stop();
        if (log_file) std::fclose(log_file);
        return 2;
    }
    std::fprintf(stderr, "APK Vulkan context ready on %s; runner will attach to same VkDevice/VkQueue\n",
                 surface.status().c_str());
    void* module = dlopen(runner.c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!module) {
        std::fprintf(stderr, "RUNNER_DLOPEN_ERROR=%s\n", dlerror());
        std::fflush(nullptr);
        surface.stop();
        if (log_file) std::fclose(log_file);
        return 78;
    }
    auto validate = reinterpret_cast<F1RunnerVulkanValidation>(
        dlsym(module, "f1_runner_validate_vulkan_context"));
    auto entry = reinterpret_cast<F1RunnerEmbeddedEntry>(
        dlsym(module, "f1_runner_run_embedded"));
    if (!entry || !validate) {
        std::fprintf(stderr, "RUNNER_ENTRY_ERROR=%s\n", dlerror());
        std::fflush(nullptr);
        dlclose(module);
        surface.stop();
        if (log_file) std::fclose(log_file);
        return 78;
    }
    int result = 78;
    try {
        const int validation = validate(&context);
        if (validation != 0) {
            std::fprintf(stderr, "SHARED_VULKAN_VALIDATION_EXIT=%d\n", validation);
            result = validation;
        } else {
            result = entry(mapped.c_str(), xex.c_str(), &context);
        }
    } catch (const std::exception& exception) {
        std::fprintf(stderr, "RUNNER_EXCEPTION=%s\n", exception.what());
        result = 78;
    } catch (...) {
        std::fputs("RUNNER_EXCEPTION=unknown\n", stderr);
        result = 78;
    }
    std::fprintf(stderr, "RUNNER_EXIT=%d\n", result);
    std::fflush(nullptr);
    // Ordem de teardown (rodada 9): destruir swapchain+surface e liberar
    // a ANativeWindow ANTES do dlclose (destrutores estáticos do runner
    // não podem tocar device/fila já mortos) e antes do broadcast de fim
    // — quem recebe o broadcast já pode recriar a diagnóstica. O
    // RunnerService mata o processo logo depois, como garantia final de
    // disconnect do produtor.
    surface.stop();
    std::fprintf(stderr, "RUNNER_SURFACE_RELEASED swapchain+surface destruidos, ANativeWindow liberada\n");
    std::fflush(nullptr);
    dlclose(module);
    if (log_file) std::fclose(log_file);
    return result;
}
