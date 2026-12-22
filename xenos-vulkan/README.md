# Xenos to Vulkan backend (incremental)

This is a reusable library boundary, not yet an Xenos renderer. The runtime keeps ownership of the Android window, Vulkan instance/device, and queue; `VulkanDeviceView::attach` retains a non-owning view and validates the supplied graphics queue family. The virtual-device descriptor records the documented 10 MiB Xenos EDRAM model. The PM4 register state is owned by a single GPU command worker. The guest ring has one producer; it copies only complete packet prefixes into a bounded immutable queue and advances its staged read pointer only after queue acceptance. The worker never reads guest memory directly. It does not report engine readiness.

## Implemented in this first slice

- CPU-side register storage and bounded PM4 packet framing for type 0 writes, type 1 paired writes, type 2 NOP, and type 3 NOP.
- A callback contract for type 3 operations, `REG_TO_MEM` (0x3E), and `MEM_WRITE` (0x3D), including Xenos address-selected endian modes. Unsupported opcodes fail explicitly; draw packets are delivered to an installed renderer handler, or fail with a precise missing-pipeline message when none is installed.
- A bounded guest-backed ring-buffer view with power-of-two sizing, wrap handling, bounded snapshots, and read-pointer advancement only through complete packets. `GuestMemoryView` adapts a range-checked byte reader and converts guest big-endian dwords; locking and write-pointer publication are still supplied by the runtime callback. The current runtime physical-memory allocator now validates physical-alias round trips for tracked allocations, but its volatile PPC stores are not yet synchronized for a concurrent GPU reader.
- Mapped host-visible Vulkan buffers with non-coherent flush/invalidate handling and explicit transfer/fence readback coverage. Non-owning Vulkan device integration uses Vulkan 1.0 core queries. No optional extension or desktop-only feature is required by this layer.
- Android surface and swapchain ownership wrappers using `VK_KHR_android_surface` and `VK_KHR_swapchain`, FIFO presentation, queried surface format/extent/alpha support, and concurrent sharing when graphics and present queues differ.
- A physical-device capability audit executable under `tests/`.

The CPU-to-worker queue has bounded backpressure, per-batch tickets, completion callbacks, and sticky fail-stop errors. The F1 runner now connects PPC MMIO, guest ring memory, software PM4 dispatch, fence completion, event writes, and interrupts. Its Android Service owns the ANativeWindow surface/device/swapchain and passes a synchronized non-owning device/queue view to the runner. The regular native CLI can still create its own headless device. The APK path currently presents only a diagnostic clear: no guest shader translation, EDRAM/render targets, buffer fetch, or real title draw has been implemented. PM4 unit fixtures remain synthetic and do not prove title graphics execution.

## Build

```sh
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=24 -DCMAKE_BUILD_TYPE=Release
cmake --build build --target xenos_vulkan
```

## Xenia study and license

The Xenia GPU documentation identifies `command_processor.cc`, `xenos.h`, and `register_table.inc` as the primary PM4/register references. Its Vulkan path includes a reusable Xenos microcode to SPIR-V translator, but that translator depends on Xenia's shader model, SPIR-V builder, register/state contracts, device feature selection, and resource conventions. Blindly copying only the translator would not produce compatible shaders. The full command processor, Vulkan renderer, render-target/texture caches, and shader translator are not vendored in this first slice; their contracts need to be extracted or integrated as a coherent dependency in later batches.

The ReXGlue SDK is a useful example of extracting Xenia GPU components, but its current upstream build supports Windows/Linux/macOS only and has no Android target, so it is not directly consumable by this NDK project. Xenia's root license is BSD 3-Clause. No Xenia source code has been copied into this module. If a compatible source file is adopted later, preserve its copyright and license notice and include the license in redistributed source and binary documentation as required. References: [Xenia GPU overview](https://github.com/xenia-project/xenia/blob/master/docs/gpu.md), [PM4 definitions](https://github.com/xenia-project/xenia/blob/master/src/xenia/gpu/xenos.h), [SPIR-V translator](https://github.com/xenia-project/xenia/blob/master/src/xenia/gpu/spirv_shader_translator.h), [Xenia license](https://github.com/xenia-project/xenia/blob/master/LICENSE).

`tests/gpu-worker-smoke.cpp` exercises immutable producer snapshots, one-thread PM4 state, bounded ticket retention, ordered batches, completion signaling, and explicit fault propagation. `tests/guest-ring-worker-smoke.cpp` connects big-endian guest ring snapshots to that worker and verifies partial packet retention. `tests/guest-memory-ring-smoke.cpp` exercises a synthetic big-endian guest-memory callback through incremental ring parsing and PM4 registers. `tests/vulkan-buffer-smoke.cpp` submits a real Vulkan buffer copy and verifies fence/readback bytes. Enable both with `-DXENOS_VK_BUILD_SMOKE_TESTS=ON`; these are backend fixtures, not game execution.

`tests/vulkan-attach-smoke.cpp` creates a Vulkan 1.0 device using only core APIs and validates the non-owning `VulkanDeviceView` contract. This verifies host-device integration only; it does not initialize Xenos engines or present a surface.

### Integrated guest doorbell and completion path

`XenosGraphicsDevice` binds the register worker, a bounded guest ring, a Vulkan queue fence, and caller-supplied checked guest read/write callbacks. MMIO `CP_RB_WPTR` (`0x1C5`) snapshots complete packets synchronously on the producer side; the worker only receives owned host-order data. It writes BE RPTR after a fence and can notify a host completion observer. The caller owns guest-memory lifetime and must serialize producers to the same ring. Other Vulkan submitters sharing this queue must hold `vulkan_queue_mutex()`.

The runner adapter routes PPC MMIO writes and observed MMIO reads into `XenosGraphicsDevice`, binds checked guest-ring snapshots, and dispatches supported PM4 interrupt masks to guest callback threads after queue-fence completion. `VdInitializeEngines` checks that guest PFP/ME address inputs are readable before enabling the software PM4 dispatcher; it does not execute the firmware bytes. `PM4_ME_INIT` retains its ME payload, and unsupported commands remain failures. In the APK Service path, the runtime attaches to the host-created Android surface/device/queue; a standalone CLI can instead own a headless Vulkan device. The current host render loop still clears diagnostic color only. Draw/DMA translation, shaders, EDRAM, render targets, and resolves remain absent, so this path has not rendered F1 content.

### Android host integration and PM4 memory writes (v190/v191)

The development APK now transfers surface use to an isolated `RunnerService`. That process owns the real ANativeWindow Vulkan surface, swapchain, device, and graphics queue; the embedded runtime attaches to the same device and queue through `VulkanDeviceView`, sharing the queue mutex. The application host retains acquire, present, and swapchain resource lifetime. This integration was built with NDK r27d and launched on a Galaxy A07 / Mali-G57 MC2. The existing render loop currently clears only a diagnostic background; no real title draw/frame was captured.

The PM4 interpreter now supports the reference `MEM_WRITE` and `REG_TO_MEM` guest-physical write packets. `pm4-smoke.cpp` checks BE output and all four endian modes and runs on the A07. Xenos draw packets remain deliberately unimplemented until a renderer handler with index/vertex fetch, translated shader, EDRAM/render-target state, and actual Vulkan draw/present path is installed. The v191 original XEX still faults in PPC at guest `0x34DFC770` after two CP write-pointer writes, before any observed draw. See `case-f1-2013/PORT_STATUS.md` for hashes and exact run evidence.
