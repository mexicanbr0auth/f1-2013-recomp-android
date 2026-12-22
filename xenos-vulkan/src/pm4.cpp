#include "xenos_vk/pm4.h"

#include <algorithm>
#include <memory>
#include <new>
#include <thread>
#include <chrono>

namespace xenos_vk {

namespace {

uint32_t swap_gpu_word(uint32_t value, uint32_t endian_mode) noexcept {
    switch (endian_mode & 3u) {
        case 1:
            return ((value & 0x00FF00FFu) << 8) |
                   ((value & 0xFF00FF00u) >> 8);
        case 2:
            return __builtin_bswap32(value);
        case 3:
            return (value << 16) | (value >> 16);
        default:
            return value;
    }
}

}  // namespace

FramePrefixResult frame_complete_pm4_prefix(
    std::span<const uint32_t> words) {
    FramePrefixResult result{};
    size_t cursor = 0;
    while (cursor < words.size()) {
        const size_t offset = cursor;
        const uint32_t header = words[cursor++];
        const uint32_t type = header >> 30;
        size_t payload_count = 0;
        if (type == 0) {
            payload_count = ((header >> 16) & 0x3FFFu) + 1;
            const uint32_t reg = header & 0x7FFFu;
            const bool write_one_register = ((header >> 15) & 1u) != 0;
            if (uint64_t(reg) + (write_one_register ? 1u : payload_count) >
                CommandProcessor::kRegisterCount) {
                result.code = ParseCode::invalid_register_range;
                result.offending_header = header;
                result.complete_dwords = offset;
                return result;
            }
        } else if (type == 1) {
            if (((header >> 22) & 0xFFu) != 0) {
                result.code = ParseCode::malformed_type1;
                result.offending_header = header;
                result.complete_dwords = offset;
                return result;
            }
            payload_count = 2;
        } else if (type == 2) {
            if (header != 0x80000000u) {
                result.code = ParseCode::unsupported_packet;
                result.offending_header = header;
                result.complete_dwords = offset;
                return result;
            }
        } else {
            payload_count = ((header >> 16) & 0x3FFFu) + 1;
        }
        if (payload_count > words.size() - cursor) {
            result.code = ParseCode::truncated_payload;
            result.offending_header = header;
            result.complete_dwords = offset;
            return result;
        }
        cursor += payload_count;
        ++result.packet_count;
        result.complete_dwords = cursor;
    }
    if (words.empty()) result.code = ParseCode::empty;
    return result;
}

bool expand_indirect_buffers(
    std::span<const uint32_t> input,
    const CommandProcessor::ReadIndirectBufferDwords& read_indirect,
    std::vector<uint32_t>& output, std::string& error) {
    constexpr size_t kMaximumExpandedDwords = 1u << 20;
    constexpr unsigned kMaximumIndirectDepth = 16;
    output.clear();
    try {
        size_t input_budget = kMaximumExpandedDwords;
        std::function<bool(std::span<const uint32_t>, unsigned)> expand;
        expand = [&](std::span<const uint32_t> stream, unsigned depth) {
            if (depth > kMaximumIndirectDepth) {
                error = "PM4 indirect-buffer nesting exceeds its safety limit";
                return false;
            }
            if (stream.size() > input_budget) {
                error = "PM4 indirect inputs exceed their aggregate dword safety limit";
                return false;
            }
            input_budget -= stream.size();
            const FramePrefixResult framing = frame_complete_pm4_prefix(stream);
            std::span<const uint32_t> executable = stream;
            if (framing.code == ParseCode::truncated_payload) {
                // Xenia executes complete packets until the malformed packet,
                // stops this indirect buffer, then returns to its caller.
                // Preserve that packet boundary and leave the bad tail out.
                if (!framing.complete_dwords) {
                    error = "PM4 indirect buffer starts with a truncated packet";
                    return false;
                }
                executable = stream.first(framing.complete_dwords);
            } else if (framing.code != ParseCode::complete &&
                       framing.code != ParseCode::empty) {
                error = "PM4 indirect buffer has invalid packet framing";
                return false;
            }
            size_t cursor = 0;
            while (cursor < executable.size()) {
                const size_t packet_start = cursor;
                const uint32_t header = executable[cursor++];
                const uint32_t type = header >> 30;
                size_t payload_count = 0;
                if (type == 0) payload_count = ((header >> 16) & 0x3FFFu) + 1;
                else if (type == 1) payload_count = 2;
                else if (type == 3) payload_count = ((header >> 16) & 0x3FFFu) + 1;
                if (payload_count > executable.size() - cursor) {
                    error = "PM4 indirect packet payload exceeds its buffer";
                    return false;
                }
                if (type == 3 && (((header >> 8) & 0xFFu) == 0x3Fu ||
                                  ((header >> 8) & 0xFFu) == 0x37u)) {
                    if ((header & 1u) || payload_count != 2) {
                        error = "predicated or malformed PM4 indirect-buffer packet is unsupported";
                        return false;
                    }
                    const uint32_t gpu_address = executable[cursor];
                    const uint32_t length_word = executable[cursor + 1];
                    if (length_word & ~0xFFFFFu) {
                        error = "PM4 indirect-buffer length has reserved high bits set";
                        return false;
                    }
                    const uint32_t length = length_word & 0xFFFFFu;
                    if (length) {
                        if (!read_indirect) {
                            error = "PM4 indirect-buffer reader is not connected";
                            return false;
                        }
                        std::vector<uint32_t> indirect;
                        if (!read_indirect(gpu_address, length, indirect, error)) {
                            if (error.empty()) error = "PM4 indirect-buffer guest read failed";
                            return false;
                        }
                        if (indirect.size() != length) {
                            error = "PM4 indirect-buffer reader returned the wrong dword count";
                            return false;
                        }
                        if (!expand(indirect, depth + 1)) return false;
                    }
                } else {
                    const size_t packet_dwords = 1 + payload_count;
                    if (packet_dwords > kMaximumExpandedDwords - output.size()) {
                        error = "expanded PM4 stream exceeds its dword safety limit";
                        return false;
                    }
                    output.insert(output.end(), executable.begin() + packet_start,
                                  executable.begin() + packet_start + packet_dwords);
                }
                cursor += payload_count;
            }
            return true;
        };
        if (!expand(input, 0)) return false;
        if (output.empty() && !input.empty()) output.push_back(0x80000000u);
        return true;
    } catch (const std::bad_alloc&) {
        output.clear();
        error = "could not allocate expanded PM4 command snapshot";
        return false;
    }
}

CommandProcessor::CommandProcessor()
    : registers_(new (std::nothrow) uint32_t[kRegisterCount]{}) {}

uint32_t CommandProcessor::read_register(uint32_t index) const noexcept {
    return registers_ && index < kRegisterCount ? registers_[index] : 0;
}

bool CommandProcessor::write_register(uint32_t index, uint32_t value) noexcept {
    if (!registers_ || index >= kRegisterCount) return false;
    registers_[index] = value;
    return true;
}

void CommandProcessor::reset() noexcept {
    if (registers_) std::fill_n(registers_.get(), kRegisterCount, 0u);
    packets_processed_ = 0;
}

bool CommandProcessor::dispatch_type3(const PacketView& packet,
                                      const PacketHandler& handler,
                                      std::string& error) {
    if (packet.opcode == kOpcodeNop) return true;
    if (handler) return handler(packet, error);
    if (packet.opcode == kOpcodeDrawIndx ||
        packet.opcode == kOpcodeDrawIndxBin ||
        packet.opcode == kOpcodeDrawIndx2Bin ||
        packet.opcode == kOpcodeDrawIndx2) {
        error = "Xenos draw packet observed, but vertex/index fetch, shader translation, "
                "render-target state, and Vulkan draw submission are not implemented";
        return false;
    }
    error = "unimplemented PM4 type-3 opcode";
    return false;
}

ParseResult CommandProcessor::process(std::span<const uint32_t> words,
                                      const PacketHandler& type3_handler,
                                      const ReadGpuDword& read_gpu_dword,
                                      const WriteGpuDword& write_gpu_dword) {
    ParseResult result{};
    if (!registers_) {
        result.code = ParseCode::out_of_memory;
        return result;
    }
    if (words.empty()) {
        result.code = ParseCode::empty;
        return result;
    }

    size_t cursor = 0;
    std::string error;
    while (cursor < words.size()) {
        const uint32_t header = words[cursor];
        const uint32_t type = header >> 30;
        const size_t offset = cursor++;
        PacketView packet{};
        packet.dword_offset = offset;

        if (type == 0) {
            packet.kind = PacketKind::type0;
            const size_t count = ((header >> 16) & 0x3FFFu) + 1;
            packet.register_index = static_cast<uint16_t>(header & 0x7FFFu);
            packet.register_write_one = ((header >> 15) & 1u) != 0;
            if (count > words.size() - cursor) {
                result.code = ParseCode::truncated_payload;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
            if (uint64_t(packet.register_index) +
                    (packet.register_write_one ? 1u : count) >
                kRegisterCount) {
                result.code = ParseCode::invalid_register_range;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
            packet.payload = words.subspan(cursor, count);
            if (packet.register_write_one) {
                // Bit15: repeated writes to the base register (shader/constant
                // upload path); only the last dword remains visible.
                registers_[packet.register_index] = packet.payload.back();
            } else {
                std::copy(packet.payload.begin(), packet.payload.end(),
                          registers_.get() + packet.register_index);
            }
            cursor += count;
        } else if (type == 1) {
            // Type-1 contains two register writes. Reserved address bits are
            // checked rather than silently masked into a different register.
            packet.kind = PacketKind::type1;
            if (((header >> 22) & 0xFFu) != 0) {
                result.code = ParseCode::malformed_type1;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
            if (words.size() - cursor < 2) {
                result.code = ParseCode::truncated_payload;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
            const uint32_t reg0 = (header >> 0) & 0x7FFu;
            const uint32_t reg1 = (header >> 11) & 0x7FFu;
            if (reg0 >= kRegisterCount || reg1 >= kRegisterCount) {
                result.code = ParseCode::invalid_register_range;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
            packet.payload = words.subspan(cursor, 2);
            registers_[reg0] = words[cursor];
            registers_[reg1] = words[cursor + 1];
            cursor += 2;
        } else if (type == 2) {
            packet.kind = PacketKind::type2;
            if (header != 0x80000000u) {
                result.code = ParseCode::unsupported_packet;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
        } else {
            packet.kind = PacketKind::type3;
            const size_t count = ((header >> 16) & 0x3FFFu) + 1;
            packet.opcode = static_cast<uint8_t>((header >> 8) & 0xFFu);
            packet.predicate = (header & 1u) != 0;
            if (count > words.size() - cursor) {
                result.code = ParseCode::truncated_payload;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
            packet.payload = words.subspan(cursor, count);
            bool dispatched = false;
            if (packet.opcode == 0x21) { // PM4_REG_RMW
                if (count != 3) {
                    error = "REG_RMW requires exactly three payload dwords";
                } else {
                    const uint32_t info = packet.payload[0];
                    const uint32_t destination = info & 0x1FFFu;
                    const uint32_t and_operand = (info & 0x80000000u)
                        ? registers_[packet.payload[1] & 0x1FFFu]
                        : packet.payload[1];
                    const uint32_t or_operand = (info & 0x40000000u)
                        ? registers_[packet.payload[2] & 0x1FFFu]
                        : packet.payload[2];
                    registers_[destination] =
                        (registers_[destination] & and_operand) | or_operand;
                    dispatched = true;
                }
            } else if (packet.opcode == 0x3B) { // PM4_INVALIDATE_STATE
                if (count != 1) {
                    error = "INVALIDATE_STATE requires exactly one payload dword";
                } else {
                    // This processor has no decoded-state cache to invalidate.
                    dispatched = true;
                }
            } else if (packet.opcode == 0x58) { // PM4_EVENT_WRITE_SHD
                if (count != 3) {
                    error = "EVENT_WRITE_SHD requires exactly three payload dwords";
                } else if (!write_gpu_dword) {
                    error = "EVENT_WRITE_SHD guest physical-memory writer is not connected";
                } else {
                    const uint32_t initiator = packet.payload[0];
                    const uint32_t address = packet.payload[1];
                    if (initiator & 0x80000000u) {
                        error = "EVENT_WRITE_SHD requests a presentation counter, but no presentation counter is connected";
                    } else {
                        const uint32_t value = swap_gpu_word(packet.payload[2],
                                                              address & 3u);
                        if (!write_gpu_dword(address & ~3u, value, error)) {
                            if (error.empty()) error = "EVENT_WRITE_SHD guest writeback failed";
                        } else {
                            registers_[0x21F9u] = initiator & 0x3Fu;
                            dispatched = true;
                        }
                    }
                }
            } else if (packet.opcode == kOpcodeRegToMem) { // PM4_REG_TO_MEM
                if (count != 2) {
                    error = "REG_TO_MEM requires exactly two payload dwords";
                } else if (!write_gpu_dword) {
                    error = "REG_TO_MEM guest physical-memory writer is not connected";
                } else {
                    const uint32_t source_register = packet.payload[0];
                    const uint32_t encoded_address = packet.payload[1];
                    if (source_register >= kRegisterCount) {
                        error = "REG_TO_MEM source register is out of range";
                    } else {
                        const uint32_t value = swap_gpu_word(
                            registers_[source_register], encoded_address & 3u);
                        if (!write_gpu_dword(encoded_address & ~3u, value, error)) {
                            if (error.empty()) error = "REG_TO_MEM guest writeback failed";
                        } else {
                            dispatched = true;
                        }
                    }
                }
            } else if (packet.opcode == kOpcodeMemWrite) { // PM4_MEM_WRITE
                if (count < 2) {
                    error = "MEM_WRITE requires an address and at least one data dword";
                } else if (!write_gpu_dword) {
                    error = "MEM_WRITE guest physical-memory writer is not connected";
                } else {
                    const uint32_t encoded_address = packet.payload[0];
                    const uint32_t base_address = encoded_address & ~3u;
                    const uint64_t last_address = uint64_t(base_address) +
                        uint64_t(count - 2u) * sizeof(uint32_t);
                    if (last_address > UINT32_MAX - 3u) {
                        error = "MEM_WRITE address range overflows guest physical memory";
                    } else {
                        dispatched = true;
                        for (size_t i = 1; i < count; ++i) {
                            const uint32_t address = base_address +
                                static_cast<uint32_t>((i - 1u) * sizeof(uint32_t));
                            const uint32_t value = swap_gpu_word(packet.payload[i],
                                                                 encoded_address & 3u);
                            if (!write_gpu_dword(address, value, error)) {
                                if (error.empty()) error = "MEM_WRITE guest writeback failed";
                                dispatched = false;
                                break;
                            }
                        }
                    }
                }
            } else if (packet.opcode == 0x3C) { // PM4_WAIT_REG_MEM
                if (count != 5) {
                    error = "WAIT_REG_MEM requires exactly five payload dwords";
                } else {
                    const uint32_t wait_info = packet.payload[0];
                    const uint32_t poll_addr = packet.payload[1];
                    const uint32_t reference = packet.payload[2];
                    const uint32_t mask = packet.payload[3];
                    const bool memory = (wait_info & 0x10u) != 0;
                    if (!memory && poll_addr >= kRegisterCount) {
                        error = "WAIT_REG_MEM register index is out of range";
                    } else if (memory && !read_gpu_dword) {
                        error = "WAIT_REG_MEM memory reader is not connected";
                    } else {
                        const uint32_t wait = packet.payload[4];
                        const auto deadline = std::chrono::steady_clock::now() +
                                              std::chrono::seconds(30);
                        for (;;) {
                            uint32_t value = 0;
                            if (memory) {
                                if (!read_gpu_dword(poll_addr, value, error)) {
                                    if (error.empty()) error = "WAIT_REG_MEM guest read failed";
                                    break;
                                }
                            } else {
                                value = registers_[poll_addr];
                            }
                            const uint32_t masked = value & mask;
                            bool matched = false;
                            switch (wait_info & 7u) {
                                case 0: matched = false; break;
                                case 1: matched = masked < reference; break;
                                case 2: matched = masked <= reference; break;
                                case 3: matched = masked == reference; break;
                                case 4: matched = masked != reference; break;
                                case 5: matched = masked >= reference; break;
                                case 6: matched = masked > reference; break;
                                case 7: matched = true; break;
                            }
                            if (matched) { dispatched = true; break; }
                            if (std::chrono::steady_clock::now() >= deadline) {
                                error = "WAIT_REG_MEM timed out without satisfying its comparison";
                                break;
                            }
                            if (wait >= 0x100u) {
                                std::this_thread::sleep_for(
                                    std::chrono::milliseconds(wait / 0x100u));
                            } else {
                                std::this_thread::yield();
                            }
                        }
                    }
                }
            } else {
                dispatched = dispatch_type3(packet, type3_handler, error);
            }
            if (!dispatched) {
                result.code = ParseCode::unsupported_packet;
                result.consumed_dwords = offset;
                result.offending_header = header;
                result.error = std::move(error);
                break;
            }
            cursor += count;
        }
        ++result.packet_count;
        ++packets_processed_;
    }
    if (result.code == ParseCode::complete) result.consumed_dwords = cursor;
    return result;
}

}  // namespace xenos_vk
