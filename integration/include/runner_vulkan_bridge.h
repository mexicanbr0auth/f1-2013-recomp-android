#pragma once

#include <vulkan/vulkan.h>

#include <atomic>
#include <cstdint>
#include <mutex>

// ABI shared between the APK host DSO and the independently linkable runner.
// All Vulkan objects and the mutex remain owned by the host process.
//
// v193 bridge v2: além do device/queue compartilhados (v1), o host expõe
// extent/formato da swapchain e um estado de frame compartilhado. O runner
// renderiza cada PreparedDraw num host RT próprio (criado no device do host).
// Rodada14 frente D (flicker rosa): publicar o RT a cada draw expunha passes
// intermediários (clear rosa 640x360 de RT auxiliar no mesmo host RT) ao
// present contínuo do host. Agora o runner só publica um snapshot latched
// (cópia RT0 -> imagem de present) em fronteira de frame: EVENT_WRITE_SHD
// presentation counter (na ordem do PM4) ou, como esse evento para de vir
// no loading (6 no total, medido na VM), no primeiro draw de conteúdo da
// superfície front após um VdSwap do guest (swap_count abaixo, incrementado
// pelo runner em __imp__VdSwap). O render_loop do host blita a imagem
// latched quando sequence>0, senão mostra o clear diagnóstico; re-blitar a
// mesma imagem entre latches é seguro porque ela só muda no latch, sob
// `mutex`, com submits ordenados na mesma queue.
// Contrato de layout: a imagem publicada está em
// VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL após o submit do runner (fence já
// esperada) e o blit do host a mantém nesse layout. Acesso é serializado
// por `mutex` (record+submit do blit e render+latch do draw); submits na
// mesma queue ordenam o trabalho de GPU restante.
struct F1SharedFrameState {
    std::mutex mutex;
    VkImage image{VK_NULL_HANDLE};       // imagem latched do runner (não-dono)
    VkExtent2D extent{};                 // extent da imagem publicada
    VkFormat format{VK_FORMAT_UNDEFINED};
    uint64_t sequence{};                 // frames latched (0 = nenhum)
    uint64_t presented_sequence{};       // última sequence blitada pelo host
    // VdSwap do guest (fronteira de present real do título). Escrito pela
    // thread guest do runner, lido pela worker PM4 no sink; sem mutex.
    std::atomic<uint64_t> swap_count{};
    // Região guest dentro do RT (união dos viewports do frame, em pixels do
    // RT; viewport guest é cru, sem escala). Present recorta essa região e
    // escala p/ swapchain mantendo aspect (letterbox). w/h=0 = RT inteiro.
    int32_t guest_x{};
    int32_t guest_y{};
    uint32_t guest_width{};
    uint32_t guest_height{};
};

struct F1RunnerVulkanContext {
    VkPhysicalDevice physical_device{VK_NULL_HANDLE};
    VkDevice device{VK_NULL_HANDLE};
    VkQueue graphics_queue{VK_NULL_HANDLE};
    uint32_t graphics_queue_family{};
    std::mutex* graphics_queue_mutex{};
    // --- bridge v2 (v193) ---
    uint32_t bridge_version{2};
    VkExtent2D swapchain_extent{};
    VkFormat swapchain_format{VK_FORMAT_UNDEFINED};
    F1SharedFrameState* shared_frame{};
};

using F1RunnerEmbeddedEntry = int (*)(const char* mapped_image,
                                      const char* xex_path,
                                      const F1RunnerVulkanContext* vulkan);

using F1RunnerVulkanValidation = int (*)(const F1RunnerVulkanContext* vulkan);
