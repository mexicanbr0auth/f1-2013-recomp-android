#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <vector>
#include <memory>
#include <span>
#include <string>

namespace xenos_vk {

enum class PacketKind : uint8_t { type0, type1, type2, type3 };

struct PacketView {
    PacketKind kind{};
    uint8_t opcode{};
    uint16_t register_index{};
    bool register_write_one{};  // type-0 bit15: all payload dwords target register_index
    bool predicate{};
    std::span<const uint32_t> payload{};
    size_t dword_offset{};
};

enum class ParseCode : uint8_t {
    complete,
    empty,
    out_of_memory,
    truncated_header,
    truncated_payload,
    malformed_type1,
    invalid_register_range,
    unsupported_packet,
};

struct ParseResult {
    ParseCode code{ParseCode::complete};
    size_t consumed_dwords{};
    size_t packet_count{};
    uint32_t offending_header{};
    std::string error;
};

struct FramePrefixResult {
    ParseCode code{ParseCode::complete};
    size_t complete_dwords{};
    size_t packet_count{};
    uint32_t offending_header{};
};

// Finds the longest prefix ending on a full packet boundary without mutating
// GPU state. This lets the CPU snapshot only complete packets for the worker.
FramePrefixResult frame_complete_pm4_prefix(std::span<const uint32_t> dwords);

// A bounded CPU-side PM4 packet framer and register file. It intentionally
// rejects packet opcodes whose semantics are not implemented by this backend.
class CommandProcessor {
public:
    static constexpr uint32_t kRegisterCount = 0x50000;
    static constexpr uint8_t kOpcodeNop = 0x10;
    static constexpr uint8_t kOpcodeDrawIndx = 0x22;
    static constexpr uint8_t kOpcodeDrawIndxBin = 0x34;
    static constexpr uint8_t kOpcodeDrawIndx2Bin = 0x35;
    static constexpr uint8_t kOpcodeDrawIndx2 = 0x36;
    static constexpr uint8_t kOpcodeMemWrite = 0x3D;
    static constexpr uint8_t kOpcodeRegToMem = 0x3E;

    using PacketHandler = std::function<bool(const PacketView&, std::string&)>;
    using ReadIndirectBufferDwords = std::function<bool(
        uint32_t gpu_address, uint32_t dword_count,
        std::vector<uint32_t>& output, std::string& error)>;
    using ReadGpuDword = std::function<bool(uint32_t gpu_address,
                                            uint32_t& value,
                                            std::string& error)>;
    using WriteGpuDword = std::function<bool(uint32_t gpu_address,
                                             uint32_t value,
                                             std::string& error)>;

    CommandProcessor();
    ParseResult process(std::span<const uint32_t> dwords,
                        const PacketHandler& type3_handler = {},
                        const ReadGpuDword& read_gpu_dword = {},
                        const WriteGpuDword& write_gpu_dword = {});

    uint32_t read_register(uint32_t index) const noexcept;
    bool write_register(uint32_t index, uint32_t value) noexcept;
    void reset() noexcept;
    uint64_t packets_processed() const noexcept { return packets_processed_; }

private:
    bool dispatch_type3(const PacketView&, const PacketHandler&, std::string&);
    std::unique_ptr<uint32_t[]> registers_;
    uint64_t packets_processed_{};
};

// PFP-style software expansion of PM4_INDIRECT_BUFFER/PFD before publishing
// an immutable command snapshot. The reader runs synchronously on the WPTR
// producer, so the GPU worker never touches mutable guest memory.
bool expand_indirect_buffers(
    std::span<const uint32_t> input,
    const CommandProcessor::ReadIndirectBufferDwords& read_indirect,
    std::vector<uint32_t>& output, std::string& error);

}  // namespace xenos_vk
