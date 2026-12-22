# Local graphics backend probes

`pm4-smoke.cpp` validates only synthetic PM4 framing/register state and a host-array ring fixture. It does not run PPC code or game commands.

`vulkan-capabilities.cpp` queries the active Vulkan physical device through the Android system loader. Its output is a device capability observation, not evidence that Xenos rendering works.

`vulkan-buffer-smoke.cpp` allocates host-visible Vulkan buffers, writes a deterministic fixture, copies it with a real Vulkan command submission, applies a transfer-to-host barrier, and checks the readback. It validates buffer allocation/cache synchronization on the driver, not game rendering.
