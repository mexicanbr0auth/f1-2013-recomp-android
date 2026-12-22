// Diagnostic entry harness for already-translated PPC programs.
#include "ppc_recomp_shared.h"
#include "ppc-diagnostic-launcher.h"
#include "guest-module.h"
#include "guest-virtual-memory.h"
#include "xbox-memory-imports.h"
#include "runtime-services.h"
#include "xbox-thread-runtime.h"
#include "xbox-physical-memory.h"
#include "xenos_vk/xenos_device.h"
#include "xenos_vk/vulkan_device.h"
#include "xenos_vk/vulkan_queue_fence.h"
#include "runner_vulkan_bridge.h"
#include "f1_draw_integration.h"
#include <algorithm>
#include <csignal>
#include <chrono>
#include <fstream>
#include <array>
#include <atomic>
#include <condition_variable>
#include <dlfcn.h>
#include <ucontext.h>
#include <linux/perf_event.h>
#include <linux/hw_breakpoint.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <cerrno>
#include <sys/syscall.h>
#include <unistd.h>
#include <memory>
#include <map>
#include <stdexcept>
#include <mutex>
#include <unordered_map>
#include <vector>

static GuestArena* guest_arena = nullptr;
static std::array<std::atomic<uint32_t>, 128> watched_guest_store_addresses{};
static std::atomic<uint32_t> watched_guest_store_count{0};
static std::atomic<uintptr_t> list_watch_host_page{0};
static std::atomic<uint32_t> list_watch_armed{0};
static std::atomic<int> list_hw_watch_fd{-1};
static thread_local PPCContext* active_context = nullptr;
static std::atomic<uint64_t> v174_list_store_sequence{0};

static void f1_v187_emit_overlap(const char*, uint8_t*, uint32_t, uint32_t, uint32_t);

extern "C" void f1_v174_list_store(PPCContext& ctx, uint8_t* base, uint32_t address, uint32_t value, uint32_t source_line) {
    const uint32_t canonical = address & 0x0FFFFFFFu;
    const bool target = canonical == 0x0CDFC458u || canonical == 0x0CDFC459u ||
        (canonical >= 0x0CDFD260u && canonical <= 0x0CDFD2CCu);
    if (target) {
        const uint64_t seq = v174_list_store_sequence.fetch_add(1, std::memory_order_relaxed);
        uint32_t old = 0;
        const bool readable = guest_arena && guest_arena->read_be32(address, old);
        std::fprintf(stderr, "TRACE_V174_LIST_STORE stage=before seq=%llu source_line=%u ea=%08x old=%s%08x new=%08x guest_tid=%u host_tid=%ld lr=%08llx r25=%08x r29=%08x r31=%08x r10=%08x r11=%08x bytes=",
            static_cast<unsigned long long>(seq), source_line, address, readable ? "" : "????????", old, value,
            f1_thread_runtime::GuestThread::current_thread_id(), static_cast<long>(syscall(SYS_gettid)),
            static_cast<unsigned long long>(ctx.lr), ctx.r25.u32, ctx.r29.u32, ctx.r31.u32, ctx.r10.u32, ctx.r11.u32);
        for (uint32_t i=0;i<4;++i) std::fprintf(stderr,"%02x",unsigned(base[address+i]));
        std::fputc('\n',stderr); std::fflush(stderr);
    }
    if (canonical == 0x0CDFC458u || canonical == 0x0CDFC459u)
        f1_v187_emit_overlap("list-store-before",base,address,address,0xFCDFD2BCu);
    PPC_STORE_U32(address, value);
    if (canonical == 0x0CDFC458u || canonical == 0x0CDFC459u)
        f1_v187_emit_overlap("list-store-after",base,address,address,0xFCDFD2BCu);
    if (target) {
        const uint64_t seq = v174_list_store_sequence.fetch_add(1, std::memory_order_relaxed);
        uint32_t now = 0;
        const bool readable = guest_arena && guest_arena->read_be32(address, now);
        std::fprintf(stderr, "TRACE_V174_LIST_STORE stage=after seq=%llu source_line=%u ea=%08x value=%s%08x guest_tid=%u host_tid=%ld lr=%08llx bytes=",
            static_cast<unsigned long long>(seq), source_line, address, readable ? "" : "????????", now,
            f1_thread_runtime::GuestThread::current_thread_id(), static_cast<long>(syscall(SYS_gettid)),
            static_cast<unsigned long long>(ctx.lr));
        for (uint32_t i=0;i<4;++i) std::fprintf(stderr,"%02x",unsigned(base[address+i]));
        std::fputc('\n',stderr); std::fflush(stderr);
    }
}
static runtime_services::Handles diagnostic_handles{0x0ffffffe};
static std::atomic<uint32_t> next_guest_thread_id{2};
static std::unique_ptr<f1_thread_runtime::ThreadServices> thread_services;
static std::unique_ptr<XboxPhysicalMemory> physical_memory;
static GuestVirtualMemory* active_pages4k = nullptr;
static GuestVirtualMemory* active_pages64k = nullptr;
static xenos_vk::XenosGraphicsDevice* graphics_device = nullptr;
static uint32_t active_guest_ring_address = 0;
static uint32_t active_guest_ring_bytes = 0;
static std::mutex graphics_callback_mutex;
static uint32_t graphics_callback_address = 0;
static std::mutex title_termination_mutex;
static std::map<uint32_t, uint32_t> title_termination_callbacks;
static uintptr_t runner_image_base = 0;

static void f1_v187_emit_overlap(const char* phase, uint8_t* base,
                                 uint32_t ea_ppc, uint32_t ea_host,
                                 uint32_t node) {
    constexpr uint32_t window = 0xFCDFC458u;
    if (!guest_arena || !guest_arena->is_accessible(window, 5, PROT_READ)) return;
    uint32_t node_plus8=0, node_plus12=0;
    const bool node8=guest_arena->read_be32(node+8,node_plus8);
    const bool node12=guest_arena->read_be32(node+12,node_plus12);
    const auto page_alloc=physical_memory
        ? physical_memory->allocation_identity(window,5) : std::nullopt;
    const auto node_alloc=physical_memory
        ? physical_memory->allocation_identity(node,16) : std::nullopt;
    std::fprintf(stderr,
        "TRACE_V187_OVERLAP phase=%s ea_ppc=0x%08x ea_host_guest=0x%08x host_address=%p allocation_id=",
        phase,ea_ppc,ea_host,static_cast<void*>(base+ea_host));
    if(page_alloc) std::fprintf(stderr,"%llu allocation_base=0x%08x physical_base=0x%08x allocation_bytes=0x%llx",
        static_cast<unsigned long long>(page_alloc->id),page_alloc->guest_base,
        page_alloc->physical_base,static_cast<unsigned long long>(page_alloc->size));
    else std::fputs("none",stderr);
    std::fprintf(stderr," node=0x%08x node_alloc_id=",node);
    if(node_alloc) std::fprintf(stderr,"%llu node_alloc_base=0x%08x node_physical_base=0x%08x",
        static_cast<unsigned long long>(node_alloc->id),node_alloc->guest_base,node_alloc->physical_base);
    else std::fputs("none",stderr);
    std::fprintf(stderr," node_plus8=%s%08x node_plus12=%s%08x window_start=0x%08x bytes=",
        node8?"":"????????",node_plus8,node12?"":"????????",node_plus12,window);
    for(uint32_t i=0;i<5;++i) std::fprintf(stderr,"%02x",unsigned(base[window+i]));
    std::fputc('\n',stderr); std::fflush(stderr);
}
extern "C" void f1_trace_ring_pop(PPCContext& ctx, uint8_t*) {
    static std::atomic<unsigned> seen{0};
    const uint32_t queue = ctx.r3.u32;
    if ((queue & 0x0FFFFFFFu) != 0x0CDFC76Cu || !guest_arena ||
        queue > GuestArena::guest_size - 0x80 ||
        !guest_arena->is_accessible(queue, 0x80, PROT_READ)) return;
    const unsigned call = seen.fetch_add(1, std::memory_order_relaxed);
    if (call >= 128) return;
    std::fprintf(stderr,
        "TRACE_RING_TARGET call=%u q=0x%08x out=0x%08x lr=0x%08llx active=%u guest_tid=%u host_tid=%ld ctx=%p words:",
        call, queue, ctx.r4.u32, static_cast<unsigned long long>(ctx.lr),
        unsigned(active_context == &ctx), f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)), static_cast<void*>(&ctx));
    for (uint32_t off=0; off<0x80; off+=4) {
        uint32_t word=0;
        if (!guest_arena->read_be32(queue+off, word)) break;
        std::fprintf(stderr, " +%02x=%08x", off, word);
    }
    std::fputc('\n', stderr);
}



extern "C" void f1_trace_list_init_entry(PPCContext& ctx, uint8_t*, uint32_t function) {
    static std::atomic<unsigned> seen{0};
    if (seen.fetch_add(1, std::memory_order_relaxed) >= 64) return;
    std::fprintf(stderr,
        "TRACE_LIST_INIT_ENTRY function=0x%08x caller_lr=0x%08llx r3=%08x r4=%08x r5=%08x r6=%08x r7=%08x r8=%08x r28=%08x r29=%08x r30=%08x r31=%08x guest_tid=%u host_tid=%ld fields=",
        function,static_cast<unsigned long long>(ctx.lr),ctx.r3.u32,ctx.r4.u32,ctx.r5.u32,ctx.r6.u32,ctx.r7.u32,ctx.r8.u32,ctx.r28.u32,ctx.r29.u32,ctx.r30.u32,ctx.r31.u32,
        f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)));
    for (uint32_t offset=0; offset<0x20; offset+=4) {
        uint32_t value=0;
        if (!guest_arena || !guest_arena->read_be32(ctx.r3.u32+offset,value)) { std::fprintf(stderr," +%02x=<unreadable>",offset); break; }
        std::fprintf(stderr," +%02x=%08x",offset,value);
    }
    std::fputc('\n',stderr);
}

extern "C" void f1_trace_guest_store_target(PPCContext& ctx, uint8_t* base, uint32_t address, uint32_t width, uint64_t value, uint32_t site, uint32_t guest_pc) {
    uint32_t watched=0;
    bool watched_target=false;
    const uint32_t canonical=address & 0x0FFFFFFFu;
    const uint32_t watch_count=std::min<uint32_t>(watched_guest_store_count.load(std::memory_order_relaxed), watched_guest_store_addresses.size());
    for(uint32_t i=0;i<watch_count;++i) {
        const uint32_t candidate=watched_guest_store_addresses[i].load(std::memory_order_relaxed);
        if(!candidate) continue;
        const uint32_t watch_canonical=candidate & 0x0FFFFFFFu;
        if(uint64_t(canonical)<uint64_t(watch_canonical)+4 && uint64_t(canonical)+width>watch_canonical) {
            watched=candidate;
            watched_target=true;
            break;
        }
    }
    const bool old_target=canonical==0x0CDFC778u;
    const bool queue_page_target=canonical>=0x0CDFC454u && canonical<0x0CDFC460u;
    const bool list_membership_target=canonical==0x0CDFD2C8u;
    if (list_membership_target) { watched=0xFCDFD2C8u; watched_target=true; }
    if ((!old_target && !watched_target && !queue_page_target) || !guest_arena) return;
    uint32_t old=0, r25_next=0;
    const bool readable=guest_arena->read_be32(address,old);
    const bool source_readable=guest_arena->read_be32(ctx.r25.u32+4,r25_next);
    std::fprintf(stderr,
        "TRACE_TARGET_FIELD_WRITE watched=%u watch_ea=0x%08x site=%u pc=0x%08x ea=0x%08x width=%u old=%s%08x value=0x%016llx lr=0x%08llx r3=%08x r4=%08x r5=%08x r9=%08x r10=%08x r11=%08x r25=%08x r25_plus4=%s%08x r28=%08x r29=%08x r30=%08x r31=%08x guest_tid=%u host_tid=%ld\n",
        unsigned(watched_target),watched,site,guest_pc,address,width,readable?"":"????????",old,static_cast<unsigned long long>(value),
        static_cast<unsigned long long>(ctx.lr),ctx.r3.u32,ctx.r4.u32,ctx.r5.u32,ctx.r9.u32,ctx.r10.u32,ctx.r11.u32,ctx.r25.u32,source_readable?"":"????????",r25_next,ctx.r28.u32,ctx.r29.u32,ctx.r30.u32,ctx.r31.u32,
        f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)));
    if(queue_page_target && guest_arena->is_accessible(address,width,PROT_READ)) {
        std::fprintf(stderr,"TRACE_QUEUE_PAGE_STORE pc=0x%08x ea=0x%08x width=%u value=0x%016llx base_match=%u bytes=",guest_pc,address,width,static_cast<unsigned long long>(value),unsigned(base==guest_arena->base()));
        for(uint32_t i=0;i<width;++i) std::fprintf(stderr,"%02x",unsigned(base[address+i]));
        std::fputc('\n',stderr);
    }
}


extern "C" void f1_trace_ring_store(PPCContext& ctx, uint8_t* base, uint32_t address,
                                      uint64_t value, uint32_t width, uint32_t site, uint32_t guest_pc) {
    if (guest_pc==0x82F88B68u && (address & 0x0FFFFFFFu)==0x0CDFC459u)
        f1_v187_emit_overlap("insert-before-stw",base,address,address,ctx.r3.u32);
    if (!guest_arena || width != 4) return;
    const uint32_t canonical = address & 0x0FFFFFFFu;
    const bool ring_target = canonical >= 0x0CDFC75Cu && canonical < 0x0CDFC79Cu;
    const bool list_link_target = canonical == 0x0CDFD2C8u;
    if ((!ring_target && !list_link_target) || !guest_arena) return;
    uint32_t old = 0;
    const bool readable = guest_arena->read_be32(address, old);
    std::fprintf(stderr,
        "%s site=%u pc=0x%08x ea=0x%08x old=%s%08x new=%08x lr=0x%08llx r3=%08x r4=%08x r9=%08x r10=%08x r11=%08x r30=%08x r31=%08x tid=%u host=%ld\n",
        list_link_target ? "TRACE_LIST_LINK_STORE" : "TRACE_RING_STORE",
        site, guest_pc, address, readable ? "" : "????????", old, uint32_t(value),
        static_cast<unsigned long long>(ctx.lr), ctx.r3.u32, ctx.r4.u32, ctx.r9.u32,
        ctx.r10.u32, ctx.r11.u32, ctx.r30.u32, ctx.r31.u32,
        f1_thread_runtime::GuestThread::current_thread_id(), static_cast<long>(syscall(SYS_gettid)));
}

extern "C" void f1_trace_unmapped_guest_access(PPCContext& ctx, uint8_t*,
                                                  uint32_t stage, uint32_t address,
                                                  uint32_t width, uint32_t write_access) {
    if (!guest_arena || guest_arena->is_accessible(address, width,
            write_access ? PROT_WRITE : PROT_READ)) return;
    std::fprintf(stderr,
        "TRACE_UNMAPPED_GUEST_ACCESS stage=%u kind=%s ea=0x%08x width=%u lr=0x%08llx r3=%08x r4=%08x r9=%08x r10=%08x r11=%08x r26=%08x r31=%08x\n",
        stage, write_access ? "store" : "load", address, width,
        static_cast<unsigned long long>(ctx.lr), ctx.r3.u32, ctx.r4.u32,
        ctx.r9.u32, ctx.r10.u32, ctx.r11.u32, ctx.r26.u32, ctx.r31.u32);
}

extern "C" void f1_trace_sub_83005b28_entry(PPCContext& ctx, uint8_t*) {
    static std::atomic<unsigned> seen{0};
    const uint32_t watched=ctx.r4.u32+8;
    const uint32_t watch_index=watched_guest_store_count.fetch_add(1,std::memory_order_relaxed);
    if(watch_index<watched_guest_store_addresses.size())
        watched_guest_store_addresses[watch_index].store(watched,std::memory_order_relaxed);
    if (seen.fetch_add(1,std::memory_order_relaxed)>=128) return;
    std::fprintf(stderr,
        "TRACE_SUB_83005B28_ENTRY caller_lr=0x%08llx r3=0x%08x r4=0x%08x r5=0x%08x watch_ea=0x%08x guest_tid=%u host_tid=%ld fields=",
        static_cast<unsigned long long>(ctx.lr),ctx.r3.u32,ctx.r4.u32,ctx.r5.u32,watched,
        f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)));
    for(uint32_t off=0;off<48;off+=4) {
        uint32_t value=0;
        if(!guest_arena || !guest_arena->read_be32(ctx.r5.u32+off,value)) {
            std::fprintf(stderr," +%02x=<unreadable>",off); break;
        }
        std::fprintf(stderr," +%02x=%08x",off,value);
    }
    std::fputs(" r4_fields=",stderr);
    for(uint32_t off=0;off<48;off+=4) {
        uint32_t value=0;
        if(!guest_arena || !guest_arena->read_be32(ctx.r4.u32+off,value)) {
            std::fprintf(stderr," +%02x=<unreadable>",off); break;
        }
        std::fprintf(stderr," +%02x=%08x",off,value);
    }
    std::fputc('\n',stderr);
}

extern "C" void f1_trace_list_pointer_load(PPCContext& ctx, uint8_t*, uint32_t stage) {
    if (!guest_arena || stage < 1 || stage > 3) return;
    const uint32_t tid = f1_thread_runtime::GuestThread::current_thread_id();
    uint32_t raw_value = 0;
    const bool raw_read = guest_arena->read_be32(ctx.r11.u32, raw_value);
    std::fprintf(stderr,
        "TRACE_LIST_POINTER_LOAD stage=%u tid=%u host_tid=%ld lr=0x%08llx r31=0x%08x r11=0x%08x r10=0x%08x raw_at_r11=%s%08x",
        stage, tid, static_cast<long>(syscall(SYS_gettid)),
        static_cast<unsigned long long>(ctx.lr), ctx.r31.u32, ctx.r11.u32, ctx.r10.u32,
        raw_read ? "" : "????????", raw_value);
    if (guest_arena->is_accessible(ctx.r11.u32, 4, PROT_READ)) {
        std::fputs(" bytes=", stderr);
        for (uint32_t i = 0; i < 4; ++i)
            std::fprintf(stderr, "%02x", unsigned(guest_arena->base()[ctx.r11.u32 + i]));
    }
    std::fputc('\n', stderr);
}

extern "C" void f1_trace_list_call_args(PPCContext& ctx, uint8_t*, uint32_t site) {
    if (!guest_arena || (site != 0x82FE9030u && site != 0x82FE9050u)) return;
    auto word=[](uint32_t address, uint32_t& value) { return guest_arena->read_be32(address,value); };
    std::fprintf(stderr,"TRACE_LIST_CALL_ARGS guest_tid=%u host_tid=%ld site=0x%08x r3=%08x r4=%08x r5=%08x r6=%08x r7=%08x r8=%08x r9=%08x r24=%08x r23=%08x r30=%08x r31=%08x lr=0x%08llx sp=%08x",
        f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)),site,ctx.r3.u32,ctx.r4.u32,ctx.r5.u32,ctx.r6.u32,ctx.r7.u32,ctx.r8.u32,ctx.r9.u32,ctx.r24.u32,ctx.r23.u32,ctx.r30.u32,ctx.r31.u32,
        static_cast<unsigned long long>(ctx.lr),ctx.r1.u32);
    for (uint32_t off : {80u,84u,88u,92u,96u,100u}) { uint32_t value=0; if(word(ctx.r1.u32+off,value)) std::fprintf(stderr," stack+%02x=%08x",off,value); else std::fprintf(stderr," stack+%02x=?",off); }
    for (uint32_t object : {ctx.r5.u32,ctx.r7.u32,ctx.r24.u32,ctx.r23.u32}) {
        std::fprintf(stderr," obj@%08x",object);
        for(uint32_t off : {0u,4u,8u,12u,16u,20u}) { uint32_t value=0; if(word(object+off,value)) std::fprintf(stderr," +%02x=%08x",off,value); else std::fprintf(stderr," +%02x=?",off); }
    }
    std::fputc('\n',stderr);
}

extern "C" void f1_arm_list_pointer_page_watch(PPCContext& ctx, uint8_t* base, uint32_t address, uint32_t value, uint32_t guest_pc) {
    if (!guest_arena || (address & 0x0FFFFFFFu) != 0x0CDFC458u || value != 0xFCDFC455u) return;
    if (list_hw_watch_fd.load(std::memory_order_acquire) >= 0) return;
    perf_event_attr attr{};
    attr.type=PERF_TYPE_BREAKPOINT;
    attr.size=sizeof(attr);
    attr.bp_type=HW_BREAKPOINT_W;
    attr.bp_addr=reinterpret_cast<uintptr_t>(base+(address & ~uint32_t(3)));
    attr.bp_len=HW_BREAKPOINT_LEN_4;
    attr.sample_period=1;
    attr.disabled=1;
    attr.exclude_kernel=1;
    attr.exclude_hv=1;
    const pid_t tid=static_cast<pid_t>(syscall(SYS_gettid));
    const int fd=static_cast<int>(syscall(SYS_perf_event_open,&attr,tid,-1,-1,PERF_FLAG_FD_CLOEXEC));
    if(fd<0) {
        std::fprintf(stderr,"TRACE_LIST_HW_WATCH_ARM_FAILED pc=0x%08x ea=0x%08x errno=%d tid=%u host_tid=%ld\n",guest_pc,address,errno,f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(tid));
        return;
    }
    f_owner_ex owner{}; owner.type=F_OWNER_TID; owner.pid=tid;
    bool ok=fcntl(fd,F_SETOWN_EX,&owner)==0 && fcntl(fd,F_SETSIG,SIGTRAP)==0 &&
        fcntl(fd,F_SETFL,O_ASYNC|O_NONBLOCK)==0 && ioctl(fd,PERF_EVENT_IOC_RESET,0)==0 &&
        ioctl(fd,PERF_EVENT_IOC_ENABLE,0)==0;
    if(!ok) {
        const int err=errno; close(fd);
        std::fprintf(stderr,"TRACE_LIST_HW_WATCH_ARM_FAILED pc=0x%08x ea=0x%08x errno=%d stage=fcntl-ioctl tid=%u host_tid=%ld\n",guest_pc,address,err,f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(tid));
        return;
    }
    list_hw_watch_fd.store(fd,std::memory_order_release);
    uint32_t raw=0; guest_arena->read_be32(address,raw);
    std::fprintf(stderr,"TRACE_LIST_HW_WATCH_ARM pc=0x%08x ea=0x%08x host_ea=%p width=4 access=write initial=0x%08x tid=%u host_tid=%ld fd=%d\n",
        guest_pc,address,static_cast<void*>(base+address),raw,f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(tid),fd);
    (void)ctx;
}

extern "C" void f1_rearm_list_pointer_page_watch(PPCContext&, uint8_t*, uint32_t) {}

extern "C" void f1_trace_list_function_store(PPCContext& ctx, uint8_t* base, uint32_t site, uint32_t address, uint32_t width, uint64_t value, uint32_t guest_pc, uint32_t after) {
    const uint32_t canonical=address & 0x0FFFFFFFu;
    const bool target=(canonical>=0x0CDFC454u && canonical<0x0CDFC461u) || (canonical>=0x0CDFD274u && canonical<0x0CDFD2CCu);
    if (!guest_arena || !target) return;
    if ((guest_pc==0x8300C388u || guest_pc==0x8300C398u) &&
        canonical>=0x0CDFC454u && canonical<0x0CDFC460u) {
        const char* phase = guest_pc==0x8300C388u
            ? (after ? "transfer-8300c388-after" : "transfer-8300c388-before")
            : (after ? "transfer-8300c398-after" : "transfer-8300c398-before");
        f1_v187_emit_overlap(phase,base,address,address,0xFCDFD2BCu);
        std::fprintf(stderr,
            "TRACE_V187_TRANSFER_STORE phase=%s site=%u pc=0x%08x ea_ppc=0x%08x width=%u value=0x%08llx r3=%08x r4=%08x r9=%08x r10=%08x r11=%08x r25=%08x r29=%08x r30=%08x r31=%08x\n",
            after ? "after" : "before",site,guest_pc,address,width,
            static_cast<unsigned long long>(value),ctx.r3.u32,ctx.r4.u32,ctx.r9.u32,
            ctx.r10.u32,ctx.r11.u32,ctx.r25.u32,ctx.r29.u32,ctx.r30.u32,ctx.r31.u32);
    }
    uint32_t aligned_value=0;
    guest_arena->read_be32(address & ~uint32_t(3), aligned_value);
    std::fprintf(stderr,"TRACE_LIST_FUNCTION_STORE site=%u stage=%s pc=0x%08x ea=0x%08x aligned_ea=0x%08x aligned_value=%08x width=%u value=0x%016llx tid=%u host_tid=%ld r3=%08x r4=%08x r5=%08x r10=%08x r11=%08x r25=%08x r29=%08x r30=%08x r31=%08x bytes=",
        site,after?"after":"before",guest_pc,address,address & ~uint32_t(3),aligned_value,width,static_cast<unsigned long long>(value),f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)),ctx.r3.u32,ctx.r4.u32,ctx.r5.u32,ctx.r10.u32,ctx.r11.u32,ctx.r25.u32,ctx.r29.u32,ctx.r30.u32,ctx.r31.u32);
    if(guest_arena->is_accessible(address,width,PROT_READ)) for(uint32_t i=0;i<width;i++) std::fprintf(stderr,"%02x",unsigned(base[address+i])); else std::fputs("<unreadable>",stderr);
    std::fputc('\n',stderr);
    if(guest_pc==0x8300C398u && (address & 0x0FFFFFFFu)==0x0CDFC458u)
        f1_v187_emit_overlap(after ? "drain-after" : "drain-before",base,address,address,0xFCDFD2BCu);
    if(after && guest_pc==0x8300C398u && (address & 0x0FFFFFFFu)==0x0CDFC458u && uint32_t(value)==0xFCDFC455u)
        f1_arm_list_pointer_page_watch(ctx,base,address,uint32_t(value),guest_pc);
}

extern "C" void f1_trace_list_function_load(PPCContext& ctx, uint8_t* base, uint32_t site, uint32_t address, uint32_t value, uint32_t guest_pc) {
    const uint32_t canonical=address & 0x0FFFFFFFu;
    const bool target=(canonical>=0x0CDFC454u && canonical<0x0CDFC461u) || (canonical>=0x0CDFD274u && canonical<0x0CDFD2CCu);
    if (!guest_arena || !target) return;
    const uint32_t aligned=address & ~uint32_t(3);
    uint32_t aligned_value=0;
    for(uint32_t i=0;i<4;i++) aligned_value=(aligned_value<<8)|uint32_t(base[aligned+i]);
    std::fprintf(stderr,"TRACE_LIST_FUNCTION_LOAD site=%u pc=0x%08x ea=0x%08x value=0x%08x aligned_ea=0x%08x aligned_value=0x%08x tid=%u host_tid=%ld bytes=",site,guest_pc,address,value,aligned,aligned_value,f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)));
    if(guest_arena->is_accessible(address,4,PROT_READ)) for(uint32_t i=0;i<4;i++) std::fprintf(stderr,"%02x",unsigned(base[address+i])); else std::fputs("<unreadable>",stderr);
    std::fputc('\n',stderr);
}

extern "C" void f1_trace_list_insert_store(PPCContext& ctx, uint8_t* base,
                                               uint32_t phase, uint32_t address,
                                               uint32_t value) {
    const uint32_t canonical = address & 0x0FFFFFFFu;
    const bool queue_link = canonical >= 0x0CDFC454u && canonical < 0x0CDFC460u;
    const bool watched_node_link = canonical == 0x0CDFD2C8u;
    if (!guest_arena || (!queue_link && !watched_node_link)) return;
    std::fprintf(stderr,
        "TRACE_LIST_INSERT_STORE phase=%u tid=%u host_tid=%ld ea=0x%08x value=0x%08x lr=0x%08llx r3=0x%08x r4=0x%08x r31=0x%08x r11=0x%08x bytes=",
        phase, f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)), address, value,
        static_cast<unsigned long long>(ctx.lr), ctx.r3.u32, ctx.r4.u32,
        ctx.r31.u32, ctx.r11.u32);
    if (guest_arena->is_accessible(address, 4, PROT_READ)) {
        for (uint32_t i = 0; i < 4; ++i)
            std::fprintf(stderr, "%02x", unsigned(base[address + i]));
    } else std::fputs("<unreadable>", stderr);
    std::fputc('\n', stderr);
}

extern "C" void f1_trace_list_handler_entry(PPCContext& ctx, uint8_t* base) {
    static std::atomic<unsigned> seen{0};
    if(!guest_arena) return;
    uint32_t object_link=0, object_flags=0;
    const bool link_readable=guest_arena->read_be32(ctx.r5.u32+12,object_link);
    const bool flags_readable=guest_arena->read_be32(ctx.r5.u32,object_flags);
    const bool sentinel_link=(link_readable && ((object_link & 0x0FFFFFFFu)==0x0CDFC455u)) ||
        ((ctx.r7.u32 & 0x0FFFFFFFu)==0x0CDFC455u);
    if(!sentinel_link) return;
    const unsigned call=seen.fetch_add(1,std::memory_order_relaxed);
    const uint64_t head_ea64=uint64_t(object_link)+4;
    const uint32_t head_ea=uint32_t(head_ea64);
    std::fprintf(stderr,
        "TRACE_LIST_SENTINEL_ENTRY call=%u guest_tid=%u host_tid=%ld lr=0x%08llx r3=%08x r4=%08x r5=%08x r6=%08x r7=%08x r8=%08x r9=%08x object_flags=%s%08x object_link=%s%08x first_ea=0x%08x base=%p arena=%p base_match=%u",
        call,f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)),static_cast<unsigned long long>(ctx.lr),ctx.r3.u32,ctx.r4.u32,ctx.r5.u32,ctx.r6.u32,ctx.r7.u32,ctx.r8.u32,ctx.r9.u32,
        flags_readable?"":"????????",object_flags,link_readable?"":"????????",object_link,head_ea,
        static_cast<void*>(base),static_cast<void*>(guest_arena->base()),unsigned(base==guest_arena->base()));
    if(head_ea64<=UINT32_MAX && guest_arena->is_accessible(head_ea,4,PROT_READ)) {
        const uint32_t aligned_ea=head_ea & ~uint32_t(3);
        const uint32_t aligned_value=PPC_LOAD_U32(aligned_ea);
        const uint32_t raw_be=(uint32_t(base[head_ea])<<24)|(uint32_t(base[head_ea+1])<<16)|(uint32_t(base[head_ea+2])<<8)|uint32_t(base[head_ea+3]);
        std::fprintf(stderr," first_load=%08x raw_be=%08x aligned_ea=0x%08x aligned_value=%08x bytes=",PPC_LOAD_U32(head_ea),raw_be,aligned_ea,aligned_value);
        for(uint32_t i=0;i<4;++i) std::fprintf(stderr,"%02x",unsigned(base[head_ea+i]));
    } else std::fputs(" first_load=<unreadable>",stderr);
    const uint32_t q_addr=ctx.r7.u32 & ~uint32_t(3);
    std::fprintf(stderr," r7_aligned=0x%08x words=",q_addr);
    for(uint32_t off=0;off<16;off+=4) {
        uint32_t qword=0;
        if(guest_arena->read_be32(q_addr+off,qword)) std::fprintf(stderr,"%s%08x",off?",":"",qword);
        else { std::fputs("<unreadable>",stderr); break; }
    }
    std::fputs(" object_fields=",stderr);
    for(uint32_t off=0;off<0x18;off+=4) {
        uint32_t value=0;
        if(guest_arena->read_be32(ctx.r5.u32+off,value)) std::fprintf(stderr," +%02x=%08x",off,value);
        else { std::fprintf(stderr," +%02x=<unreadable>",off); break; }
    }
    std::fputc('\n',stderr);
}

extern "C" void f1_trace_queue_helper_entry(PPCContext& ctx, uint8_t*) {
    static std::atomic<unsigned> seen{0};
    if (!(ctx.r5.u32 & 1u) || seen.fetch_add(1, std::memory_order_relaxed) >= 64) return;
    std::fprintf(stderr,
        "TRACE_QUEUE_HELPER_ENTRY caller_lr=0x%08llx r3=0x%08x r4=0x%08x r5=0x%08x guest_tid=%u host_tid=%ld\n",
        static_cast<unsigned long long>(ctx.lr), ctx.r3.u32, ctx.r4.u32, ctx.r5.u32,
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)));
}

extern "C" void f1_trace_marked_link_step(PPCContext& ctx, uint8_t* base, uint32_t stage) {
    const uint32_t link = ctx.r30.u32;
    const uint32_t ea = link + 4;
    const uint32_t canonical = link & 0x0FFFFFFFu;
    if ((canonical != 0x0CDFC76Du && canonical != 0x0CDFC455u) || !guest_arena ||
        !guest_arena->is_accessible(ea, 4, PROT_READ)) return;
    const uint32_t start = ea & ~uint32_t(3);
    const auto physical = physical_memory ? physical_memory->physical_address(ea, 4) : std::nullopt;
    const auto allocation = physical_memory ? physical_memory->allocation_identity(ea, 4) : std::nullopt;
    std::fprintf(stderr,
        "TRACE_V188_MARKED_LINK stage=%u link=0x%08x ea_ppc=0x%08x ea_host_guest=0x%08x host_address=%p physical=",
        stage, link, ea, ea, static_cast<void*>(base + ea));
    if (physical) std::fprintf(stderr, "0x%08x", *physical); else std::fputs("none", stderr);
    std::fputs(" allocation_id=", stderr);
    if (allocation) std::fprintf(stderr, "%llu allocation_guest_base=0x%08x allocation_physical_base=0x%08x allocation_size=0x%llx",
        static_cast<unsigned long long>(allocation->id), allocation->guest_base, allocation->physical_base,
        static_cast<unsigned long long>(allocation->size));
    else std::fputs("none", stderr);
    std::fprintf(stderr,
        " aligned_ea=0x%08x r3=0x%08x r4=0x%08x r11=0x%08x lr=0x%08llx guest_tid=%u host_tid=%ld bytes=",
        ea & ~uint32_t(3), ctx.r3.u32, ctx.r4.u32, ctx.r11.u32,
        static_cast<unsigned long long>(ctx.lr),
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)));
    for (uint32_t i = 0; i < 12; ++i) {
        const uint32_t address = start + i;
        if (!guest_arena->is_accessible(address, 1, PROT_READ)) break;
        std::fprintf(stderr, "%02x", guest_arena->base()[address]);
    }
    std::fputc('\n', stderr);
    if (canonical == 0x0CDFC455u)
        f1_v187_emit_overlap(stage == 1 ? "insert-after-lwz" : "insert-after-stw", base, ea, ea, ctx.r3.u32);
}

extern "C" void f1_trace_queue_store_small(PPCContext& ctx, uint8_t*, uint32_t address,
                                               uint32_t value, uint32_t width) {
    uint32_t old_value = 0;
    if (guest_arena) {
        if (width == 1) {
            uint8_t byte = 0;
            if (guest_arena->is_accessible(address, 1, PROT_READ)) {
                byte = guest_arena->base()[address];
                old_value = byte;
            }
        } else if (width == 2) {
            uint32_t word = 0;
            if (guest_arena->read_be32(address & ~uint32_t(3), word))
                old_value = (address & 2u) ? word & 0xffffu : word >> 16;
        }
    }
    const uintptr_t host_pc = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
    std::fprintf(stderr,
        "TRACE_QUEUE_STORE_SMALL guest=0x%08x width=%u old=0x%x new=0x%x lr=0x%08llx regs-r3=%08x-r4=%08x-r9=%08x-r10=%08x-r11=%08x-r14=%08x-r26=%08x-r31=%08x host_offset=0x%llx\n",
        address, width, old_value, value, static_cast<unsigned long long>(ctx.lr),
        ctx.r3.u32, ctx.r4.u32, ctx.r9.u32, ctx.r10.u32, ctx.r11.u32, ctx.r14.u32,
        ctx.r26.u32, ctx.r31.u32,
        static_cast<unsigned long long>(host_pc >= runner_image_base ?
            host_pc - runner_image_base : 0));
}

extern "C" void f1_trace_queue_store64(PPCContext& ctx, uint8_t*, uint32_t address,
                                        uint64_t value) {
    uint32_t high = 0, low = 0;
    const bool readable = guest_arena && guest_arena->read_be32(address, high) &&
        guest_arena->read_be32(address + 4, low);
    const uintptr_t host_pc = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
    std::fprintf(stderr,
        "TRACE_QUEUE_STORE64 guest=0x%08x old=%08x%08x new=0x%016llx lr=0x%08llx "
        "regs-r3=%08x-r4=%08x-r9=%08x-r10=%08x-r11=%08x-r14=%08x-r26=%08x-r31=%08x host_offset=0x%llx\n",
        address, readable ? high : 0, readable ? low : 0,
        static_cast<unsigned long long>(value), static_cast<unsigned long long>(ctx.lr),
        ctx.r3.u32, ctx.r4.u32, ctx.r9.u32, ctx.r10.u32, ctx.r11.u32, ctx.r14.u32,
        ctx.r26.u32, ctx.r31.u32,
        static_cast<unsigned long long>(host_pc >= runner_image_base ?
            host_pc - runner_image_base : 0));
}

extern "C" void f1_trace_queue_store(PPCContext& ctx, uint8_t*, uint32_t address,
                                      uint32_t value) {
    uint32_t old_value = 0;
    const bool readable = guest_arena && guest_arena->read_be32(address, old_value);
    const uintptr_t host_pc = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
    static std::atomic<unsigned> seen{0};
    if (seen.fetch_add(1, std::memory_order_relaxed) >= 512u) return;
    std::fprintf(stderr,
        "TRACE_QUEUE_STORE guest=0x%08x old=0x%08x new=0x%08x lr=0x%08llx guest_tid=%u host_tid=%ld regs-r3=%08x-r4=%08x-r9=%08x-r10=%08x-r11=%08x-r14=%08x-r26=%08x-r31=%08x host_offset=0x%llx\n",
        address, readable ? old_value : 0, value,
        static_cast<unsigned long long>(ctx.lr),
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)), ctx.r3.u32, ctx.r4.u32, ctx.r9.u32,
        ctx.r10.u32, ctx.r11.u32, ctx.r14.u32, ctx.r26.u32, ctx.r31.u32,
        static_cast<unsigned long long>(host_pc >= runner_image_base ?
            host_pc - runner_image_base : 0));
}

extern "C" void f1_trace_queue_insert(PPCContext& ctx, uint8_t*) {
    static std::atomic<unsigned> seen{0};
    if ((ctx.r5.u32 & 0x0FFFFFFFu) != 0x0CDFC76Du || !guest_arena ||
        seen.fetch_add(1, std::memory_order_relaxed) >= 8u) return;
    std::fprintf(stderr,
        "TRACE_QUEUE_INSERT owner=0x%08x item=0x%08x link=0x%08x r28=0x%08x r29=0x%08x lr=0x%08llx guest_tid=%u host_tid=%ld\n",
        ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, ctx.r28.u32, ctx.r29.u32,
        static_cast<unsigned long long>(ctx.lr),
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)));
    for (const auto [name, address] : std::array<std::pair<const char*, uint32_t>, 3>{{
            {"owner", ctx.r3.u32}, {"item", ctx.r29.u32},
            {"link-aligned", ctx.r5.u32 & ~uint32_t(3)}}}) {
        std::fprintf(stderr, "TRACE_QUEUE_FIELDS %s=0x%08x", name, address);
        for (uint32_t offset = 0; offset < 0x30; offset += 4) {
            uint32_t word = 0;
            if (!guest_arena->read_be32(address + offset, word)) break;
            std::fprintf(stderr, " +%02x=%08x", offset, word);
        }
        std::fputc('\n', stderr);
    }
}

extern "C" void f1_trace_q_list_store(PPCContext& ctx, uint8_t* base, uint32_t address,
                                      uint64_t value, uint32_t site, uint32_t width,
                                      uint32_t guest_pc) {
    if (!guest_arena || (width != 4 && width != 8)) return;
    uint32_t q = 0;
    if (!guest_arena->read_be32(ctx.r1.u32 + 440, q) || (q & 3u) ||
        !guest_arena->is_accessible(q, 16, PROT_READ)) return;
    const uint64_t end = uint64_t(address) + width;
    if (address >= q + 8 || end <= q) return;
    if ((q & 0x0FFFFFFFu) == 0x0CDFC454u && address == q + 4 && site == 6)
        f1_arm_list_pointer_page_watch(ctx, base, q + 5, 0, guest_pc);
    uint32_t raw_head=0, aligned_head=0;
    const uint32_t head_ea=q+5;
    if (guest_arena->is_accessible(head_ea,4,PROT_READ)) {
        for(uint32_t i=0;i<4;i++) raw_head=(raw_head<<8)|uint32_t(base[head_ea+i]);
        const uint32_t aligned=head_ea&~uint32_t(3);
        for(uint32_t i=0;i<4;i++) aligned_head=(aligned_head<<8)|uint32_t(base[aligned+i]);
    }
    uint32_t head0=0, head1=0, link0=0, link1=0;
    const bool readable = guest_arena->read_be32(q, head0) &&
        guest_arena->read_be32(q + 4, head1) &&
        guest_arena->read_be32(q + 8, link0) &&
        guest_arena->read_be32(q + 12, link1);
    static std::atomic<unsigned> seen{0};
    if (seen.fetch_add(1, std::memory_order_relaxed) >= 256u) return;
    std::fprintf(stderr,
        "TRACE_Q_LIST_STORE stage=%s site=%u pc=0x%08x q=0x%08x ea=0x%08x width=%u value=0x%016llx "
        "old_heads=%08x,%08x links=%08x,%08x raw_at_q_plus5=%08x aligned_at_q_plus4=%08x lr=0x%08llx guest_tid=%u host_tid=%ld\n",
        (site & 0x8000u) ? "after" : "before", (site & 0x7FFFu), guest_pc, q, address, width, static_cast<unsigned long long>(value),
        readable ? head0 : 0, readable ? head1 : 0,
        readable ? link0 : 0, readable ? link1 : 0, raw_head, aligned_head,
        static_cast<unsigned long long>(ctx.lr),
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)));
}

extern "C" void f1_trace_guest_queue(PPCContext& ctx, uint8_t*, uint32_t stage) {
    static std::array<std::atomic<unsigned>, 3> seen{};
    if (stage >= seen.size() || seen[stage].fetch_add(1, std::memory_order_relaxed) >= 32u)
        return;
    const uint32_t address = ctx.r3.u32;
    const auto physical = physical_memory
        ? physical_memory->physical_address(address, 64) : std::nullopt;
    const bool accessible = guest_arena && address <= GuestArena::guest_size - 64 &&
        guest_arena->is_accessible(address, 64, PROT_READ);
    std::fprintf(stderr,
        "TRACE_QUEUE stage=%u count=%u lr=0x%08llx guest=0x%08x aligned4=%u accessible64=%u physical=",
        stage, seen[stage].load(std::memory_order_relaxed),
        static_cast<unsigned long long>(ctx.lr), address, unsigned((address & 3u) == 0),
        unsigned(accessible));
    if (physical) std::fprintf(stderr, "0x%08x", *physical);
    else std::fprintf(stderr, "none");
    if (accessible) {
        std::fputs(" words:", stderr);
        for (uint32_t offset = 0; offset < 64; offset += 4) {
            uint32_t value = 0;
            if (guest_arena->read_be32(address + offset, value))
                std::fprintf(stderr, " +%02x=%08x", offset, value);
            else std::fprintf(stderr, " +%02x=?", offset);
        }
    }
    std::fputc('\n', stderr);

}

static void fault(int signal, siginfo_t* info, void* raw_context) {
    char message[] = "guest fault signal=00 host-address=0x0000000000000000\n";
    const char hex[] = "0123456789abcdef";
    message[19] = char('0' + signal / 10);
    message[20] = char('0' + signal % 10);
    auto address = reinterpret_cast<uintptr_t>(info->si_addr);
    for (size_t i = 0; i < 16; ++i) {
        message[sizeof(message) - 3 - i] = hex[address & 15];
        address >>= 4;
    }
    (void)write(STDERR_FILENO, message, sizeof(message) - 1);
    uintptr_t host_pc = 0;
    if (raw_context)
        host_pc = reinterpret_cast<ucontext_t*>(raw_context)->uc_mcontext.pc;
    const uintptr_t fault_host = reinterpret_cast<uintptr_t>(info->si_addr);
    const int perf_fd=list_hw_watch_fd.load(std::memory_order_acquire);
    if(signal==SIGTRAP && perf_fd>=0 &&
        (info->si_fd==perf_fd || info->si_code==TRAP_HWBKPT || info->si_code==TRAP_PERF)) {
        list_hw_watch_fd.store(-1,std::memory_order_release);
        (void)ioctl(perf_fd,PERF_EVENT_IOC_DISABLE,0); (void)close(perf_fd);
        std::fprintf(stderr,"TRACE_LIST_HW_WATCH_HIT code=%d si_fd=%d host_pc=0x%016llx image_offset=0x%016llx host_addr=0x%016llx guest_ea=0xfcdfc458 tid=%u host_tid=%ld\n",
            info->si_code,info->si_fd,static_cast<unsigned long long>(host_pc),
            static_cast<unsigned long long>(host_pc>=runner_image_base?host_pc-runner_image_base:0),
            static_cast<unsigned long long>(fault_host),f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)));
        if(active_context) {
            uint32_t saved_caller=0;
            const uint32_t caller_slot=active_context->r1.u32+104;
            const bool caller_read=guest_arena && guest_arena->read_be32(caller_slot,saved_caller);
            std::fprintf(stderr,"TRACE_LIST_HW_WATCH_CONTEXT lr=0x%08llx r1=%08x r3=%08x r4=%08x r5=%08x r6=%08x r7=%08x r8=%08x r9=%08x r10=%08x r11=%08x r12=%08x r25=%08x r28=%08x r29=%08x r30=%08x r31=%08x saved_caller=%s%08x caller_slot=%08x\n",
                static_cast<unsigned long long>(active_context->lr),active_context->r1.u32,active_context->r3.u32,active_context->r4.u32,active_context->r5.u32,active_context->r6.u32,active_context->r7.u32,active_context->r8.u32,active_context->r9.u32,active_context->r10.u32,active_context->r11.u32,active_context->r12.u32,active_context->r25.u32,active_context->r28.u32,active_context->r29.u32,active_context->r30.u32,active_context->r31.u32,caller_read?"":"????????",saved_caller,caller_slot);
            if(caller_read && saved_caller==0x82F6A474u) {
                const uint32_t owner=active_context->r31.u32-972;
                std::fprintf(stderr,"TRACE_LIST_CLEANUP_OWNER owner=%08x cleanup=%08x block=%08x zero_start=%08x zero_length=%08x list_head=%08x words=",owner,active_context->r31.u32,active_context->r30.u32,active_context->r3.u32,active_context->r5.u32,0xFCDFC458u);
                for(uint32_t off=0;off<=0x60;off+=4) { uint32_t v=0; if(guest_arena->read_be32(owner+off,v)) std::fprintf(stderr," +%03x=%08x",off,v); else std::fprintf(stderr," +%03x=?",off); }
                for(uint32_t off=0x3C0;off<=0x3E8;off+=4) { uint32_t v=0; if(guest_arena->read_be32(owner+off,v)) std::fprintf(stderr," +%03x=%08x",off,v); else std::fprintf(stderr," +%03x=?",off); }
                std::fputc('\n',stderr);
                std::fprintf(stderr,"TRACE_LIST_CLEANUP_BLOCK block=%08x words=",active_context->r30.u32);
                for(uint32_t off=0x440;off<=0x480;off+=4) { uint32_t v=0; if(guest_arena->read_be32(active_context->r30.u32+off,v)) std::fprintf(stderr," +%03x=%08x",off,v); else std::fprintf(stderr," +%03x=?",off); }
                std::fputc('\n',stderr);
                const uint32_t parent_sp=active_context->r1.u32+112;
                uint32_t parent_backchain=0, outer_caller=0;
                const bool backchain_read=guest_arena->read_be32(parent_sp,parent_backchain);
                const bool outer_read=guest_arena->read_be32(parent_sp+248,outer_caller);
                uint32_t higher_caller=0;
                const bool higher_read=backchain_read && guest_arena->read_be32(parent_backchain+152,higher_caller);
                std::fprintf(stderr,"TRACE_LIST_CLEANUP_CALLCHAIN parent_sp=%08x backchain=%s%08x saved_lr=%s%08x lr_slot=%08x higher_saved_lr=%s%08x higher_lr_slot=%08x\n",parent_sp,backchain_read?"":"????????",parent_backchain,outer_read?"":"????????",outer_caller,parent_sp+248,higher_read?"":"????????",higher_caller,parent_backchain+152);
                std::fprintf(stderr,"TRACE_LIST_CLEANUP_NODE node=fcdfd274 words=");
                for(uint32_t off=0;off<=0x20;off+=4) { uint32_t v=0; if(guest_arena->read_be32(0xFCDFD274u+off,v)) std::fprintf(stderr," +%02x=%08x",off,v); else std::fprintf(stderr," +%02x=?",off); }
                std::fputc('\n',stderr);
                std::fprintf(stderr,"TRACE_LIST_CLEANUP_STALE_NODE node=fcdfd2bc words=");
                for(uint32_t off=0;off<=0x20;off+=4) { uint32_t v=0; if(guest_arena->read_be32(0xFCDFD2BCu+off,v)) std::fprintf(stderr," +%02x=%08x",off,v); else std::fprintf(stderr," +%02x=?",off); }
                std::fputc('\n',stderr);
            }
        }
        return;
    }
    const uintptr_t watched_page = list_watch_host_page.load(std::memory_order_relaxed);
    if (signal == SIGSEGV && list_watch_armed.load(std::memory_order_acquire) && watched_page &&
        (fault_host & ~uintptr_t(0xfff)) == watched_page) {
        list_watch_armed.store(0, std::memory_order_release);
        const long rc = syscall(SYS_mprotect, watched_page, 0x1000, PROT_READ | PROT_WRITE);
        std::fprintf(stderr, "TRACE_LIST_PAGE_WATCH_HIT host_pc=0x%016llx image_offset=0x%016llx host_fault=0x%016llx guest_ea=0x%08x tid=%u host_tid=%ld mprotect_rc=%ld\n",
            static_cast<unsigned long long>(host_pc),
            static_cast<unsigned long long>(host_pc >= runner_image_base ? host_pc-runner_image_base : 0),
            static_cast<unsigned long long>(fault_host),
            guest_arena ? uint32_t(fault_host-reinterpret_cast<uintptr_t>(guest_arena->base())) : 0,
            f1_thread_runtime::GuestThread::current_thread_id(), static_cast<long>(syscall(SYS_gettid)), rc);
        if (active_context) std::fprintf(stderr, "TRACE_LIST_PAGE_WATCH_CONTEXT lr=0x%08llx r1=%08x r3=%08x r4=%08x r10=%08x r11=%08x r25=%08x r28=%08x r29=%08x r30=%08x r31=%08x\n",
            static_cast<unsigned long long>(active_context->lr), active_context->r1.u32, active_context->r3.u32,
            active_context->r4.u32, active_context->r10.u32, active_context->r11.u32, active_context->r25.u32,
            active_context->r28.u32, active_context->r29.u32, active_context->r30.u32, active_context->r31.u32);
        return;
    }
    std::fprintf(stderr, "host fault pc=0x%016llx image_offset=0x%016llx\n",
        static_cast<unsigned long long>(host_pc),
        static_cast<unsigned long long>(host_pc >= runner_image_base ?
            host_pc - runner_image_base : 0));
#if defined(__aarch64__)
    if (raw_context) {
        const auto& regs = reinterpret_cast<ucontext_t*>(raw_context)->uc_mcontext.regs;
        std::fprintf(stderr, "host fault operands x8=0x%016llx x9=0x%016llx "
            "x10=0x%016llx x11=0x%016llx x19=0x%016llx x20=0x%016llx\n",
            static_cast<unsigned long long>(regs[8]),
            static_cast<unsigned long long>(regs[9]),
            static_cast<unsigned long long>(regs[10]),
            static_cast<unsigned long long>(regs[11]),
            static_cast<unsigned long long>(regs[19]),
            static_cast<unsigned long long>(regs[20]));
    }
#endif
    if (guest_arena && active_context) {
        const uintptr_t base = reinterpret_cast<uintptr_t>(guest_arena->base());
        const uintptr_t fault_address = reinterpret_cast<uintptr_t>(info->si_addr);
        if (fault_address >= base && fault_address - base < GuestArena::guest_size) {
            std::fprintf(stderr,
                "guest address=0x%08x lr=0x%08llx r1=0x%08x r3=0x%08x "
                "r4=0x%08x r10=0x%08x r11=0x%08x r12=0x%08x "
                "r13=0x%08x r14=0x%08x r25=0x%08x r28=0x%08x "
                "r29=0x%08x r30=0x%08x r31=0x%08x ctr=0x%08x\n",
                static_cast<uint32_t>(fault_address - base),
                static_cast<unsigned long long>(active_context->lr),
                active_context->r1.u32, active_context->r3.u32,
                active_context->r4.u32, active_context->r10.u32,
                active_context->r11.u32, active_context->r12.u32,
                active_context->r13.u32, active_context->r14.u32,
                active_context->r25.u32, active_context->r28.u32,
                active_context->r29.u32, active_context->r30.u32,
                active_context->r31.u32, active_context->ctr.u32);
            const uint32_t iterator = active_context->r14.u32;
            if (iterator <= GuestArena::guest_size - 44 &&
                guest_arena->is_accessible(iterator + 28, 16, PROT_READ)) {
                std::fprintf(stderr, "guest iterator r14 fields:");
                for (uint32_t offset : std::array<uint32_t, 4>{28, 32, 36, 40}) {
                    uint32_t value = 0;
                    if (guest_arena->read_be32(iterator + offset, value))
                        std::fprintf(stderr, " +%u=0x%08x", offset, value);
                    else
                        std::fprintf(stderr, " +%u=<unreadable>", offset);
                }
                std::fputc('\n', stderr);
            }
            const uint32_t fault_guest = uint32_t(fault_address - base);
            const uint32_t fault_page = fault_guest & ~uint32_t(0xfff);
            const bool target_accessible = guest_arena->is_accessible(fault_guest, 4, PROT_READ);
            const bool target_4k_reserved = active_pages4k &&
                active_pages4k->contains_range(fault_page, 0x1000);
            const bool target_64k_reserved = active_pages64k &&
                active_pages64k->contains_range(fault_page, 0x10000);
            std::fprintf(stderr,
                "guest fault page=0x%08x accessible=%u 4k-reserved=%u 64k-reserved=%u\n",
                fault_page, unsigned(target_accessible), unsigned(target_4k_reserved),
                unsigned(target_64k_reserved));
            const uint32_t object_address = active_context->r3.u32;
            const uint32_t object_dump = object_address & ~uint32_t(0x3f);
            if (object_dump <= GuestArena::guest_size - 0x80 &&
                guest_arena->is_accessible(object_dump, 0x80, PROT_READ)) {
                std::fprintf(stderr, "guest r3 object words at 0x%08x:", object_dump);
                for (uint32_t offset = 0; offset < 0x80; offset += 4) {
                    uint32_t value = 0;
                    if (guest_arena->read_be32(object_dump + offset, value))
                        std::fprintf(stderr, " +%02x=%08x", offset, value);
                    else
                        std::fprintf(stderr, " +%02x=<unreadable>", offset);
                }
                std::fputc('\n', stderr);
            }
            const uint32_t lr_address = active_context->r1.u32 + 136;
            if (lr_address <= GuestArena::guest_size - sizeof(uint32_t)) {
                uint32_t saved_lr = 0;
                std::memcpy(&saved_lr, reinterpret_cast<const void*>(base + lr_address), sizeof(saved_lr));
                std::fprintf(stderr, "guest saved-lr at r1+136=0x%08x\n",
                    __builtin_bswap32(saved_lr));
            }
            const uint32_t object = active_context->r31.u32;
            constexpr uint32_t fields[] = {88, 92, 96, 100, 104, 108, 112, 116, 124, 128, 132};
            if (object <= GuestArena::guest_size - 136 &&
                guest_arena->is_accessible(object + 88, 48, PROT_READ)) {
                std::fprintf(stderr, "heap object r31+fields:");
                for (uint32_t offset : fields) {
                    uint32_t value = 0;
                    if (guest_arena->read_be32(object + offset, value))
                        std::fprintf(stderr, " +%u=0x%08x", offset, value);
                    else
                        std::fprintf(stderr, " +%u=<unreadable>", offset);
                }
                std::fputc('\n', stderr);
            }
        }
    }
    _exit(128 + signal);
}

static std::vector<uint8_t> header_bytes;
static XboxMemoryImports* memory_imports = nullptr;
static uint32_t tls_slot_count = 0;
static uint32_t tls_data_size = 0;
static uint32_t tls_raw_address = 0;
static uint32_t tls_raw_size = 0;
static uint32_t xex_region_mask = 0;
static uint32_t tls_static_address = 0;
static uint32_t tls_dynamic_address = 0;
static uint32_t ex_thread_object_type_address = 0;
static std::array<bool, 2048> tls_slots{};
static std::mutex tls_slots_mutex;
static std::mutex guest_threads_mutex;
static std::vector<std::weak_ptr<f1_thread_runtime::GuestThread>> guest_threads;
static std::mutex guest_inline_events_mutex;
static std::unordered_map<uint32_t, std::shared_ptr<f1_thread_runtime::EventObject>> guest_inline_events;

// v178 diagnostic only: correlate guest inline-event identities with physical-page reuse.
static void trace_inline_events_in_range(const char* operation, uint32_t base, uint64_t size) {
    if (!size || uint64_t(base) + size > (uint64_t(1) << 32)) return;
    std::lock_guard lock(guest_inline_events_mutex);
    for (const auto& [address, event] : guest_inline_events) {
        if (uint64_t(address) >= base && uint64_t(address) < uint64_t(base) + size) {
            uint32_t guest_state = 0;
            const bool readable = guest_arena && guest_arena->read_be32(address + 4, guest_state);
            std::fprintf(stderr, "TRACE_INLINE_EVENT_RANGE op=%s address=0x%08x base=0x%08x size=0x%llx guest_state=%s%08x tid=%u\n",
                operation, address, base, static_cast<unsigned long long>(size), readable ? "" : "unreadable:",
                readable ? guest_state : 0u, f1_thread_runtime::GuestThread::current_thread_id());
        }
    }
}
struct GuestObjectReference {
    std::shared_ptr<f1_thread_runtime::Waitable> object;
    uint32_t page;
};
static std::mutex guest_object_references_mutex;
static std::unordered_map<uint32_t, GuestObjectReference> guest_object_references;
static std::mutex guest_mutants_mutex;
static std::vector<std::weak_ptr<f1_thread_runtime::MutantObject>> guest_mutants;
static void register_guest_mutant(const std::shared_ptr<f1_thread_runtime::MutantObject>& mutant) {
    std::lock_guard lock(guest_mutants_mutex);
    guest_mutants.emplace_back(mutant);
}
static void abandon_guest_mutants(uint32_t thread_id) {
    std::lock_guard lock(guest_mutants_mutex);
    for (auto it = guest_mutants.begin(); it != guest_mutants.end();) {
        if (auto mutant = it->lock()) { mutant->abandon(thread_id); ++it; }
        else it = guest_mutants.erase(it);
    }
}
class GuestCriticalSection {
    std::mutex mutex_;
    std::condition_variable cv_;
    uint32_t owner_ = 0;
    uint32_t recursion_ = 0;
    uint32_t waiters_ = 0;
public:
    void enter(uint32_t id) {
        std::unique_lock lock(mutex_);
        if (owner_ && owner_ != id) {
            ++waiters_;
            cv_.wait(lock, [&] { return owner_ == 0; });
            --waiters_;
        }
        if (!owner_) owner_ = id;
        ++recursion_;
    }
    bool try_enter(uint32_t id) {
        std::lock_guard lock(mutex_);
        if (owner_ && owner_ != id) return false;
        owner_ = id;
        ++recursion_;
        return true;
    }
    bool leave(uint32_t id, uint32_t& recursion, uint32_t& lock_count) {
        std::lock_guard lock(mutex_);
        if (!id || owner_ != id || !recursion_) return false;
        if (--recursion_ == 0) {
            owner_ = 0;
            cv_.notify_one();
        }
        recursion = recursion_;
        lock_count = recursion_ ? int32_t(recursion_ - 1) : -1;
        return true;
    }
    bool abandon(uint32_t id) {
        std::lock_guard lock(mutex_);
        if (owner_ != id || !recursion_) return false;
        owner_ = 0;
        recursion_ = 0;
        cv_.notify_all();
        return true;
    }
    bool state(uint32_t& owner, uint32_t& recursion, uint32_t& lock_count) {
        std::lock_guard lock(mutex_);
        owner = owner_;
        recursion = recursion_;
        lock_count = owner_ ? int32_t(recursion_ - 1 + waiters_) :
            (waiters_ ? int32_t(waiters_ - 1) : -1);
        return true;
    }
};
static std::mutex guest_critical_sections_mutex;
static std::unordered_map<uint32_t, std::shared_ptr<GuestCriticalSection>> guest_critical_sections;
static std::shared_ptr<GuestCriticalSection> find_critical_section(uint32_t address) {
    std::lock_guard lock(guest_critical_sections_mutex);
    auto it = guest_critical_sections.find(address);
    return it == guest_critical_sections.end() ? nullptr : it->second;
}
static void abandon_guest_critical_sections(uint32_t id) {
    std::lock_guard lock(guest_critical_sections_mutex);
    for (auto& [address, section] : guest_critical_sections) {
        if (!section->abandon(id)) continue;
        if (guest_arena && guest_arena->is_accessible(address, 28, PROT_WRITE)) {
            (void)guest_arena->write_be32(address + 16, UINT32_MAX);
            (void)guest_arena->write_be32(address + 20, 0);
            (void)guest_arena->write_be32(address + 24, 0);
        }
    }
}
static constexpr uint32_t diagnostic_xam_module = 0x00013000;
static constexpr uint32_t xam_party_get_user_list = 0x8317CD20;
static constexpr uint32_t xam_party_send_game_invites = 0x8317CD30;
static constexpr uint32_t xam_party_set_custom_data = 0x8317CD40;
static constexpr uint32_t xam_unimplemented_export = 0x8317CD50;

static uint32_t encode_diagnostic_handle(uint32_t id) {
    return id && id <= 0x0ffffffe ? 0xE0000000u | id : 0;
}
static uint32_t decode_diagnostic_handle(uint32_t handle) {
    return (handle & 0xF0000000u) == 0xE0000000u ? handle & 0x0FFFFFFFu : 0;
}
static void thread_checkpoint() {
    if (auto* thread = f1_thread_runtime::GuestThread::current()) thread->checkpoint();
}
static uint32_t dispatch_guest_entry(uint32_t address, PPCContext& ctx, uint8_t* base) {
    static thread_local uint32_t thread_dispatch_count = 0;
    const uint32_t tid = f1_thread_runtime::GuestThread::current_thread_id();
    if (tid > 1 && thread_dispatch_count++ < 8) {
        std::fprintf(stderr,
            "TRACE_GUEST_DISPATCH tid=%u host_tid=%ld target=0x%08x r1=0x%08x r3=0x%08x r4=0x%08x r13=0x%08x lr=0x%08llx\n",
            tid, static_cast<long>(syscall(SYS_gettid)), address, ctx.r1.u32,
            ctx.r3.u32, ctx.r4.u32, ctx.r13.u32,
            static_cast<unsigned long long>(ctx.lr));
    }
    ppc_diagnostic::dispatch_checked(ctx, base, address);
    return ctx.r3.u32;
}
static void dispatch_guest_graphics_interrupt(uint32_t source,
                                              uint32_t user_data,
                                              uint32_t cpu) {
    uint32_t callback = 0;
    {
        std::lock_guard lock(graphics_callback_mutex);
        callback = graphics_callback_address;
    }
    if (!callback) return;
    if (!ppc_diagnostic::valid_target(callback) || !thread_services || cpu >= 6)
        throw std::runtime_error("invalid guest graphics interrupt callback state");
    const uint32_t tid = next_guest_thread_id.fetch_add(1, std::memory_order_relaxed);
    if (!tid) throw std::runtime_error("guest thread id space exhausted for graphics interrupt");
    auto interrupt_thread = f1_thread_runtime::GuestThread::create(
        *thread_services, tid, 0x4000, 0, callback, source, 1u, user_data);
    if (!interrupt_thread)
        throw std::runtime_error("could not allocate guest graphics interrupt context");
    uint32_t previous_affinity = 0;
    if (!interrupt_thread->set_affinity(1u << cpu, previous_affinity))
        throw std::runtime_error("could not select guest CPU for graphics interrupt");
    {
        std::lock_guard lock(guest_threads_mutex);
        guest_threads.emplace_back(interrupt_thread);
    }
    uint32_t previous_suspend_count = 0;
    if (!interrupt_thread->resume(previous_suspend_count))
        throw std::runtime_error("could not resume guest graphics interrupt callback");
}

static bool initialize_graphics_backend(xenos_vk::VulkanDeviceOwner& owner,
        xenos_vk::VulkanDeviceView& view,
        xenos_vk::XenosGraphicsDevice& device,
        f1_integration::DrawIntegration& draw_integration,
        std::string& error,
        const F1RunnerVulkanContext* external_vulkan) {
    if (external_vulkan) {
        if (!xenos_vk::VulkanDeviceView::attach(
                external_vulkan->physical_device, external_vulkan->device,
                external_vulkan->graphics_queue,
                external_vulkan->graphics_queue_family, view, error,
                external_vulkan->graphics_queue_mutex))
            return false;
        std::fprintf(stderr,
            "Vulkan/Xenos device attached to APK ANativeWindow owner: %s\n",
            view.properties.deviceName);
    } else if (!owner.create_headless(view, error)) {
        return false;
    }
    xenos_vk::XenosGuestBridge bridge{
        [](uint32_t address, std::span<uint32_t> words) {
            if (!guest_arena || address % 4 ||
                uint64_t(address) + words.size_bytes() > GuestArena::guest_size ||
                !guest_arena->is_accessible(address, words.size_bytes(), PROT_READ))
                return false;
            for (size_t i = 0; i < words.size(); ++i)
                if (!guest_arena->read_be32(address + uint32_t(i * 4), words[i]))
                    return false;
            return true;
        },
        [](uint32_t address, uint32_t value) {
            return guest_arena && guest_arena->write_be32(address, value);
        },
        {},
        [](uint32_t gpu_address, uint32_t dword_count,
           std::vector<uint32_t>& words, std::string& error) {
            if (!guest_arena || !physical_memory || !dword_count ||
                dword_count > (1u << 20)) {
                error = "indirect buffer has no checked guest-memory mapping";
                return false;
            }
            const uint64_t byte_count = uint64_t(dword_count) * sizeof(uint32_t);
            std::optional<uint32_t> guest_address =
                physical_memory->guest_address_from_physical(gpu_address, byte_count);
            if (!guest_address &&
                physical_memory->physical_address(gpu_address, byte_count))
                guest_address = gpu_address;
            if (!guest_address) {
                error = "indirect buffer address is outside tracked Xbox physical allocations";
                std::fprintf(stderr,
                    "PM4_IB_RESOLVE_FAILED gpu=0x%08x dwords=%u\n",
                    gpu_address, dword_count);
                return false;
            }
            std::fprintf(stderr,
                "PM4_IB gpu=0x%08x guest=0x%08x dwords=%u\n",
                gpu_address, *guest_address, dword_count);
            try {
                words.resize(dword_count);
            } catch (const std::bad_alloc&) {
                error = "could not snapshot indirect-buffer guest dwords";
                return false;
            }
            for (uint32_t i = 0; i < dword_count; ++i) {
                if (!guest_arena->read_be32(*guest_address + i * 4u, words[i])) {
                    words.clear();
                    error = "indirect-buffer guest memory became unreadable";
                    return false;
                }
            }
            // Keep a compact, bounded trace of real guest IB packet boundaries.
            // Do not print payload dwords, which may contain shader/resource data.
            size_t packet_cursor = 0;
            size_t packet_index = 0;
            while (packet_cursor < words.size() && packet_index < 64) {
                const uint32_t header = words[packet_cursor];
                const uint32_t type = header >> 30;
                size_t payload_count = 0;
                if (type == 0) payload_count = ((header >> 16) & 0x3FFFu) + 1;
                else if (type == 1) payload_count = 2;
                else if (type == 3) payload_count = ((header >> 16) & 0x3FFFu) + 1;
                if (payload_count > words.size() - packet_cursor - 1) {
                    std::fprintf(stderr,
                        "PM4_IB_PACKET gpu=0x%08x index=%zu offset=%zu type=%u truncated header=0x%08x payload=%zu available=%zu\n",
                        gpu_address, packet_index, packet_cursor, type, header,
                        payload_count, words.size() - packet_cursor - 1);
                    break;
                }
                if (type == 0) {
                    std::fprintf(stderr,
                        "PM4_IB_PACKET gpu=0x%08x index=%zu offset=%zu type=0 reg=0x%04x payload=%zu\n",
                        gpu_address, packet_index, packet_cursor, header & 0x7FFFu,
                        payload_count);
                } else if (type == 1) {
                    std::fprintf(stderr,
                        "PM4_IB_PACKET gpu=0x%08x index=%zu offset=%zu type=1 reg0=0x%04x reg1=0x%04x\n",
                        gpu_address, packet_index, packet_cursor, header & 0x7FFu,
                        (header >> 11) & 0x7FFu);
                } else {
                    std::fprintf(stderr,
                        "PM4_IB_PACKET gpu=0x%08x index=%zu offset=%zu type=%u opcode=0x%02x payload=%zu\n",
                        gpu_address, packet_index, packet_cursor, type,
                        (header >> 8) & 0xFFu, payload_count);
                }
                packet_cursor += payload_count + 1;
                ++packet_index;
            }
            if (packet_cursor < words.size() && packet_index == 64)
                std::fprintf(stderr,
                    "PM4_IB_PACKET_SUMMARY_TRUNCATED gpu=0x%08x parsed=%zu remaining_dwords=%zu\n",
                    gpu_address, packet_index, words.size() - packet_cursor);
            const auto framing = xenos_vk::frame_complete_pm4_prefix(words);
            if (framing.code != xenos_vk::ParseCode::complete &&
                framing.code != xenos_vk::ParseCode::empty) {
                std::fprintf(stderr,
                    "PM4_IB_FRAMING code=%u complete=%zu total=%zu tail=%zu header=0x%08x first:",
                    unsigned(framing.code), framing.complete_dwords, words.size(),
                    words.size() - framing.complete_dwords, framing.offending_header);
                for (size_t i = 0; i < std::min<size_t>(words.size(), 16); ++i)
                    std::fprintf(stderr, " %08x", words[i]);
                std::fputs(" tail_words:", stderr);
                for (size_t i = framing.complete_dwords; i < words.size(); ++i)
                    std::fprintf(stderr, " %08x", words[i]);
                std::fputc('\n', stderr);
            }
            return true;
        },
        [](uint32_t gpu_address, uint32_t& value, std::string& error) {
            if (!guest_arena || !physical_memory) {
                error = "WAIT_REG_MEM has no guest physical-memory mapping";
                return false;
            }
            const uint32_t physical_address = gpu_address & ~3u;
            std::optional<uint32_t> guest_address =
                physical_memory->guest_address_from_physical(physical_address, 4);
            if (!guest_address &&
                physical_memory->physical_address(physical_address, 4))
                guest_address = physical_address;
            if (!guest_address || !guest_arena->read_be32(*guest_address, value)) {
                error = "WAIT_REG_MEM address is outside tracked guest physical allocations";
                return false;
            }
            switch (gpu_address & 3u) {
                case 1: value = ((value & 0x00FF00FFu) << 8) |
                               ((value & 0xFF00FF00u) >> 8); break;
                case 2: value = __builtin_bswap32(value); break;
                case 3: value = (value << 16) | (value >> 16); break;
                default: break;
            }
            return true;
        },
        [](uint32_t gpu_address, uint32_t value, std::string& error) {
            if (!guest_arena || !physical_memory) {
                error = "PM4 guest writeback has no guest physical-memory mapping";
                return false;
            }
            const uint32_t physical_address = gpu_address & ~3u;
            std::optional<uint32_t> guest_address =
                physical_memory->guest_address_from_physical(physical_address, 4);
            if (!guest_address &&
                physical_memory->physical_address(physical_address, 4))
                guest_address = physical_address;
            if (!guest_address || !guest_arena->write_be32(*guest_address, value)) {
                error = "PM4 guest writeback address is outside writable tracked Xbox physical allocations";
                return false;
            }
            return true;
        }};
    // v193: DrawBackend como handler type-3 (antes handler vazio = draw
    // faultava o worker). read_reg usa o caminho unlocked do handler (sem
    // mmio_mutex_, sem relock); read_guest resolve endereço físico GPU ->
    // guest via alocações físicas rastreadas e copia os bytes crus (BE) —
    // endian é aplicado pelo decoder conforme a fetch constant.
    {
        f1_integration::DrawIntegrationConfig draw_config{};
        draw_config.physical = view.physical;
        draw_config.device = view.device;
        draw_config.queue = view.graphics_queue;
        draw_config.queue_family = view.graphics_queue_family;
        draw_config.queue_mutex = view.graphics_queue_mutex;
        if (external_vulkan && external_vulkan->bridge_version >= 2) {
            draw_config.rt_extent = external_vulkan->swapchain_extent;
            draw_config.rt_format = external_vulkan->swapchain_format;
            draw_config.shared_frame = external_vulkan->shared_frame;
        }
        draw_config.read_reg = [&device](uint32_t index) {
            return device.read_register_from_pm4_handler(index);
        };
        draw_config.read_guest = [](uint32_t guest_address,
                                    std::span<std::byte> output) {
            static std::atomic<uint64_t> unmapped_logs{0};
            if (!guest_arena || !physical_memory || output.empty())
                return false;
            const uint32_t physical = guest_address & 0x1FFFFFFFu;
            std::optional<uint32_t> guest =
                physical_memory->guest_address_from_physical(physical,
                                                             output.size());
            if (!guest) {
                const uint64_t count =
                    unmapped_logs.fetch_add(1, std::memory_order_relaxed);
                if (count == 0 || count % 600 == 0)
                    std::fprintf(stderr,
                        "PM4_DRAW_GUEST_READ_UNMAPPED physical=0x%08x bytes=%zu "
                        "[ocorrencias=%llu] (fora das alocacoes fisicas rastreadas)\n",
                        physical, output.size(),
                        static_cast<unsigned long long>(count + 1));
                return false;
            }
            if (!guest_arena->is_accessible(*guest, output.size(), PROT_READ))
                return false;
            std::memcpy(output.data(), guest_arena->base() + *guest,
                        output.size());
            return true;
        };
        // v194: write_guest do resolve EDRAM (antes nao injetado ->
        // PM4_RESOLVE_GUEST_WRITE_GATE e textura guest nunca atualizada).
        // Mesma resolucao fisico->guest do read_guest, com range inteiro
        // validado (alocacao fisica rastreada + PROT_WRITE) antes de copiar.
        draw_config.write_guest = [](uint32_t guest_address,
                                     std::span<const std::byte> data) {
            static std::atomic<uint64_t> unmapped_logs{0};
            if (!guest_arena || !physical_memory || data.empty())
                return false;
            const uint32_t physical = guest_address & 0x1FFFFFFFu;
            std::optional<uint32_t> guest =
                physical_memory->guest_address_from_physical(physical,
                                                             data.size());
            if (!guest) {
                const uint64_t count =
                    unmapped_logs.fetch_add(1, std::memory_order_relaxed);
                if (count == 0 || count % 600 == 0)
                    std::fprintf(stderr,
                        "PM4_RESOLVE_GUEST_WRITE_UNMAPPED physical=0x%08x "
                        "bytes=%zu [ocorrencias=%llu] (fora das alocacoes "
                        "fisicas rastreadas)\n",
                        physical, data.size(),
                        static_cast<unsigned long long>(count + 1));
                return false;
            }
            if (!guest_arena->is_accessible(*guest, data.size(), PROT_WRITE))
                return false;
            std::memcpy(guest_arena->base() + *guest, data.data(),
                        data.size());
            return true;
        };
        draw_config.log = [](const std::string& line) {
            std::fprintf(stderr, "%s\n", line.c_str());
            std::fflush(stderr);
        };
        std::string draw_error;
        if (!draw_integration.attach(std::move(draw_config), draw_error)) {
            error = "DrawIntegration: " + draw_error;
            owner.shutdown();
            return false;
        }
    }
    if (!device.initialize(view, std::move(bridge),
            [&draw_integration](const xenos_vk::PacketView& packet,
                                std::string& packet_error) {
                return draw_integration.handle_packet(packet, packet_error);
            }, error)) {
        draw_integration.shutdown();
        owner.shutdown();
        return false;
    }
    std::fprintf(stderr, external_vulkan
                     ? "Shared ANativeWindow Vulkan device ready for guest command processing: %s\n"
                     : "Headless Vulkan device ready for guest command processing: %s\n",
                 view.properties.deviceName);
    return true;
}

extern "C" uint32_t ppc_mm_load_u32(uint8_t* base, uint32_t address) {
    constexpr uint32_t mmio_begin = 0x7FC80000u;
    constexpr uint32_t mmio_end = 0x7FC90000u;
    if (address >= mmio_begin && address < mmio_end) {
        uint32_t value = 0;
        if (!graphics_device || (address & 3u) ||
            !graphics_device->read_register((address - mmio_begin) / 4, value)) {
            std::fprintf(stderr, "GPU MMIO load 0x%08x failed\n", address);
            _Exit(78);
        }
        return value;
    }
    uint32_t value = 0;
    std::memcpy(&value, base + address, sizeof(value));
    return __builtin_bswap32(value);
}

extern "C" void ppc_mm_store_u32(uint8_t* base, uint32_t address,
                                   uint32_t value) {
    constexpr uint32_t mmio_begin = 0x7FC80000u;
    constexpr uint32_t mmio_end = 0x7FC90000u;
    if (address >= mmio_begin && address < mmio_end) {
        if (!graphics_device || (address & 3u)) {
            std::fprintf(stderr, "GPU MMIO store before device init or unaligned: 0x%08x\n",
                         address);
            _Exit(78);
        }
        const uint32_t register_index = (address - mmio_begin) / 4;
        if (register_index == 0x1C5u) {
            std::fprintf(stderr,
                "CP_RB_WPTR guest=0x%08x bytes=0x%x wptr=0x%08x\n",
                active_guest_ring_address, active_guest_ring_bytes, value);
            const uint32_t dwords = std::min<uint32_t>(value,
                active_guest_ring_bytes / 4u);
            for (uint32_t i = 0; i < std::min<uint32_t>(dwords, 32u); ++i) {
                uint32_t word = 0;
                if (!guest_arena || !guest_arena->read_be32(
                        active_guest_ring_address + i * 4u, word)) break;
                std::fprintf(stderr, "CP_RB_DWORD[%u]=0x%08x\n", i, word);
            }
        }
        const auto result = graphics_device->write_mmio(register_index, value);
        if (result.status != xenos_vk::XenosDeviceStatus::ready) {
            std::fprintf(stderr, "GPU MMIO 0x%08x=0x%08x failed: %s\n",
                         address, value, result.error.c_str());
            _Exit(78);
        }
        return;
    }
    value = __builtin_bswap32(value);
    std::memcpy(base + address, &value, sizeof(value));
}
static void guest_thread_enter(PPCContext* ctx, uint32_t id) {
    active_context = ctx;
    std::fprintf(stderr,
        "TRACE_GUEST_THREAD_ENTER tid=%u host_tid=%ld context=%p r1=0x%08x r13=0x%08x\n",
        id, static_cast<long>(syscall(SYS_gettid)), static_cast<void*>(ctx),
        ctx->r1.u32, ctx->r13.u32);
}
static void guest_thread_leave() {
    const uint32_t id = f1_thread_runtime::GuestThread::current_thread_id();
    std::fprintf(stderr,
        "TRACE_GUEST_THREAD_LEAVE tid=%u host_tid=%ld context=%p lr=0x%08llx r3=0x%08x\n",
        id, static_cast<long>(syscall(SYS_gettid)), static_cast<void*>(active_context),
        active_context ? static_cast<unsigned long long>(active_context->lr) : 0ull,
        active_context ? active_context->r3.u32 : 0u);
    abandon_guest_mutants(id);
    abandon_guest_critical_sections(id);
    active_context = nullptr;
}

static std::shared_ptr<f1_thread_runtime::Waitable> get_waitable(uint32_t handle) {
    const uint32_t id = decode_diagnostic_handle(handle);
    return id ? diagnostic_handles.get<f1_thread_runtime::Waitable>(id) : nullptr;
}

static void prepare_title_thread(GuestVirtualMemory& pages4k, PPCContext& ctx) {
    constexpr uint32_t tls_block = 0x00010000;
    constexpr uint32_t thread_block = 0x00011000;
    constexpr uint32_t pcr_block = 0x00012000;
    constexpr uint32_t module_block = diagnostic_xam_module;
    constexpr uint32_t thread_id = 1;
    const uint64_t tls_total = uint64_t(tls_data_size) + uint64_t(tls_slot_count) * 4;
    if (!tls_slot_count || tls_slot_count > tls_slots.size() || tls_data_size > 0x1000 ||
        tls_raw_size > tls_data_size || tls_total > 0x1000 ||
        !pages4k.reserve_at(tls_block, 0x1000) ||
        !pages4k.reserve_at(thread_block, 0x1000) ||
        !pages4k.reserve_at(pcr_block, 0x1000) ||
        !pages4k.reserve_at(module_block, 0x1000) ||
        !pages4k.commit(tls_block, 0x1000) ||
        !pages4k.commit(thread_block, 0x1000) ||
        !pages4k.commit(pcr_block, 0x1000) ||
        !pages4k.commit(module_block, 0x1000)) {
        std::fputs("Could not reserve guest TLS/thread/PCR blocks\n", stderr);
        std::exit(78);
    }
    if (!guest_arena->write_be32(module_block + 24, 0)) {
        std::fputs("Could not initialize diagnostic XAM module record\n", stderr);
        std::exit(78);
    }
    tls_static_address = tls_block;
    tls_dynamic_address = tls_block + tls_data_size;
    if (tls_raw_size) {
        if (!guest_arena->is_accessible(tls_raw_address, tls_raw_size, PROT_READ)) {
            std::fprintf(stderr, "XEX TLS raw data is not mapped: 0x%08x + 0x%x\n",
                         tls_raw_address, tls_raw_size);
            std::exit(78);
        }
        std::memcpy(guest_arena->base() + tls_static_address,
                    guest_arena->base() + tls_raw_address, tls_raw_size);
    }
    auto* base = guest_arena->base();
    // X_KTHREAD fields consumed by current startup shims and PCR.
    guest_module::put32(base + thread_block + 0x5c, 0x70200000);
    guest_module::put32(base + thread_block + 0x60, 0x70000000);
    guest_module::put32(base + thread_block + 0x68, tls_static_address);
    guest_module::put32(base + thread_block + 0xB0, 0); // KTHREAD APC disable depth
    guest_module::put32(base + thread_block + 0x14c, thread_id);
    guest_module::put32(base + thread_block + 0x160, 0);
    // X_KPCR: TLS pointer, self pointer, stack bounds, current thread, CPU.
    guest_module::put32(base + pcr_block + 0x00, tls_static_address);
    guest_module::put32(base + pcr_block + 0x30, pcr_block);
    guest_module::put32(base + pcr_block + 0x70, 0x70200000);
    guest_module::put32(base + pcr_block + 0x74, 0x70000000);
    guest_module::put32(base + pcr_block + 0x100, thread_block);
    base[pcr_block + 0x10c] = 0;
    guest_module::put32(base + pcr_block + 0x150, 0);
    ctx.r13.u64 = pcr_block;
    std::fprintf(stderr,
        "Prepared single diagnostic Xbox thread: r13/PCR=0x%08x TLS=%u bytes slots=%u raw=%u\n",
        pcr_block, unsigned(tls_total), tls_slot_count, tls_raw_size);
}

static uint32_t current_tls_dynamic_address() {
    if (auto* thread = f1_thread_runtime::GuestThread::current())
        return thread->tls_dynamic_address();
    return tls_dynamic_address;
}
static bool clear_tls_slot_for_all_threads(uint32_t slot) {
    if (!guest_arena->write_be32(tls_dynamic_address + slot * 4, 0)) return false;
    std::lock_guard lock(guest_threads_mutex);
    for (auto it = guest_threads.begin(); it != guest_threads.end();) {
        if (auto thread = it->lock()) {
            if (!guest_arena->write_be32(thread->tls_dynamic_address() + slot * 4, 0)) return false;
            ++it;
        } else it = guest_threads.erase(it);
    }
    return true;
}


// ================= v194 guest-path: HLE faltante + VFS =================
// Frente "caminho guest ate o menu" (guest-path/REPORT.md). Semantica
// publica Xbox 360/Xenia (BSD-3) como referencia; codigo original.
// Stub que pode travar o fluxo loga HLE_STUB <nome> uma vez, nunca silencio
// nem _Exit(78) como os traps de traps-v100.cpp faziam.
#include <dirent.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <thread>
#include <set>
#include <cmath>
#include "../../guest-path/guest-hle-pure.h"

namespace {
constexpr uint32_t kStatusSuccess = 0;
constexpr uint32_t kStatusInvalidHandle = 0xC0000008;
constexpr uint32_t kStatusInvalidParameter = 0xC000000D;
constexpr uint32_t kStatusNoSuchFile = 0xC000000F;
constexpr uint32_t kStatusEndOfFile = 0xC0000011;
constexpr uint32_t kStatusInfoLengthMismatch = 0xC0000004;
constexpr uint32_t kStatusObjectNameNotFound = 0xC0000034;
constexpr uint32_t kStatusObjectPathNotFound = 0xC000003A;
constexpr uint32_t kStatusObjectNameCollision = 0xC0000035;
constexpr uint32_t kStatusNotSupported = 0xC00000BB;
constexpr uint32_t kStatusNoMoreFiles = 0x80000006;
constexpr uint32_t kStatusTimeout = 0x00000102;
constexpr uint32_t kStatusAbandonedWait0 = 0x00000080;

std::atomic<bool> guest_runtime_alive{true};
std::mutex hle_stub_mutex;
std::set<std::string> hle_stub_logged;
void hle_stub_once(const char* name) {
    std::lock_guard lock(hle_stub_mutex);
    if (hle_stub_logged.insert(name).second)
        std::fprintf(stderr, "HLE_STUB %s (semantica parcial, guest continua)\n", name);
}

bool guest_write_u32(uint32_t addr, uint32_t v) {
    return addr && guest_arena && guest_arena->write_be32(addr, v);
}
bool guest_write_u64(uint32_t addr, uint64_t v) {
    return guest_write_u32(addr, uint32_t(v >> 32)) &&
           guest_write_u32(addr + 4, uint32_t(v));
}
bool guest_write_u16(uint32_t addr, uint16_t v) {
    const uint8_t b[2] = {uint8_t(v >> 8), uint8_t(v)};
    return addr && guest_arena && guest_arena->write_bytes(addr, b, 2);
}
bool guest_read_u32(uint32_t addr, uint32_t& v) {
    return addr && guest_arena && guest_arena->read_be32(addr, v);
}
bool guest_read_u64(uint32_t addr, uint64_t& v) {
    uint32_t hi = 0, lo = 0;
    if (!guest_read_u32(addr, hi) || !guest_read_u32(addr + 4, lo)) return false;
    v = (uint64_t(hi) << 32) | lo;
    return true;
}
std::optional<std::string> guest_read_cstr(uint32_t addr, size_t max_len = 1024) {
    if (!addr || !guest_arena) return std::nullopt;
    size_t len = 0;
    if (!guest_arena->c_string_length(addr, max_len, len)) return std::nullopt;
    std::string s(len, '\0');
    if (len && !guest_arena->read_bytes(addr, s.data(), len)) return std::nullopt;
    return s;
}
// ANSI_STRING {u16 length; u16 maximum; u32 buffer} (BE, como no runner).
std::optional<std::string> guest_read_ansi_string(uint32_t desc) {
    uint32_t lengths = 0, buffer = 0;
    if (!guest_read_u32(desc, lengths) || !guest_read_u32(desc + 4, buffer))
        return std::nullopt;
    const uint16_t len = uint16_t(lengths >> 16);
    if (!len) return std::string{};
    if (!buffer || !guest_arena->is_accessible(buffer, len, PROT_READ))
        return std::nullopt;
    std::string s(len, '\0');
    if (!guest_arena->read_bytes(buffer, s.data(), len)) return std::nullopt;
    return s;
}
void write_io_status(uint32_t iosb, uint32_t status, uint32_t information) {
    if (!iosb) return;
    (void)guest_write_u32(iosb, status);
    (void)guest_write_u32(iosb + 4, information);
}
uint64_t nt_ticks_now() {
    constexpr uint64_t epoch = 116444736000000000ull;
    const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    return epoch + uint64_t(ns / 100);
}
uint64_t monotonic_ns() {
    return uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count());
}

// ---------------- VFS ----------------
struct VfsRoots {
    std::string game, save, cache;
    bool initialized = false;
};
VfsRoots vfs_roots;
std::mutex vfs_mutex;
std::vector<std::pair<std::string, std::string>> vfs_symbolic_links;
std::set<std::string> vfs_missing_logged;
std::atomic<uint64_t> vfs_open_log_count{0};

bool host_is_dir(const std::string& p) {
    struct stat st{};
    return ::stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}
bool host_exists(const std::string& p, bool* is_dir = nullptr) {
    struct stat st{};
    if (::stat(p.c_str(), &st) != 0) return false;
    if (is_dir) *is_dir = S_ISDIR(st.st_mode);
    return true;
}
void host_mkdir_p(const std::string& path) {
    std::string cur;
    for (size_t i = 0; i <= path.size(); ++i) {
        if (i == path.size() || path[i] == '/') {
            if (!cur.empty() && cur != "/") ::mkdir(cur.c_str(), 0777);
            if (i < path.size()) cur += '/';
        } else cur += path[i];
    }
}
std::string host_dirname(const std::string& p) {
    const size_t slash = p.find_last_of('/');
    return slash == std::string::npos ? std::string(".") : p.substr(0, slash);
}

void vfs_init(const char* xex_path) {
    std::lock_guard lock(vfs_mutex);
    if (vfs_roots.initialized) return;
    vfs_roots.initialized = true;
    const std::string xex_dir = host_dirname(xex_path ? xex_path : ".");
    // Config opcional ao lado do XEX: f1recomp.cfg com game_dir=/save_dir=/cache_dir=
    std::map<std::string, std::string> cfg;
    if (FILE* f = std::fopen((xex_dir + "/f1recomp.cfg").c_str(), "r")) {
        char line[1024];
        while (std::fgets(line, sizeof(line), f)) {
            std::string s(line);
            const size_t eq = s.find('=');
            if (eq == std::string::npos) continue;
            std::string value = s.substr(eq + 1);
            while (!value.empty() && (value.back() == '\n' || value.back() == '\r' ||
                   value.back() == ' ' || value.back() == '\t')) value.pop_back();
            cfg[s.substr(0, eq)] = value;
        }
        std::fclose(f);
    }
    auto pick = [&](const char* env, const char* key) -> std::string {
        if (const char* e = std::getenv(env); e && *e) return e;
        auto it = cfg.find(key);
        return it != cfg.end() ? it->second : std::string{};
    };
    vfs_roots.game = pick("F1_GAME_DIR", "game_dir");
    if (vfs_roots.game.empty()) {
        // Candidatos ao lado do XEX (filesDir no aparelho): game/, "F1 2013/",
        // ou o proprio diretorio do XEX.
        for (const char* cand : {"game", "F1 2013", "f1 2013"}) {
            if (host_is_dir(xex_dir + "/" + cand)) {
                vfs_roots.game = xex_dir + "/" + cand;
                break;
            }
        }
        if (vfs_roots.game.empty()) vfs_roots.game = xex_dir;
    }
    vfs_roots.save = pick("F1_SAVE_DIR", "save_dir");
    if (vfs_roots.save.empty()) vfs_roots.save = xex_dir + "/save";
    vfs_roots.cache = pick("F1_CACHE_DIR", "cache_dir");
    if (vfs_roots.cache.empty()) vfs_roots.cache = xex_dir + "/cache";
    std::fprintf(stderr, "GUEST_VFS_ROOT game=%s save=%s cache=%s\n",
                 vfs_roots.game.c_str(), vfs_roots.save.c_str(),
                 vfs_roots.cache.c_str());
}

std::string vfs_root_for(guest_hle_pure::Mount m) {
    switch (m) {
        case guest_hle_pure::Mount::game: return vfs_roots.game;
        case guest_hle_pure::Mount::save: return vfs_roots.save;
        case guest_hle_pure::Mount::cache: return vfs_roots.cache;
        default: return {};
    }
}

struct HostPath {
    std::string path;
    bool exists = false;
    bool is_dir = false;
};
// Resolve componentes case-insensitive (o titulo pede um case, o disco tem
// outro). Componente final ausente devolve o path pretendido (p/ criar).
HostPath vfs_resolve_host(const guest_hle_pure::ResolvedPath& rp) {
    HostPath out;
    std::string cur = vfs_root_for(rp.mount);
    if (cur.empty()) return out;
    out.path = cur;
    out.exists = host_exists(cur, &out.is_dir);
    if (rp.relative.empty()) return out;
    size_t start = 0;
    while (start <= rp.relative.size()) {
        const size_t slash = rp.relative.find('/', start);
        const std::string comp = rp.relative.substr(
            start, slash == std::string::npos ? std::string::npos : slash - start);
        const bool last = slash == std::string::npos;
        std::string next = cur + "/" + comp;
        bool is_dir = false;
        if (host_exists(next, &is_dir)) {
            cur = next;
            out = {cur, true, is_dir};
        } else {
            // procura case-insensitive no diretorio atual
            std::string found;
            if (DIR* d = ::opendir(cur.c_str())) {
                const std::string want = guest_hle_pure::lower_ascii(comp);
                while (dirent* e = ::readdir(d)) {
                    if (guest_hle_pure::lower_ascii(e->d_name) == want) {
                        found = e->d_name;
                        break;
                    }
                }
                ::closedir(d);
            }
            if (!found.empty()) {
                cur = cur + "/" + found;
                out = {cur, true, host_exists(cur, &is_dir) && is_dir};
            } else {
                // monta o restante como pretendido e para
                cur = next;
                if (!last) cur += "/" + rp.relative.substr(slash + 1);
                out = {cur, false, false};
                return out;
            }
        }
        if (last) break;
        start = slash + 1;
    }
    return out;
}

void vfs_log_missing(const std::string& guest_path) {
    std::lock_guard lock(vfs_mutex);
    if (vfs_missing_logged.insert(guest_path).second)
        std::fprintf(stderr, "GUEST_FILE_MISSING %s\n", guest_path.c_str());
}

struct GuestFileObject {
    int fd = -1;
    bool is_dir = false;
    bool delete_on_close = false;
    std::string host_path;
    std::string guest_path;
    uint64_t position = 0;
    size_t dir_cursor = 0;
    std::mutex mutex;
    ~GuestFileObject() {
        if (fd >= 0) ::close(fd);
        if (delete_on_close && !host_path.empty()) ::unlink(host_path.c_str());
    }
};
std::shared_ptr<GuestFileObject> get_guest_file(uint32_t handle) {
    const uint32_t id = decode_diagnostic_handle(handle);
    return id ? diagnostic_handles.get<GuestFileObject>(id) : nullptr;
}

struct OpenResult {
    uint32_t status;
    uint32_t information;  // FILE_OPENED/CREATED/...
    std::shared_ptr<GuestFileObject> file;
};
OpenResult vfs_open(const std::string& guest_path, uint32_t desired_access,
                    uint32_t disposition, bool want_directory) {
    using namespace guest_hle_pure;
    ResolvedPath rp;
    {
        std::lock_guard lock(vfs_mutex);
        rp = resolve_guest_path(guest_path, vfs_symbolic_links);
    }
    if (!rp.valid) {
        vfs_log_missing(guest_path);
        return {kStatusObjectPathNotFound, 0, nullptr};
    }
    const HostPath hp = vfs_resolve_host(rp);
    const bool want_write = desired_access & (0x40000000u | 0x00000002u |
                                              0x00000004u | 0x00000100u);
    const bool create = disposition == 0 || disposition == 2 ||
                        disposition == 3 || disposition == 5;
    const bool must_not_exist = disposition == 2;
    const bool truncate = disposition == 0 || disposition == 4 ||
                          disposition == 5;
    if (!hp.exists && !create) {
        vfs_log_missing(guest_path);
        return {kStatusObjectNameNotFound, 0, nullptr};
    }
    if (hp.exists && must_not_exist)
        return {kStatusObjectNameCollision, 0, nullptr};
    if (hp.exists && hp.is_dir && !want_directory && disposition != 1 &&
        disposition != 3) {
        // Abrir diretorio como arquivo p/ query e comum; so bloqueia escrita.
        if (want_write) return {0xC0000022, 0, nullptr};  // ACCESS_DENIED
    }
    if (!hp.exists) {
        // save/cache: cria a arvore; game: so o pai se ja existir a raiz.
        if (rp.mount != Mount::game) host_mkdir_p(host_dirname(hp.path));
        else if (!host_is_dir(host_dirname(hp.path))) {
            vfs_log_missing(guest_path);
            return {kStatusObjectPathNotFound, 0, nullptr};
        }
    }
    int flags = want_write ? O_RDWR : O_RDONLY;
    if (!hp.exists && create) flags |= O_CREAT;
    if (truncate && hp.exists && !hp.is_dir) flags |= O_TRUNC;
    if (hp.is_dir) flags = O_RDONLY | O_DIRECTORY;
    int fd = ::open(hp.path.c_str(), flags, 0666);
    if (fd < 0 && want_write && hp.exists && !hp.is_dir) {
        // Asset somente-leitura: abre RO em vez de falhar o startup.
        fd = ::open(hp.path.c_str(), O_RDONLY);
        if (fd >= 0)
            std::fprintf(stderr, "GUEST_FILE_READONLY %s\n", guest_path.c_str());
    }
    if (fd < 0) {
        if (errno == ENOENT) vfs_log_missing(guest_path);
        std::fprintf(stderr, "GUEST_FILE_OPEN_FAILED %s errno=%d\n",
                     guest_path.c_str(), errno);
        return {errno == EACCES ? 0xC0000022u : kStatusObjectNameNotFound,
                0, nullptr};
    }
    auto file = std::make_shared<GuestFileObject>();
    file->fd = fd;
    file->is_dir = hp.is_dir;
    file->host_path = hp.path;
    file->guest_path = guest_path;
    const uint32_t information = !hp.exists ? 2 : (truncate ? 3 : 1);
    if (vfs_open_log_count.fetch_add(1) < 500)
        std::fprintf(stderr, "GUEST_FILE_OPEN %s -> %s %s\n", guest_path.c_str(),
                     hp.path.c_str(), hp.exists ? "exists" : "created");
    return {kStatusSuccess, information, file};
}

uint32_t guest_file_handle(const std::shared_ptr<GuestFileObject>& file) {
    const uint32_t id = diagnostic_handles.insert(file);
    return encode_diagnostic_handle(id);
}

// Extrai o path de OBJECT_ATTRIBUTES {root, name_desc, attributes}.
std::optional<std::string> object_attributes_path(uint32_t obj_attr,
                                                  uint32_t& root_out) {
    uint32_t root = 0, name_desc = 0;
    if (!guest_read_u32(obj_attr, root) ||
        !guest_read_u32(obj_attr + 4, name_desc))
        return std::nullopt;
    root_out = root;
    auto name = guest_read_ansi_string(name_desc);
    if (!name) return std::nullopt;
    if (root && root != 0xFFFFFFFD) {
        // Root relativo a um diretorio aberto: prefixa o path guest dele.
        if (auto dir = get_guest_file(root))
            return dir->guest_path + "\\" + *name;
        return std::nullopt;
    }
    return name;
}

uint64_t file_time_ticks(const struct stat& st, int which) {
    // which: 0 creation(mtime aprox), 1 access, 2 write, 3 change
    const timespec ts = which == 1 ? st.st_atim :
                        which == 3 ? st.st_ctim : st.st_mtim;
    return 116444736000000000ull + uint64_t(ts.tv_sec) * 10000000ull +
           uint64_t(ts.tv_nsec) / 100;
}
bool write_file_basic(uint32_t out, const struct stat& st, bool is_dir) {
    for (int i = 0; i < 4; ++i)
        if (!guest_write_u64(out + i * 8, file_time_ticks(st, i))) return false;
    return guest_write_u32(out + 32, is_dir ? 0x10 : 0x20);  // DIRECTORY/ARCHIVE
}
} // namespace

namespace {
// ---------------- pool guest (ExAllocatePool/XamAlloc) ----------------
std::mutex pool_mutex;
std::map<uint32_t, uint64_t> pool_allocations;  // addr -> bytes reservados
uint32_t pool_allocate(uint32_t size) {
    if (!active_pages4k || !size) return 0;
    const uint64_t rounded = (uint64_t(size) + 0xFFF) & ~uint64_t(0xFFF);
    const auto addr = active_pages4k->reserve(rounded, 0x1000, true);
    if (!addr || !active_pages4k->commit(*addr, rounded)) {
        if (addr) (void)active_pages4k->release(*addr);
        return 0;
    }
    std::memset(guest_arena->base() + *addr, 0, size_t(rounded));
    std::lock_guard lock(pool_mutex);
    pool_allocations[*addr] = rounded;
    return *addr;
}
bool pool_free(uint32_t addr) {
    uint64_t size = 0;
    {
        std::lock_guard lock(pool_mutex);
        auto it = pool_allocations.find(addr);
        if (it == pool_allocations.end()) return false;
        size = it->second;
        pool_allocations.erase(it);
    }
    (void)size;
    return active_pages4k && active_pages4k->release(addr);
}

// ---------------- overlapped / enumerator vazio ----------------
// XOVERLAPPED: {u32 result; u32 length; u32 context; u32 event; ...}
void complete_overlapped(uint32_t overlapped, uint32_t result) {
    if (!overlapped) return;
    (void)guest_write_u32(overlapped, result);
    uint32_t event_handle = 0;
    if (guest_read_u32(overlapped + 12, event_handle) && event_handle) {
        if (auto ev = std::dynamic_pointer_cast<f1_thread_runtime::EventObject>(
                get_waitable(event_handle)))
            ev->set();
    }
}
// Procura um overlapped plausivel entre os args (evento conhecido em +12).
void complete_overlapped_from_args(std::initializer_list<uint32_t> args,
                                   uint32_t result) {
    for (uint32_t a : args) {
        uint32_t event_handle = 0;
        if (a && guest_read_u32(a + 12, event_handle) && event_handle &&
            get_waitable(event_handle)) {
            complete_overlapped(a, result);
            return;
        }
    }
}
struct EmptyEnumerator {};
uint32_t make_empty_enumerator() {
    const uint32_t id = diagnostic_handles.insert(
        std::make_shared<EmptyEnumerator>());
    return encode_diagnostic_handle(id);
}
bool is_empty_enumerator(uint32_t handle) {
    const uint32_t id = decode_diagnostic_handle(handle);
    return id && diagnostic_handles.get<EmptyEnumerator>(id) != nullptr;
}

// ---------------- timer ----------------
struct GuestTimer : std::enable_shared_from_this<GuestTimer> {
    std::shared_ptr<f1_thread_runtime::EventObject> event =
        std::make_shared<f1_thread_runtime::EventObject>(true, false);
    std::atomic<uint64_t> generation{0};
    std::atomic<bool> cancelled{false};
    ~GuestTimer() { cancelled = true; ++generation; }
    void arm(uint64_t delay_100ns, uint32_t period_ms) {
        const uint64_t gen = ++generation;
        cancelled = false;
        auto self = shared_from_this();
        std::thread([self, this, gen, delay_100ns, period_ms] {
            uint64_t wait = delay_100ns;
            for (;;) {
                const auto deadline = std::chrono::steady_clock::now() +
                    std::chrono::nanoseconds(wait * 100);
                while (std::chrono::steady_clock::now() < deadline) {
                    if (cancelled || generation != gen) return;
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }
                if (cancelled || generation != gen) return;
                event->set();
                if (!period_ms) return;
                wait = uint64_t(period_ms) * 10000;
            }
        }).detach();
    }
    void cancel() { cancelled = true; ++generation; event->reset(); }
};
std::shared_ptr<GuestTimer> get_guest_timer(uint32_t handle) {
    const uint32_t id = decode_diagnostic_handle(handle);
    return id ? diagnostic_handles.get<GuestTimer>(id) : nullptr;
}

// ---------------- spinlocks ----------------
struct GuestSpinLock {
    std::mutex mutex;
    std::condition_variable cv;
    uint32_t owner = 0;
};
std::mutex spinlocks_mutex;
std::unordered_map<uint32_t, std::shared_ptr<GuestSpinLock>> spinlocks;
std::shared_ptr<GuestSpinLock> spinlock_for(uint32_t addr) {
    std::lock_guard lock(spinlocks_mutex);
    auto& slot = spinlocks[addr];
    if (!slot) slot = std::make_shared<GuestSpinLock>();
    return slot;
}
void spinlock_acquire(uint32_t addr) {
    auto lock_obj = spinlock_for(addr);
    const uint32_t tid = f1_thread_runtime::GuestThread::current_thread_id();
    std::unique_lock lock(lock_obj->mutex);
    if (lock_obj->owner == tid) {
        // Spinlock nao e recursivo; re-aquisicao travaria o guest p/ sempre.
        hle_stub_once("spinlock-recursive");
        return;
    }
    lock_obj->cv.wait(lock, [&] { return lock_obj->owner == 0; });
    lock_obj->owner = tid;
}
void spinlock_release(uint32_t addr) {
    auto lock_obj = spinlock_for(addr);
    const uint32_t tid = f1_thread_runtime::GuestThread::current_thread_id();
    {
        std::lock_guard lock(lock_obj->mutex);
        if (lock_obj->owner != tid) return;
        lock_obj->owner = 0;
    }
    lock_obj->cv.notify_one();
}

// ---------------- SHA contexts (host-side por endereco guest) ----------------
std::mutex sha_mutex;
std::map<uint32_t, guest_hle_pure::Sha1> sha1_ctx;
std::map<uint32_t, guest_hle_pure::Sha256> sha256_ctx;
std::map<uint32_t, guest_hle_pure::Sha512> sha512_ctx;
bool guest_span_readable(uint32_t addr, uint32_t len) {
    return guest_arena && addr && len &&
           guest_arena->is_accessible(addr, len, PROT_READ);
}

// ---------------- printf guest (args em r3..r10) ----------------
// Subconjunto: %d %i %u %x %X %o %c %s %f %e %g %% com flags/largura/
// precisao numericas e ll/l/h. Args alem dos registradores: HLE_STUB.
struct GuestVarArgs {
    PPCContext& ctx;
    int next_reg;  // indice a partir de r3
    uint32_t next_u32() {
        PPCRegister* regs[8] = {&ctx.r3, &ctx.r4, &ctx.r5, &ctx.r6,
                                &ctx.r7, &ctx.r8, &ctx.r9, &ctx.r10};
        if (next_reg >= 8) { hle_stub_once("printf-stack-args"); return 0; }
        return regs[next_reg++]->u32;
    }
    uint64_t next_u64() {  // PPC32: par de registradores (hi, lo)
        if (next_reg % 2) ++next_reg;
        const uint64_t hi = next_u32();
        return (hi << 32) | next_u32();
    }
    double next_double() {
        // Xenon varargs: double vai nos registradores inteiros (par) e f1..
        const uint64_t bits = next_u64();
        double d;
        std::memcpy(&d, &bits, 8);
        return d;
    }
};
std::string guest_format(const std::string& fmt, GuestVarArgs& args) {
    std::string out;
    for (size_t i = 0; i < fmt.size(); ++i) {
        if (fmt[i] != '%') { out += fmt[i]; continue; }
        size_t j = i + 1;
        if (j < fmt.size() && fmt[j] == '%') { out += '%'; i = j; continue; }
        std::string spec = "%";
        while (j < fmt.size() && std::strchr("-+ #0", fmt[j])) spec += fmt[j++];
        if (j < fmt.size() && fmt[j] == '*') { spec += std::to_string(int32_t(args.next_u32())); ++j; }
        while (j < fmt.size() && std::isdigit((unsigned char)fmt[j])) spec += fmt[j++];
        if (j < fmt.size() && fmt[j] == '.') {
            spec += fmt[j++];
            if (j < fmt.size() && fmt[j] == '*') { spec += std::to_string(int32_t(args.next_u32())); ++j; }
            while (j < fmt.size() && std::isdigit((unsigned char)fmt[j])) spec += fmt[j++];
        }
        int length = 0;  // 0=int 1=long 2=llong
        while (j < fmt.size() && (fmt[j] == 'l' || fmt[j] == 'h' || fmt[j] == 'z')) {
            if (fmt[j] == 'l') ++length;
            ++j;
        }
        if (j >= fmt.size()) break;
        const char conv = fmt[j];
        i = j;
        char buf[512];
        auto emit = [&](const std::string& host_spec, auto value) {
            std::snprintf(buf, sizeof(buf), host_spec.c_str(), value);
            out += buf;
        };
        switch (conv) {
            case 'd': case 'i':
                if (length >= 2) emit(spec + "lld", (long long)args.next_u64());
                else emit(spec + "d", int32_t(args.next_u32()));
                break;
            case 'u': case 'x': case 'X': case 'o':
                if (length >= 2) emit(spec + "ll" + conv, (unsigned long long)args.next_u64());
                else emit(spec + conv, args.next_u32());
                break;
            case 'c': emit(spec + "c", int(args.next_u32() & 0xFF)); break;
            case 's': {
                auto s = guest_read_cstr(args.next_u32(), 4096);
                emit(spec + "s", s ? s->c_str() : "(null)");
                break;
            }
            case 'f': case 'e': case 'E': case 'g': case 'G':
                emit(spec + conv, args.next_double());
                break;
            case 'p': emit(spec + "x", args.next_u32()); break;
            default:
                hle_stub_once("printf-conversion");
                out += '%'; out += conv;
                break;
        }
    }
    return out;
}
} // namespace

// The XEX contains this exact two-instruction indirect-call target outside the
// generated function map: li r3,0; blr. Preserve its decoded return semantics.
static PPC_FUNC(f1_guest_82c5ce38) {
    ctx.r3.u64 = 0;
}

// 0x82C5CEF0 selects table index 5; that entry reaches 0x82C5CF08,
// whose decoded body returns 0x2D0.
static PPC_FUNC(f1_guest_82c5cef0) {
    ctx.r3.u64 = 0x2D0;
}

static PPC_FUNC(f1_xam_unimplemented_export) {
    // v194: stub nomeado retornando sucesso vazio; antes _Exit(78).
    hle_stub_once("f1_xam_unimplemented_export");
    std::fprintf(stderr, "HLE_STUB f1_xam_unimplemented_export lr=0x%08llx -> 0\n",
        static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}

static PPC_FUNC(f1_xam_party_get_user_list) {
    // v194: stub nomeado retornando sucesso vazio; antes _Exit(78).
    hle_stub_once("f1_xam_party_get_user_list");
    std::fprintf(stderr, "HLE_STUB f1_xam_party_get_user_list lr=0x%08llx -> 0\n",
        static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}

static PPC_FUNC(f1_xam_party_set_custom_data) {
    // v194: stub nomeado retornando sucesso vazio; antes _Exit(78).
    hle_stub_once("f1_xam_party_set_custom_data");
    std::fprintf(stderr, "HLE_STUB f1_xam_party_set_custom_data lr=0x%08llx -> 0\n",
        static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}

static PPC_FUNC(f1_xam_party_send_game_invites) {
    // v194: stub nomeado retornando sucesso vazio; antes _Exit(78).
    hle_stub_once("f1_xam_party_send_game_invites");
    std::fprintf(stderr, "HLE_STUB f1_xam_party_send_game_invites lr=0x%08llx -> 0\n",
        static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}

void __imp__KeGetCurrentProcessType(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // Xenia initializes title processes as X_PROCTYPE_USER (1).
    ctx.r3.u64 = 1;
}

void __imp__XGetAVPack(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // Xenia's documented stub selects VGA (6), one of the game's accepted AV packs.
    ctx.r3.u64 = 6;
}

void __imp__XexCheckExecutablePrivilege(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t privilege = ctx.r3.u32;
    if (privilege >= 32) {
        std::fprintf(stderr, "Out-of-range XEX privilege index: %u\n", privilege);
        std::exit(78);
    }
    uint32_t system_flags = 0;
    const uint32_t count = guest_module::be32(header_bytes.data() + 20);
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t offset = 24 + 8 * i;
        if (guest_module::be32(header_bytes.data() + offset) == 0x00030000) {
            system_flags = guest_module::be32(header_bytes.data() + offset + 4);
            break;
        }
    }
    ctx.r3.u64 = (system_flags >> privilege) & 1;
}

static bool current_guest_kthread(PPCContext& ctx, uint32_t& address,
                                 uint32_t& apc_disable_count) {
    const uint32_t pcr = ctx.r13.u32;
    if (!guest_arena || pcr > UINT32_MAX - 0x103 ||
        !guest_arena->is_accessible(pcr + 0x100, 4, PROT_READ)) return false;
    if (!guest_arena->read_be32(pcr + 0x100, address) ||
        address > UINT32_MAX - 0xB3 ||
        !guest_arena->is_accessible(address + 0xB0, 4, PROT_READ | PROT_WRITE))
        return false;
    return guest_arena->read_be32(address + 0xB0, apc_disable_count);
}

void __imp__KeEnterCriticalRegion(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    uint32_t thread = 0, depth = 0;
    if (!current_guest_kthread(ctx, thread, depth) ||
        !guest_arena->write_be32(thread + 0xB0, depth - 1u)) {
        std::fputs("KeEnterCriticalRegion has no valid current KTHREAD\n", stderr);
        _Exit(78);
    }
}

void __imp__KeLeaveCriticalRegion(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    uint32_t thread = 0, depth = 0;
    if (!current_guest_kthread(ctx, thread, depth) ||
        !guest_arena->write_be32(thread + 0xB0, depth + 1u)) {
        std::fputs("KeLeaveCriticalRegion has no valid current KTHREAD\n", stderr);
        _Exit(78);
    }
}

// Xenia's xboxkrnl_video.cc marks both EDRAM retrain exports as stubs.
// Their defined stub result is zero; this means no retraining work is
// provided, and the caller branches to its non-retrain path.
void __imp__VdRetrainEDRAMWorker(PPCContext& ctx, uint8_t*) {
    ctx.r3.u32 = 0;
}

void __imp__VdRetrainEDRAM(PPCContext& ctx, uint8_t*) {
    ctx.r3.u32 = 0;
}

// The Xbox HSIO training block is not present in the Android host. Xenia's
// compatibility export reports this legacy training predicate as satisfied;
// this does not assert that Xbox HSIO training ran or that graphics is ready.
void __imp__VdIsHSIOTrainingSucceeded(PPCContext& ctx, uint8_t*) {
    ctx.r3.u32 = 1;
}

void __imp__RtlInitAnsiString(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t destination = ctx.r3.u32;
    const uint32_t source = ctx.r4.u32;
    if (!guest_arena || !destination ||
        !guest_arena->is_accessible(destination, 8, PROT_WRITE)) {
        std::fprintf(stderr, "RtlInitAnsiString invalid destination=0x%08x source=0x%08x\n",
                     destination, source);
        _Exit(78);
    }

    size_t source_length = 0;
    if (source && !guest_arena->c_string_length(source, 0xFFFF, source_length)) {
        std::fprintf(stderr, "RtlInitAnsiString source is not readable: 0x%08x\n", source);
        _Exit(78);
    }
    const uint16_t length = uint16_t(std::min<size_t>(source_length, 0xFFFE));
    const uint16_t maximum_length = source ? uint16_t(length + 1) : 0;
    const uint8_t descriptor[8] = {
        uint8_t(length >> 8), uint8_t(length),
        uint8_t(maximum_length >> 8), uint8_t(maximum_length),
        uint8_t(source >> 24), uint8_t(source >> 16),
        uint8_t(source >> 8), uint8_t(source)};
    if (!guest_arena->write_bytes(destination, descriptor, sizeof(descriptor))) {
        std::fprintf(stderr, "RtlInitAnsiString failed writing descriptor=0x%08x\n",
                     destination);
        _Exit(78);
    }
    std::fprintf(stderr, "RtlInitAnsiString dst=0x%08x src=0x%08x length=%u max=%u\n",
                 destination, source, unsigned(length), unsigned(maximum_length));
}

void __imp__NtQueryFullAttributesFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    constexpr uint32_t kDosDevicesRoot = 0xFFFFFFFD;
    constexpr uint32_t kStatusInvalidParameter = 0xC000000D;
    constexpr uint32_t kStatusObjectNameInvalid = 0xC0000033;
    constexpr uint32_t kStatusNoSuchFile = 0xC000000F;
    const uint32_t object_attributes = ctx.r3.u32;
    const uint32_t file_information = ctx.r4.u32;
    uint32_t root_directory = 0, name_descriptor = 0, attributes = 0;
    if (!guest_arena || !object_attributes ||
        !guest_arena->is_accessible(object_attributes, 12, PROT_READ) ||
        !guest_arena->read_be32(object_attributes, root_directory) ||
        !guest_arena->read_be32(object_attributes + 4, name_descriptor) ||
        !guest_arena->read_be32(object_attributes + 8, attributes) || !name_descriptor) {
        ctx.r3.u32 = kStatusInvalidParameter;
        std::fprintf(stderr, "NtQueryFullAttributesFile invalid OBJECT_ATTRIBUTES=0x%08x\n",
                     object_attributes);
        return;
    }
    (void)attributes;
    if (root_directory != 0 && root_directory != kDosDevicesRoot) {
        ctx.r3.u32 = 0xC0000008; // STATUS_INVALID_HANDLE
        std::fprintf(stderr, "NtQueryFullAttributesFile unsupported root handle=0x%08x\n",
                     root_directory);
        return;
    }

    uint32_t lengths = 0, path_address = 0;
    if (!guest_arena->read_be32(name_descriptor, lengths) ||
        !guest_arena->read_be32(name_descriptor + 4, path_address)) {
        ctx.r3.u32 = kStatusInvalidParameter;
        return;
    }
    const uint16_t path_length = uint16_t(lengths >> 16);
    const uint16_t path_maximum = uint16_t(lengths);
    if (path_length > path_maximum || (path_length && !path_address) ||
        (path_length && !guest_arena->is_accessible(path_address, path_length, PROT_READ))) {
        ctx.r3.u32 = kStatusInvalidParameter;
        std::fprintf(stderr, "NtQueryFullAttributesFile invalid ANSI_STRING len=%u max=%u buffer=0x%08x\n",
                     unsigned(path_length), unsigned(path_maximum), path_address);
        return;
    }
    std::string path(path_length, '\0');
    if (path_length && !guest_arena->read_bytes(path_address, path.data(), path_length)) {
        ctx.r3.u32 = kStatusInvalidParameter;
        return;
    }
    const bool valid_ascii_path = std::all_of(path.begin(), path.end(), [](unsigned char c) {
        return c > 31 && c < 127 && c != '"' && c != '+' && c != ',' &&
               c != ';' && c != '<' && c != '=' && c != '>' && c != '|';
    });
    if (!valid_ascii_path) {
        ctx.r3.u32 = kStatusObjectNameInvalid;
        std::fprintf(stderr, "NtQueryFullAttributesFile invalid path bytes\n");
        return;
    }

    // v194: VFS real. ShaderDumpxe: continua miss nomeado (device de
    // debug, nao e conteudo do jogo); game:/d:/cache:/save: resolvem.
    std::string full_path = path;
    if (root_directory && root_directory != kDosDevicesRoot) {
        ctx.r3.u32 = 0xC0000008;
        return;
    }
    auto rp = guest_hle_pure::resolve_guest_path(full_path, vfs_symbolic_links);
    if (!rp.valid) {
        vfs_log_missing(full_path);
        ctx.r3.u32 = kStatusNoSuchFile;
        return;
    }
    const HostPath hp = vfs_resolve_host(rp);
    if (!hp.exists) {
        vfs_log_missing(full_path);
        ctx.r3.u32 = kStatusNoSuchFile;
        return;
    }
    if (file_information &&
        guest_arena->is_accessible(file_information, 56, PROT_WRITE)) {
        struct stat st{};
        ::stat(hp.path.c_str(), &st);
        write_file_basic(file_information, st, hp.is_dir);
        const uint64_t eof = hp.is_dir ? 0 : uint64_t(st.st_size);
        guest_write_u64(file_information + 40, (eof + 0xFFF) & ~uint64_t(0xFFF));
        guest_write_u64(file_information + 48, eof);
    }
    ctx.r3.u32 = kStatusSuccess;
}

// The XEX hash routine uses a byte table to branch into instruction
// boundaries of sub_82EBDD1C. Preserve those guest PCs and execute the
// original generated suffix from the selected instruction onward.
static PPC_FUNC(f1_guest_hash_tail) {
    switch (ctx.ctr.u32) {
    case 0x82EBDD90: goto guest_tail_82ebdd90;
    case 0x82EBDD84: goto guest_tail_82ebdd84;
    case 0x82EBDD78: goto guest_tail_82ebdd78;
    case 0x82EBDD6C: goto guest_tail_82ebdd6c;
    case 0x82EBDD64: goto guest_tail_82ebdd64;
    case 0x82EBDD58: goto guest_tail_82ebdd58;
    case 0x82EBDD4C: goto guest_tail_82ebdd4c;
    case 0x82EBDD40: goto guest_tail_82ebdd40;
    case 0x82EBDD34: goto guest_tail_82ebdd34;
    case 0x82EBDD28: goto guest_tail_82ebdd28;
    case 0x82EBDD1C: goto guest_tail_82ebdd1c;
    default:
        std::fprintf(stderr, "Unexpected hash tail target=0x%08x\n", ctx.ctr.u32);
        _Exit(78);
    }
guest_tail_82ebdd1c:
	// lbz r8,10(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 10);
	// rotlwi r8,r8,24
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 24);
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
guest_tail_82ebdd28:
	// lbz r8,9(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 9);
	// rotlwi r8,r8,16
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 16);
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
guest_tail_82ebdd34:
	// lbz r8,8(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 8);
	// rotlwi r8,r8,8
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 8);
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
guest_tail_82ebdd40:
	// lbz r8,7(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 7);
	// rotlwi r8,r8,24
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 24);
	// add r9,r8,r9
	ctx.r9.u64 = ctx.r8.u64 + ctx.r9.u64;
guest_tail_82ebdd4c:
	// lbz r8,6(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 6);
	// rotlwi r8,r8,16
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 16);
	// add r9,r8,r9
	ctx.r9.u64 = ctx.r8.u64 + ctx.r9.u64;
guest_tail_82ebdd58:
	// lbz r8,5(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 5);
	// rotlwi r8,r8,8
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 8);
	// add r9,r8,r9
	ctx.r9.u64 = ctx.r8.u64 + ctx.r9.u64;
guest_tail_82ebdd64:
	// lbz r8,4(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 4);
	// add r9,r8,r9
	ctx.r9.u64 = ctx.r8.u64 + ctx.r9.u64;
guest_tail_82ebdd6c:
	// lbz r8,3(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 3);
	// rotlwi r8,r8,24
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 24);
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
guest_tail_82ebdd78:
	// lbz r8,2(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 2);
	// rotlwi r8,r8,16
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 16);
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
guest_tail_82ebdd84:
	// lbz r8,1(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 1);
	// rotlwi r8,r8,8
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 8);
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
guest_tail_82ebdd90:
	// lbz r8,0(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 0);
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
	// subf r11,r10,r11
	ctx.r11.s64 = ctx.r11.s64 - ctx.r10.s64;
	// rlwinm r8,r10,19,13,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 19) & 0x7FFFF;
	// subf r11,r9,r11
	ctx.r11.s64 = ctx.r11.s64 - ctx.r9.s64;
	// subf r9,r10,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r10.s64;
	// xor r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 ^ ctx.r8.u64;
	// subf r9,r11,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r11.s64;
	// rlwinm r8,r11,8,0,23
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 8) & 0xFFFFFF00;
	// xor r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 ^ ctx.r8.u64;
	// subf r10,r9,r10
	ctx.r10.s64 = ctx.r10.s64 - ctx.r9.s64;
	// rlwinm r8,r9,19,13,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 19) & 0x7FFFF;
	// subf r10,r11,r10
	ctx.r10.s64 = ctx.r10.s64 - ctx.r11.s64;
	// xor r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 ^ ctx.r8.u64;
	// subf r11,r10,r11
	ctx.r11.s64 = ctx.r11.s64 - ctx.r10.s64;
	// rlwinm r8,r10,20,12,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 20) & 0xFFFFF;
	// subf r11,r9,r11
	ctx.r11.s64 = ctx.r11.s64 - ctx.r9.s64;
	// subf r9,r10,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r10.s64;
	// xor r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 ^ ctx.r8.u64;
	// subf r9,r11,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r11.s64;
	// rlwinm r8,r11,16,0,15
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000;
	// xor r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 ^ ctx.r8.u64;
	// subf r10,r9,r10
	ctx.r10.s64 = ctx.r10.s64 - ctx.r9.s64;
	// rlwinm r8,r9,27,5,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 27) & 0x7FFFFFF;
	// subf r10,r11,r10
	ctx.r10.s64 = ctx.r10.s64 - ctx.r11.s64;
	// xor r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 ^ ctx.r8.u64;
	// subf r11,r10,r11
	ctx.r11.s64 = ctx.r11.s64 - ctx.r10.s64;
	// rlwinm r8,r10,29,3,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 29) & 0x1FFFFFFF;
	// subf r11,r9,r11
	ctx.r11.s64 = ctx.r11.s64 - ctx.r9.s64;
	// subf r9,r10,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r10.s64;
	// xor r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 ^ ctx.r8.u64;
	// subf r9,r11,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r11.s64;
	// rlwinm r8,r11,10,0,21
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 10) & 0xFFFFFC00;
	// xor r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 ^ ctx.r8.u64;
	// subf r10,r9,r10
	ctx.r10.s64 = ctx.r10.s64 - ctx.r9.s64;
	// rlwinm r9,r9,17,15,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 17) & 0x1FFFF;
	// subf r11,r11,r10
	ctx.r11.s64 = ctx.r10.s64 - ctx.r11.s64;
	// xor r3,r11,r9
	ctx.r3.u64 = ctx.r11.u64 ^ ctx.r9.u64;
	// blr 
	return;
}

void __imp__KeEnableFpuExceptions(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t enabled = ctx.r3.u32;
    if (enabled) {
        // v194: sem dispatch de excecao FP; mantem traps desligados e
        // continua (antes _Exit(78)).
        hle_stub_once("KeEnableFpuExceptions-enabled");
        std::fprintf(stderr, "HLE_STUB KeEnableFpuExceptions(enabled=1) lr=0x%08llx\n",
                     static_cast<unsigned long long>(ctx.lr));
    }
    // ARM64 FPCR.{IOE,DZE,OFE,UFE,IXE,IDE} are per-host-thread trap enables.
    // The observed title call passes false, so clear these bits and preserve
    // the rest of the thread's rounding/flush configuration.
    constexpr uint32_t kFpcrTrapEnableMask = (0x1Fu << 8) | (1u << 15);
    const uint32_t fpcr = ctx.fpscr.getcsr() & ~kFpcrTrapEnableMask;
    ctx.fpscr.csr = fpcr;
    ctx.fpscr.setcsr(fpcr);
    std::fprintf(stderr, "KeEnableFpuExceptions enabled=0 guest lr=0x%08llx\n",
                 static_cast<unsigned long long>(ctx.lr));
}

void __imp__RtlInitializeCriticalSection(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    if (!guest_arena || address > UINT32_MAX - 28 ||
        !guest_arena->is_accessible(address, 28, PROT_WRITE)) {
        std::fprintf(stderr, "Invalid RtlInitializeCriticalSection address: 0x%08x\n", address);
        std::exit(78);
    }
    // Xbox RTL_CRITICAL_SECTION is 28 bytes. Match Xenia's observed fields;
    // preserve the preinitialized dispatch size and wait-list links.
    guest_arena->base()[address] = 1; // synchronization event type
    guest_arena->base()[address + 1] = 0; // spin count / 256
    if (!guest_arena->write_be32(address + 4, 0) ||
        !guest_arena->write_be32(address + 16, UINT32_MAX) ||
        !guest_arena->write_be32(address + 20, 0) ||
        !guest_arena->write_be32(address + 24, 0)) {
        std::fprintf(stderr, "Could not initialize guest critical section at 0x%08x\n", address);
        std::exit(78);
    }
    {
        std::lock_guard lock(guest_critical_sections_mutex);
        guest_critical_sections[address] = std::make_shared<GuestCriticalSection>();
    }
}

void __imp__RtlInitializeCriticalSectionAndSpinCount(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    if (!guest_arena || address % alignof(uint32_t) || address > UINT32_MAX - 28 ||
        !guest_arena->is_accessible(address, 28, PROT_WRITE)) {
        std::fprintf(stderr,
            "Invalid RtlInitializeCriticalSectionAndSpinCount address: 0x%08x\n", address);
        std::exit(78);
    }
    const uint64_t rounded = (uint64_t(ctx.r4.u32) + 255) >> 8;
    const uint8_t spin_count_div_256 = uint8_t(std::min<uint64_t>(rounded, 255));
    guest_arena->base()[address] = 1;
    guest_arena->base()[address + 1] = spin_count_div_256;
    if (!guest_arena->write_be32(address + 4, 0) ||
        !guest_arena->write_be32(address + 16, UINT32_MAX) ||
        !guest_arena->write_be32(address + 20, 0) ||
        !guest_arena->write_be32(address + 24, 0)) {
        std::fprintf(stderr,
            "Could not initialize guest critical section at 0x%08x\n", address);
        std::exit(78);
    }
    {
        std::lock_guard lock(guest_critical_sections_mutex);
        guest_critical_sections[address] = std::make_shared<GuestCriticalSection>();
    }
    ctx.r3.u64 = 0; // STATUS_SUCCESS
}

static bool valid_critical_section(uint32_t address) {
    return guest_arena && address % alignof(uint32_t) == 0 &&
        address <= UINT32_MAX - 28 &&
        guest_arena->is_accessible(address, 28, PROT_READ | PROT_WRITE);
}

void __imp__RtlEnterCriticalSection(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    auto section = find_critical_section(address);
    if (!valid_critical_section(address) || !section) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    const uint32_t id = f1_thread_runtime::GuestThread::current_thread_id();
    section->enter(id);
    uint32_t owner = 0, recursion = 0, lock_count = 0;
    section->state(owner, recursion, lock_count);
    if (!guest_arena->write_be32(address + 16, uint32_t(lock_count)) ||
        !guest_arena->write_be32(address + 20, recursion) ||
        !guest_arena->write_be32(address + 24, owner)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    ctx.r3.u64 = 0;
}

void __imp__RtlLeaveCriticalSection(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    auto section = find_critical_section(address);
    if (!valid_critical_section(address) || !section) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t recursion = 0, lock_count = 0;
    if (!section->leave(f1_thread_runtime::GuestThread::current_thread_id(), recursion, lock_count)) {
        ctx.r3.u64 = 0xC0000046; // STATUS_MUTANT_NOT_OWNED
        return;
    }
    uint32_t owner = 0, current_recursion = 0, current_lock = 0;
    section->state(owner, current_recursion, current_lock);
    if (!guest_arena->write_be32(address + 16, uint32_t(current_lock)) ||
        !guest_arena->write_be32(address + 20, current_recursion) ||
        !guest_arena->write_be32(address + 24, owner)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    ctx.r3.u64 = 0;
}

void __imp__XexLoadImage(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t name_address = ctx.r3.u32;
    const uint32_t handle_out = ctx.r6.u32;
    char name[32]{};
    size_t length = 0;
    while (length < sizeof(name) - 1 && name_address <= UINT32_MAX - length &&
           guest_arena->is_accessible(name_address + uint32_t(length), 1, PROT_READ)) {
        name[length] = char(guest_arena->base()[name_address + length]);
        if (!name[length++]) break;
    }
    if (!length || name[length - 1] != '\0' || std::strcmp(name, "xam.xex") != 0 ||
        handle_out % alignof(uint32_t) || handle_out > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(handle_out, 4, PROT_WRITE)) {
        std::fprintf(stderr,
            "Unsupported XexLoadImage: name-address=0x%08x name=%s flags=0x%08x min-version=%u\n",
            name_address, length ? name : "<unreadable>", ctx.r4.u32, ctx.r5.u32);
        if (handle_out <= UINT32_MAX - 3 && handle_out % alignof(uint32_t) == 0 &&
            guest_arena->is_accessible(handle_out, 4, PROT_WRITE))
            (void)guest_arena->write_be32(handle_out, 0);
        ctx.r3.u64 = 0xC000000F; // STATUS_NO_SUCH_FILE / unsupported module
        return;
    }
    (void)guest_arena->write_be32(handle_out, diagnostic_xam_module);
    std::fprintf(stderr,
        "XexLoadImage resolved preloaded xam.xex flags=0x%08x min-version=%u -> 0x%08x\n",
        ctx.r4.u32, ctx.r5.u32, diagnostic_xam_module);
    ctx.r3.u64 = 0;
}

void __imp__XexGetModuleHandle(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t name_address = ctx.r3.u32;
    const uint32_t output = ctx.r4.u32;
    if (output % alignof(uint32_t) || output > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(output, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t module = 0;
    char name[64]{};
    size_t length = 0;
    if (!name_address) {
        module = guest_module::module; // The running XEX module.
        std::strcpy(name, "<executable>");
    } else {
        while (length < sizeof(name) - 1 && name_address <= UINT32_MAX - length &&
               guest_arena->is_accessible(name_address + uint32_t(length), 1, PROT_READ)) {
            name[length] = char(guest_arena->base()[name_address + length]);
            if (!name[length++]) break;
        }
        if (length && name[length - 1] == '\0' && std::strcmp(name, "xam.xex") == 0)
            module = diagnostic_xam_module;
        else if (length && name[length - 1] == '\0' &&
                 std::strcmp(name, "xboxkrnl.exe") == 0)
            module = diagnostic_xam_module + 0x1000;  // v194: krnl conhecido
    }
    if (!guest_arena->write_be32(output, module)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (!module) {
        std::fprintf(stderr, "XexGetModuleHandle not found name=%s address=0x%08x\n",
            length ? name : "<unreadable>", name_address);
        ctx.r3.u64 = 1168; // X_ERROR_NOT_FOUND; no module handle was fabricated.
        return;
    }
    std::fprintf(stderr, "XexGetModuleHandle name=%s -> 0x%08x\n", name, module);
    ctx.r3.u64 = 0;
}

void __imp__XexGetProcedureAddress(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t module = ctx.r3.u32;
    const uint32_t ordinal = ctx.r4.u32;
    const uint32_t output = ctx.r5.u32;
    if (output % alignof(uint32_t) || output > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(output, 4, PROT_WRITE)) {
        std::fprintf(stderr,
            "Invalid XexGetProcedureAddress output pointer: module=0x%08x ordinal=0x%08x out=0x%08x\n",
            module, ordinal, output);
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    // Clear the output before any lookup failure. Callers must still check the
    // returned error status; an unresolved export never leaves a stale target.
    (void)guest_arena->write_be32(output, 0);
    if (module != diagnostic_xam_module &&
        module != diagnostic_xam_module + 0x1000) {
        std::fprintf(stderr,
            "HLE_STUB XexGetProcedureAddress module=0x%08x ordinal=0x%08x -> trap\n",
            module, ordinal);
        (void)guest_arena->write_be32(output, xam_unimplemented_export);
        ctx.r3.u64 = 0;
        return;
    }
    uint32_t target = 0;
    if (ordinal == 0xAFF) target = xam_party_get_user_list;
    else if (ordinal == 0xB00) target = xam_party_send_game_invites;
    else if (ordinal == 0xB0B) target = xam_party_set_custom_data;
    if (!target) target = xam_unimplemented_export;
    (void)guest_arena->write_be32(output, target);
    std::fprintf(stderr, "XexGetProcedureAddress xam ordinal=0x%08x -> %s0x%08x\n",
        ordinal, target == xam_unimplemented_export ? "unimplemented trap " : "", target);
    ctx.r3.u64 = 0;
}

void __imp__XexUnloadImage(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (ctx.r3.u32 != diagnostic_xam_module) {
        ctx.r3.u64 = 0xC0000008;
        return;
    }
    // Xenia does not unload kernel modules through XexUnloadImage.
    ctx.r3.u64 = 0;
}

void __imp__ObReferenceObjectByHandle(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle = ctx.r3.u32;
    const uint32_t expected_type = ctx.r4.u32;
    const uint32_t output = ctx.r5.u32;
    if (!ex_thread_object_type_address ||
        expected_type != ex_thread_object_type_address) {
        ctx.r3.u64 = 0xC0000024; // STATUS_OBJECT_TYPE_MISMATCH
        return;
    }
    if (!output || output % 4 || output > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(output, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    std::shared_ptr<f1_thread_runtime::GuestThread> object;
    const bool current_thread_pseudo_handle = handle == 0xFFFFFFFEu;
    if (current_thread_pseudo_handle) {
        // NT's current-thread pseudo-handle resolves in the calling guest
        // thread's context; it is not an entry in the ordinary handle table.
        auto* current = f1_thread_runtime::GuestThread::current();
        if (current) {
            std::lock_guard lock(guest_threads_mutex);
            for (auto it = guest_threads.begin(); it != guest_threads.end();) {
                if (auto candidate = it->lock()) {
                    if (candidate.get() == current) {
                        object = std::move(candidate);
                        break;
                    }
                    ++it;
                } else {
                    it = guest_threads.erase(it);
                }
            }
        }
    } else {
        object = std::dynamic_pointer_cast<f1_thread_runtime::GuestThread>(
            get_waitable(handle));
    }
    if (!object) {
        const uint32_t status = decode_diagnostic_handle(handle) ?
            0xC0000024u : 0xC0000008u;
        std::fprintf(stderr,
            "ObReferenceObjectByHandle failed handle=0x%08x type=0x%08x tid=%u status=0x%08x\n",
            handle, expected_type, f1_thread_runtime::GuestThread::current_thread_id(),
            status);
        ctx.r3.u64 = status;
        return;
    }
    const auto page = active_pages4k ? active_pages4k->reserve(0x1000, 0x1000) : std::nullopt;
    if (!page || !active_pages4k->commit(*page, 0x1000)) {
        if (page) (void)active_pages4k->release(*page);
        ctx.r3.u64 = 0xC0000017;
        return;
    }
    // A guest-addressable proxy is the object identity; the handle table keeps
    // the real thread object alive for this explicit object reference.
    if (!guest_arena->write_be32(*page, 0x4F424A52) ||
        !guest_arena->write_be32(*page + 4, 0x1B) ||
        !guest_arena->write_be32(*page + 8, handle)) {
        (void)active_pages4k->release(*page);
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    {
        std::lock_guard lock(guest_object_references_mutex);
        if (!guest_object_references.emplace(*page,
                GuestObjectReference{std::move(object), *page}).second) {
            (void)active_pages4k->release(*page);
            ctx.r3.u64 = 0xC000009A;
            return;
        }
    }
    if (!guest_arena->write_be32(output, *page)) {
        std::lock_guard lock(guest_object_references_mutex);
        guest_object_references.erase(*page);
        (void)active_pages4k->release(*page);
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    std::fprintf(stderr,
        "ObReferenceObjectByHandle handle=0x%08x type=0x%08x tid=%u%s -> object=0x%08x\n",
        handle, expected_type, f1_thread_runtime::GuestThread::current_thread_id(),
        current_thread_pseudo_handle ? " current-thread-pseudo" : "", *page);
    ctx.r3.u64 = 0;
}

static std::shared_ptr<f1_thread_runtime::GuestThread> get_referenced_guest_thread(
        uint32_t address) {
    std::lock_guard lock(guest_object_references_mutex);
    const auto it = guest_object_references.find(address);
    return it == guest_object_references.end() ? nullptr :
        std::dynamic_pointer_cast<f1_thread_runtime::GuestThread>(it->second.object);
}

void __imp__KeSetBasePriorityThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto thread = get_referenced_guest_thread(ctx.r3.u32);
    if (!thread) { ctx.r3.u64 = 0xFFFFFFFFu; return; }
    const int32_t previous = thread->set_base_priority(ctx.r4.s32);
    ctx.r3.s64 = previous;
}

void __imp__KeQueryBasePriorityThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto thread = get_referenced_guest_thread(ctx.r3.u32);
    if (!thread) { ctx.r3.u64 = 0xFFFFFFFFu; return; }
    ctx.r3.s64 = thread->base_priority();
}

void __imp__KeSetAffinityThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto thread = get_referenced_guest_thread(ctx.r3.u32);
    const uint32_t mask = ctx.r4.u32;
    const uint32_t previous_address = ctx.r5.u32;
    if (!thread) { ctx.r3.u64 = 0xC0000008; return; }
    if (previous_address &&
        (previous_address % 4 || previous_address > UINT32_MAX - 3 ||
         !guest_arena->is_accessible(previous_address, 4, PROT_WRITE))) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t previous = 0;
    if (!thread->set_affinity(mask, previous)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (previous_address && !guest_arena->write_be32(previous_address, previous)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    std::fprintf(stderr,
        "KeSetAffinityThread object=0x%08x mask=0x%08x previous=0x%08x guest-cpu=%u\n",
        ctx.r3.u32, mask, previous, thread->current_cpu());
    ctx.r3.u64 = 0;
}

void __imp__ObDereferenceObject(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    if (!address) return;
    GuestObjectReference removed{};
    {
        std::lock_guard lock(guest_object_references_mutex);
        const auto it = guest_object_references.find(address);
        if (it == guest_object_references.end()) {
            std::fprintf(stderr, "ObDereferenceObject unknown guest object=0x%08x\n", address);
            std::exit(78);
        }
        removed = std::move(it->second);
        guest_object_references.erase(it);
    }
    if (!active_pages4k || !active_pages4k->release(removed.page)) {
        std::fprintf(stderr, "ObDereferenceObject failed to release proxy page=0x%08x\n",
            removed.page);
        std::exit(78);
    }
    ctx.r3.u64 = 0;
}

void __imp__NtCreateSemaphore(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t output = ctx.r3.u32;
    const uint32_t attributes = ctx.r4.u32;
    const uint32_t initial_count = ctx.r5.u32;
    const uint32_t limit = ctx.r6.u32;
    if (!output || attributes || initial_count > limit || !limit ||
        limit > uint32_t(INT32_MAX) || output % 4 || output > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(output, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    auto object = std::make_shared<f1_thread_runtime::SemaphoreObject>(initial_count, limit);
    const uint32_t id = diagnostic_handles.insert(
        std::shared_ptr<f1_thread_runtime::Waitable>(object));
    const uint32_t handle = encode_diagnostic_handle(id);
    if (!handle || !guest_arena->write_be32(output, handle)) {
        if (id) diagnostic_handles.close(id);
        ctx.r3.u64 = 0xC000009A;
        return;
    }
    std::fprintf(stderr,
        "NtCreateSemaphore initial=%u limit=%u -> handle=0x%08x\n",
        initial_count, limit, handle);
    ctx.r3.u64 = 0;
}

void __imp__NtReleaseSemaphore(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto object = std::dynamic_pointer_cast<f1_thread_runtime::SemaphoreObject>(
        get_waitable(ctx.r3.u32));
    const uint32_t adjustment = ctx.r4.u32;
    const uint32_t previous_address = ctx.r5.u32;
    if (!object) { ctx.r3.u64 = 0xC0000008; return; }
    if (previous_address &&
        !guest_arena->is_accessible(previous_address, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t previous = 0;
    const auto result = object->release(adjustment, previous);
    if (result == f1_thread_runtime::SemaphoreObject::ReleaseResult::invalid_adjustment) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (result == f1_thread_runtime::SemaphoreObject::ReleaseResult::limit_exceeded) {
        ctx.r3.u64 = 0xC0000047;
        return;
    }
    if (previous_address && !guest_arena->write_be32(previous_address, previous)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    ctx.r3.u64 = 0;
}

void __imp__NtCreateMutant(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t output = ctx.r3.u32;
    const uint32_t attributes = ctx.r4.u32;
    const uint32_t initial_owner = ctx.r5.u32;
    if (attributes || initial_owner > 1 || output % 4 || output > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(output, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    auto object = std::make_shared<f1_thread_runtime::MutantObject>(
        initial_owner ? f1_thread_runtime::GuestThread::current_thread_id() : 0);
    register_guest_mutant(object);
    const uint32_t id = diagnostic_handles.insert(
        std::shared_ptr<f1_thread_runtime::Waitable>(object));
    const uint32_t handle = encode_diagnostic_handle(id);
    if (!handle || !guest_arena->write_be32(output, handle)) {
        if (id) diagnostic_handles.close(id);
        ctx.r3.u64 = 0xC000009A;
        return;
    }
    ctx.r3.u64 = 0;
}
void __imp__NtReleaseMutant(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto object = std::dynamic_pointer_cast<f1_thread_runtime::MutantObject>(get_waitable(ctx.r3.u32));
    if (!object) { ctx.r3.u64 = 0xC0000008; return; }
    if (ctx.r4.u32 && !guest_arena->is_accessible(ctx.r4.u32, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t previous = 0;
    if (!object->release(f1_thread_runtime::GuestThread::current_thread_id(), previous)) {
        ctx.r3.u64 = 0xC0000046; // STATUS_MUTANT_NOT_OWNED
        return;
    }
    if (ctx.r4.u32 && !guest_arena->write_be32(ctx.r4.u32, previous)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    ctx.r3.u64 = 0;
}
static bool read_nt_timeout(uint32_t address, f1_thread_runtime::Clock::time_point& deadline) {
    using namespace std::chrono;
    if (!address) { deadline = f1_thread_runtime::Clock::time_point::max(); return true; }
    uint32_t high = 0, low = 0;
    if (address % 4 || address > UINT32_MAX - 7 ||
        !guest_arena->read_be32(address, high) || !guest_arena->read_be32(address + 4, low))
        return false;
    const int64_t ticks = int64_t((uint64_t(high) << 32) | low);
    if (ticks < 0) {
        const uint64_t magnitude = uint64_t(-(ticks + 1)) + 1;
        const auto now = f1_thread_runtime::Clock::now();
        const auto max_ticks = uint64_t(duration_cast<nanoseconds>(
            f1_thread_runtime::Clock::time_point::max() - now).count() / 100);
        deadline = magnitude >= max_ticks ? f1_thread_runtime::Clock::time_point::max() :
            now + nanoseconds(magnitude * 100);
        return true;
    }
    constexpr int64_t nt_epoch_ticks = 116444736000000000ll;
    const auto unix_ns = duration_cast<nanoseconds>(system_clock::now().time_since_epoch()).count();
    const int64_t now_ticks = nt_epoch_ticks + unix_ns / 100;
    if (ticks <= now_ticks) { deadline = f1_thread_runtime::Clock::now(); return true; }
    const uint64_t delta = uint64_t(ticks - now_ticks);
    const auto now = f1_thread_runtime::Clock::now();
    const auto max_ticks = uint64_t(duration_cast<nanoseconds>(
        f1_thread_runtime::Clock::time_point::max() - now).count() / 100);
    deadline = delta >= max_ticks ? f1_thread_runtime::Clock::time_point::max() :
        now + nanoseconds(delta * 100);
    return true;
}

void __imp__NtWaitForSingleObjectEx(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle = ctx.r3.u32;
    const uint32_t wait_mode = ctx.r4.u32;
    const uint32_t alertable = ctx.r5.u32;
    f1_thread_runtime::Clock::time_point deadline;
    if (wait_mode > 1 || alertable > 1 || alertable || !read_nt_timeout(ctx.r6.u32, deadline)) {
        ctx.r3.u64 = alertable ? 0xC0000002u : 0xC000000Du;
        return;
    }
    auto object = get_waitable(handle);
    if (!object) { ctx.r3.u64 = 0xC0000008; return; }
    uint32_t wait_status = 0;
    for (;;) {
        thread_checkpoint();
        const auto now = f1_thread_runtime::Clock::now();
        if (now >= deadline) {
            ctx.r3.u64 = 0x00000102; // STATUS_TIMEOUT
            return;
        }
        const auto quantum = now + std::chrono::milliseconds(25);
        const auto result = object->wait_until(std::min(deadline, quantum),
            f1_thread_runtime::GuestThread::current_thread_id(), wait_status);
        if (result == runtime_services::WaitResult::ready) {
            ctx.r3.u64 = wait_status;
            return;
        }
        if (result == runtime_services::WaitResult::stopped) {
            ctx.r3.u64 = 0xC0000002; // STATUS_NOT_IMPLEMENTED
            return;
        }
    }
}

void __imp__KeWaitForSingleObject(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t object_address = ctx.r3.u32;
    const uint32_t wait_reason = ctx.r4.u32;
    const uint32_t wait_mode = ctx.r5.u32;
    const uint32_t alertable = ctx.r6.u32;
    const uint32_t trace_tid = f1_thread_runtime::GuestThread::current_thread_id();
    if (trace_tid == 12 || trace_tid == 13) {
        const bool readable = guest_arena && guest_arena->is_accessible(
            object_address, 8, PROT_READ);
        const bool writable = guest_arena && guest_arena->is_accessible(
            object_address, 8, PROT_WRITE);
        uint8_t bytes[8]{};
        const bool bytes_read = readable && guest_arena->read_bytes(
            object_address, bytes, sizeof(bytes));
        std::fprintf(stderr,
            "TRACE_KEWAIT_ENTER tid=%u host_tid=%ld object=0x%08x reason=%u mode=%u alertable=%u timeout=0x%08x lr=0x%08llx read=%u write=%u bytes_read=%u bytes=%02x%02x%02x%02x%02x%02x%02x%02x\n",
            trace_tid, static_cast<long>(syscall(SYS_gettid)), object_address,
            wait_reason, wait_mode, alertable, ctx.r7.u32,
            static_cast<unsigned long long>(ctx.lr), unsigned(readable),
            unsigned(writable), unsigned(bytes_read), bytes[0], bytes[1], bytes[2],
            bytes[3], bytes[4], bytes[5], bytes[6], bytes[7]);
    }
    if (wait_reason > 0x1Fu || wait_mode > 1 || alertable > 1) {
        ctx.r3.u64 = 0xC000000D; // STATUS_INVALID_PARAMETER
        return;
    }
    if (alertable) {
        ctx.r3.u64 = 0xC0000002; // APC delivery is not implemented.
        return;
    }
    f1_thread_runtime::Clock::time_point deadline =
        f1_thread_runtime::Clock::time_point::max();
    if (!read_nt_timeout(ctx.r7.u32, deadline)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    std::shared_ptr<f1_thread_runtime::Waitable> object;
    {
        std::lock_guard lock(guest_object_references_mutex);
        const auto it = guest_object_references.find(object_address);
        if (it != guest_object_references.end()) object = it->second.object;
    }
    if (!object && guest_arena && object_address <= UINT32_MAX - 8 &&
        guest_arena->is_accessible(object_address, 8, PROT_READ | PROT_WRITE)) {
        std::lock_guard lock(guest_inline_events_mutex);
        auto& slot = guest_inline_events[object_address];
        if (!slot) {
            uint32_t initial_state = 0;
            if (!guest_arena->read_be32(object_address + 4, initial_state)) {
                ctx.r3.u64 = 0xC000000D;
                return;
            }
            const bool manual_reset = guest_arena->base()[object_address] != 1;
            slot = std::make_shared<f1_thread_runtime::EventObject>(
                manual_reset, initial_state != 0);
        }
        object = slot;
    }
    if (trace_tid == 12 || trace_tid == 13) {
        bool inline_identity = false;
        {
            std::lock_guard lock(guest_inline_events_mutex);
            inline_identity = guest_inline_events.find(object_address) != guest_inline_events.end();
        }
        std::fprintf(stderr,
            "TRACE_KEWAIT_RESOLVE tid=%u object=0x%08x source=%s lr=0x%08llx\n",
            trace_tid, object_address, object ? (inline_identity ? "inline-event" : "referenced-object") : "invalid",
            static_cast<unsigned long long>(ctx.lr));
    }
    if (!object) {
        if (trace_tid == 12 || trace_tid == 13) {
            std::fprintf(stderr,
                "TRACE_KEWAIT_INVALID_OBJECT tid=%u object=0x%08x lr=0x%08llx\n",
                trace_tid, object_address, static_cast<unsigned long long>(ctx.lr));
        }
        ctx.r3.u64 = 0xC0000008; // STATUS_INVALID_HANDLE
        return;
    }
    auto trace_wait_exit = [&](uint32_t status, const char* cause) {
        if (trace_tid != 12 && trace_tid != 13) return;
        const auto event = std::dynamic_pointer_cast<f1_thread_runtime::EventObject>(object);
        uint32_t guest_state = 0;
        const bool guest_state_read = guest_arena && object_address <= UINT32_MAX - 8 &&
            guest_arena->read_be32(object_address + 4, guest_state);
        std::fprintf(stderr,
            "TRACE_KEWAIT_EXIT tid=%u object=%08x cause=%s status=%08x host_object=%p host_event_signaled=%d guest_state_read=%u guest_signal=%08x lr=%08llx\n",
            trace_tid, object_address, cause, status, static_cast<void*>(object.get()),
            event ? int(event->is_set()) : -1, unsigned(guest_state_read), guest_state,
            static_cast<unsigned long long>(ctx.lr));
    };
    uint32_t wait_status = 0;
    for (;;) {
        thread_checkpoint();
        const auto now = f1_thread_runtime::Clock::now();
        if (now >= deadline) {
            ctx.r3.u64 = 0x00000102; // STATUS_TIMEOUT
            trace_wait_exit(ctx.r3.u32, "deadline");
            return;
        }
        const auto quantum = now + std::chrono::milliseconds(25);
        const auto result = object->wait_until(std::min(deadline, quantum),
            f1_thread_runtime::GuestThread::current_thread_id(), wait_status);
        if (result == runtime_services::WaitResult::ready) {
            ctx.r3.u64 = wait_status;
            trace_wait_exit(ctx.r3.u32, "ready");
            return;
        }
        if (result == runtime_services::WaitResult::stopped) {
            ctx.r3.u64 = 0xC0000002;
            trace_wait_exit(ctx.r3.u32, "stopped");
            return;
        }
    }
}

void __imp__NtClose(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (auto timer = get_guest_timer(ctx.r3.u32)) timer->cancel();
    const uint32_t id = decode_diagnostic_handle(ctx.r3.u32);
    ctx.r3.u64 = id && diagnostic_handles.close(id) ? 0 : 0xC0000008;
}

void __imp__NtResumeThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t id = decode_diagnostic_handle(ctx.r3.u32);
    auto object = id ? diagnostic_handles.get<f1_thread_runtime::Waitable>(id) : nullptr;
    auto thread = std::dynamic_pointer_cast<f1_thread_runtime::GuestThread>(object);
    if (!thread) { ctx.r3.u64 = 0xC0000008; return; }
    uint32_t previous = 0;
    if (ctx.r4.u32 && !guest_arena->is_accessible(ctx.r4.u32, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (!thread->resume(previous)) { ctx.r3.u64 = 0xC0000008; return; }
    if (ctx.r4.u32 && !guest_arena->write_be32(ctx.r4.u32, previous)) {
        // The pointer was prevalidated; failure indicates an arena invariant breach.
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    ctx.r3.u64 = 0; // NT_SUCCESS; PreviousSuspendCount is returned through r4.
}

void __imp__NtSuspendThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t id = decode_diagnostic_handle(ctx.r3.u32);
    auto object = id ? diagnostic_handles.get<f1_thread_runtime::Waitable>(id) : nullptr;
    auto thread = std::dynamic_pointer_cast<f1_thread_runtime::GuestThread>(object);
    if (!thread) { ctx.r3.u64 = 0xC0000008; return; }
    if (ctx.r4.u32 && !guest_arena->is_accessible(ctx.r4.u32, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t previous = 0;
    if (!thread->suspend(previous)) { ctx.r3.u64 = 0xC0000002; return; }
    if (ctx.r4.u32 && !guest_arena->write_be32(ctx.r4.u32, previous)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    ctx.r3.u64 = 0;
}

void __imp__NtTerminateThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t id = decode_diagnostic_handle(ctx.r3.u32);
    auto object = id ? diagnostic_handles.get<f1_thread_runtime::Waitable>(id) : nullptr;
    auto thread = std::dynamic_pointer_cast<f1_thread_runtime::GuestThread>(object);
    if (!thread) { ctx.r3.u64 = 0xC0000008; return; }
    const uint32_t status = ctx.r4.u32;
    if (!thread->terminate(status)) { ctx.r3.u64 = 0xC0000002; return; }
    if (thread.get() == f1_thread_runtime::GuestThread::current())
        throw f1_thread_runtime::GuestThread::ThreadTermination{status};
    ctx.r3.u64 = 0;
}

void __imp__ExTerminateThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto* thread = f1_thread_runtime::GuestThread::current();
    if (!thread) { ctx.r3.u64 = 0xC0000002; return; }
    throw f1_thread_runtime::GuestThread::ThreadTermination{ctx.r3.u32};
}

void __imp__RtlRaiseException(PPCContext& ctx, uint8_t*) {
    const uint32_t record = ctx.r3.u32;
    uint32_t code = 0, flags = 0, address = 0, parameter_count = 0;
    if (record % 4 || record > UINT32_MAX - 20 ||
        !guest_arena->read_be32(record, code) ||
        !guest_arena->read_be32(record + 4, flags) ||
        !guest_arena->read_be32(record + 12, address) ||
        !guest_arena->read_be32(record + 16, parameter_count) ||
        parameter_count > 15 || record > UINT32_MAX - 20 - parameter_count * 4) {
        std::fprintf(stderr, "RtlRaiseException invalid record=0x%08x thread=%u lr=0x%08llx\n",
            record, f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
        _Exit(78);
    }
    if (code == 0x406D1388u && flags == 0 && parameter_count == 4) {
        uint32_t type = 0, name_address = 0, target_thread = 0, name_flags = 0;
        if (!guest_arena->read_be32(record + 20, type) ||
            !guest_arena->read_be32(record + 24, name_address) ||
            !guest_arena->read_be32(record + 28, target_thread) ||
            !guest_arena->read_be32(record + 32, name_flags) || type != 0x1000 ||
            name_flags != 0 || (target_thread != UINT32_MAX &&
             target_thread != f1_thread_runtime::GuestThread::current_thread_id())) {
            std::fprintf(stderr,
                "Malformed MSVC thread-name exception record=0x%08x params=%u\n",
                record, parameter_count);
            _Exit(78);
        }
        char name[128]{};
        size_t length = 0;
        while (length < sizeof(name) - 1 && name_address <= UINT32_MAX - length &&
               guest_arena->is_accessible(name_address + uint32_t(length), 1, PROT_READ)) {
            name[length] = char(guest_arena->base()[name_address + length]);
            if (!name[length++]) break;
        }
        if (!length || name[length - 1] != '\0') {
            std::fprintf(stderr, "Invalid MSVC thread-name string at 0x%08x\n", name_address);
            _Exit(78);
        }
        std::fprintf(stderr, "RtlRaiseException consumed debugger thread-name notification name=%s tid=%u\n",
            name, f1_thread_runtime::GuestThread::current_thread_id());
        ctx.r3.u64 = 0;
        return;
    }
    std::fprintf(stderr,
        "RtlRaiseException unhandled record=0x%08x code=0x%08x flags=0x%08x address=0x%08x parameters=%u thread=%u lr=0x%08llx\n",
        record, code, flags, address, parameter_count,
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<unsigned long long>(ctx.lr));
    _Exit(78);
}

void __imp__ExCreateThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle_out = ctx.r3.u32;
    const uint32_t requested_stack = ctx.r4.u32;
    const uint32_t thread_id_out = ctx.r5.u32;
    const uint32_t xapi_startup = ctx.r6.u32;
    const uint32_t start_address = ctx.r7.u32;
    const uint32_t start_context = ctx.r8.u32;
    const uint32_t flags = ctx.r9.u32;
    if (handle_out % 4 || handle_out > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(handle_out, 4, PROT_WRITE) ||
        (thread_id_out && (thread_id_out % 4 || thread_id_out > UINT32_MAX - 3 ||
         !guest_arena->is_accessible(thread_id_out, 4, PROT_WRITE))) ||
        !ppc_diagnostic::valid_target(start_address) ||
        (xapi_startup && !ppc_diagnostic::valid_target(xapi_startup))) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    // The observed path uses default affinity/priority and no unknown flags.
    // Preserve real create-suspended semantics; do not pretend to implement
    // affinity or priority flags that this runtime cannot honor.
    if (flags & ~1u) { ctx.r3.u64 = 0xC0000002; return; }
    const uint32_t tid = next_guest_thread_id.fetch_add(1, std::memory_order_relaxed);
    if (!tid) { ctx.r3.u64 = 0xC000009A; return; }
    auto thread = f1_thread_runtime::GuestThread::create(*thread_services, tid,
        requested_stack, xapi_startup, start_address, start_context, flags | 1u);
    if (!thread) { ctx.r3.u64 = 0xC0000017; return; }
    {
        std::lock_guard lock(guest_threads_mutex);
        guest_threads.emplace_back(thread);
    }
    const uint32_t id = diagnostic_handles.insert(
        std::shared_ptr<f1_thread_runtime::Waitable>(thread));
    const uint32_t handle = encode_diagnostic_handle(id);
    if (!handle) {
        thread->request_termination(0xC0000120);
        ctx.r3.u64 = 0xC000009A;
        return;
    }
    if ((thread_id_out && !guest_arena->write_be32(thread_id_out, tid)) ||
        !guest_arena->write_be32(handle_out, handle)) {
        diagnostic_handles.close(id);
        thread->request_termination(0xC0000120);
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    std::fprintf(stderr,
        "ExCreateThread created tid=%u stack=0x%x entry=0x%08x startup=0x%08x context=0x%08x flags=0x%x\n",
        tid, requested_stack, start_address, xapi_startup, start_context, flags);
    if (!(flags & 1u)) {
        uint32_t previous = 0;
        if (!thread->resume(previous)) {
            diagnostic_handles.close(id);
            ctx.r3.u64 = 0xC0000002;
            return;
        }
        std::fprintf(stderr, "ExCreateThread resumed tid=%u\n", tid);
    }
    ctx.r3.u64 = 0;
}

void __imp__VdGetCurrentDisplayGamma(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t type_out = ctx.r3.u32;
    const uint32_t power_out = ctx.r4.u32;
    if (!guest_arena || !type_out || !power_out ||
        !guest_arena->is_accessible(type_out, 4, PROT_WRITE) ||
        !guest_arena->is_accessible(power_out, 4, PROT_WRITE) ||
        !guest_arena->write_be32(type_out, 1) ||
        !guest_arena->write_be32(power_out, 0x400E38E4)) { // Xenia default 2.22222233f
        std::fprintf(stderr,
            "VdGetCurrentDisplayGamma invalid outputs type=0x%08x power=0x%08x\n",
            type_out, power_out);
        _Exit(78);
    }
    std::fprintf(stderr, "VdGetCurrentDisplayGamma -> sRGB type=1 power=2.22222233\n");
}

void __imp__VdCallGraphicsNotificationRoutines(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (ctx.r3.u32 != 1) {
        hle_stub_once("VdCallGraphicsNotificationRoutines-selector");
        std::fprintf(stderr,
            "HLE_STUB VdCallGraphicsNotificationRoutines selector=%u args=0x%08x -> 0\n",
            ctx.r3.u32, ctx.r4.u32);
        ctx.r3.u64 = 0;
        return;
    }
    // Matches Xenia's documented sketchy implementation: selector 1 is accepted,
    // no notification callback is currently registered for this API, return 0.
    ctx.r3.u64 = 0;
}

void __imp__VdQueryVideoFlags(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // Derived from the same virtual 1280x720 widescreen mode as VdQueryVideoMode.
    ctx.r3.u64 = 0x3; // widescreen + width >= 1024; below 1920.
}

void __imp__VdQueryVideoMode(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t output = ctx.r3.u32;
    if (!guest_arena || (output & 3u) || output > UINT32_MAX - 47 ||
        !guest_arena->is_accessible(output, 48, PROT_WRITE)) {
        std::fprintf(stderr, "VdQueryVideoMode invalid guest output=0x%08x\n", output);
        _Exit(78);
    }
    constexpr uint32_t words[12] = {
        1280, 720, 0, 1, 1, 0x42700000, 1, 0x4A, 1, 0, 0, 0
    };
    for (uint32_t i = 0; i < 12; ++i) {
        if (!guest_arena->write_be32(output + i * 4, words[i])) {
            std::fprintf(stderr, "VdQueryVideoMode output write failed at +%u\n", i * 4);
            _Exit(78);
        }
    }
    std::fprintf(stderr, "VdQueryVideoMode -> 1280x720 progressive widescreen 60Hz NTSC\n");
}

void __imp__XGetVideoMode(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t output = ctx.r3.u32;
    if (output % 4 || output > UINT32_MAX - 47 ||
        !guest_arena->is_accessible(output, 48, PROT_WRITE)) {
        std::fprintf(stderr, "XGetVideoMode invalid guest output=0x%08x\n", output);
        std::exit(78);
    }
    // Match the runtime's explicit default Xenon mode, not the Android
    // surface dimensions. Reserved words are zero as in X_VIDEO_MODE.
    constexpr uint32_t words[12] = {
        1280, 720, 0, 1, 1, 0x42700000, 1, 0x4A, 1, 0, 0, 0
    };
    for (uint32_t i = 0; i < 12; ++i) {
        if (!guest_arena->write_be32(output + i * 4, words[i])) {
            std::fprintf(stderr, "XGetVideoMode output write failed at +%u\n", i * 4);
            std::exit(78);
        }
    }
    std::fprintf(stderr, "XGetVideoMode -> 1280x720 progressive widescreen 60Hz NTSC\n");
}

void __imp__XamUserGetSigninState(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // v194: perfil local no user 0 (1=SignedInLocally), consistente com
    // XamUserGetName/XUID/SigninInfo. Antes: 0 p/ todos + log por chamada.
    hle_stub_once("XamUserGetSigninState-local-profile");
    ctx.r3.u64 = ctx.r3.u32 == 0 ? 1 : 0;
}

void __imp__RtlNtStatusToDosError(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t source_status = ctx.r3.u32;
    uint32_t status = source_status;
    uint32_t result = 317; // ERROR_MR_MID_NOT_FOUND for unmapped statuses.
    if (!status || (status & 0x20000000u)) {
        result = status;
    } else if ((status >> 16) == 0x8007u) {
        result = status & 0xffffu;
    } else {
        if ((status & 0xf0000000u) == 0xd0000000u)
            status &= ~0x30000000u;
        switch (status) {
        case 0x00000103: result = 997; break; // STATUS_PENDING -> ERROR_IO_PENDING
        case 0xc0000004: result = 24; break;  // STATUS_INFO_LENGTH_MISMATCH
        case 0xc0000005: result = 998; break; // STATUS_ACCESS_VIOLATION
        case 0xc0000008: result = 6; break;   // STATUS_INVALID_HANDLE
        case 0xc000000d: result = 87; break;  // STATUS_INVALID_PARAMETER
        case 0xc000000f: result = 2; break;   // STATUS_NO_SUCH_FILE
        case 0xc0000017: case 0xc000009a: result = 8; break; // memory exhaustion
        case 0xc0000022: result = 5; break;   // STATUS_ACCESS_DENIED
        case 0xc0000023: result = 122; break; // STATUS_BUFFER_TOO_SMALL
        case 0xc0000033: result = 123; break; // STATUS_OBJECT_NAME_INVALID
        case 0xc0000034: result = 2; break;   // STATUS_OBJECT_NAME_NOT_FOUND
        case 0xc0000035: result = 183; break; // STATUS_OBJECT_NAME_COLLISION
        case 0xc000003a: result = 3; break;   // STATUS_OBJECT_PATH_NOT_FOUND
        case 0xc0000043: result = 32; break;  // STATUS_SHARING_VIOLATION
        case 0xc00000bb: result = 50; break;  // STATUS_NOT_SUPPORTED
        case 0xc0000120: result = 995; break; // STATUS_CANCELLED
        case 0xc0000185: result = 1117; break;// STATUS_IO_DEVICE_ERROR
        default: break;
        }
    }
    std::fprintf(stderr,
        "RtlNtStatusToDosError status=0x%08x -> %u%s\n",
        source_status, result, result == 317 ? " (unmapped status)" : "");
    ctx.r3.u64 = result;
}

void __imp__XamInputGetState(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // v194: controle conectado neutro no user 0 (antes: 1167 desconectado
    // + log a cada poll = flood e menu preso em "conecte o controle").
    // XINPUT_STATE: u32 packet, u16 buttons, u8 lt, u8 rt, i16 thumb x4.
    static std::atomic<uint32_t> packet{0};
    if (ctx.r3.u32 != 0) { ctx.r3.u64 = 1167; return; }
    const uint32_t state = ctx.r5.u32;
    if (!state || !guest_arena->is_accessible(state, 16, PROT_WRITE)) {
        ctx.r3.u64 = 87;
        return;
    }
    std::memset(guest_arena->base() + state, 0, 16);
    (void)guest_write_u32(state, packet.fetch_add(1) + 1);
    hle_stub_once("XamInputGetState-neutral-pad");
    ctx.r3.u64 = 0;
}

static std::mutex notify_startup_mutex;
static bool notify_startup_sent = false;

void __imp__XamNotifyCreateListener(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint64_t mask = (uint64_t(ctx.r3.u32) << 32) | ctx.r4.u32;
    const uint32_t max_version = std::min(ctx.r5.u32, 10u);
    auto listener = std::make_shared<f1_thread_runtime::NotifyListenerObject>(
        mask, max_version);
    const uint32_t id = diagnostic_handles.insert(
        std::shared_ptr<f1_thread_runtime::Waitable>(listener));
    const uint32_t handle = encode_diagnostic_handle(id);
    if (!handle) {
        ctx.r3.u64 = 0;
        return;
    }

    bool send_startup = false;
    if (mask & 1u) {
        std::lock_guard lock(notify_startup_mutex);
        if (!notify_startup_sent) {
            notify_startup_sent = true;
            send_startup = true;
        }
    }
    if (send_startup) {
        for (const auto& [event_id, data] : std::array<std::pair<uint32_t, uint32_t>, 8>{{
                 {0x09, 1}, {0x09, 0}, {0x0A, 1}, {0x0A, 1},
                 {0x12, 0}, {0x12, 0}, {0x13, 0}, {0x13, 0}}})
            (void)listener->enqueue(event_id, data);
    }
    std::fprintf(stderr,
        "XamNotifyCreateListener mask=0x%016llx max-version=%u -> handle=0x%08x startup=%u\n",
        static_cast<unsigned long long>(mask), max_version, handle, send_startup);
    ctx.r3.u64 = handle;
}

void __imp__XNotifyGetNext(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle = ctx.r3.u32;
    const uint32_t match_id = ctx.r4.u32;
    const uint32_t id_out = ctx.r5.u32;
    const uint32_t data_out = ctx.r6.u32;
    if (!id_out || id_out % 4 || id_out > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(id_out, 4, PROT_WRITE) ||
        (data_out && (data_out % 4 || data_out > UINT32_MAX - 3 ||
                      !guest_arena->is_accessible(data_out, 4, PROT_WRITE)))) {
        ctx.r3.u64 = 0;
        return;
    }
    auto base_waitable = get_waitable(handle);
    auto listener = std::dynamic_pointer_cast<f1_thread_runtime::NotifyListenerObject>(
        base_waitable);
    if (!listener) {
        (void)guest_arena->write_be32(id_out, 0);
        if (data_out) (void)guest_arena->write_be32(data_out, 0);
        ctx.r3.u64 = 0;
        return;
    }
    f1_thread_runtime::NotifyListenerObject::Notification notification{};
    const bool found = listener->dequeue(match_id, notification);
    if (!guest_arena->write_be32(id_out, found ? notification.id : 0) ||
        (data_out && !guest_arena->write_be32(data_out, found ? notification.data : 0))) {
        ctx.r3.u64 = 0;
        return;
    }
    ctx.r3.u64 = found ? 1 : 0;
}

void __imp__XGetGameRegion(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    ctx.r3.u64 = xex_region_mask;
    std::fprintf(stderr, "XGetGameRegion from original XEX security info -> 0x%08x\n",
        xex_region_mask);
}

void __imp__KeQueryPerformanceFrequency(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    constexpr uint64_t frequency =
        uint64_t(std::chrono::steady_clock::period::den) /
        uint64_t(std::chrono::steady_clock::period::num);
    ctx.r3.u64 = uint32_t(frequency); // Xenia returns its guest tick frequency as DWORD.
}

void __imp__NtCreateEvent(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t output = ctx.r3.u32;
    const uint32_t attributes = ctx.r4.u32;
    const uint32_t event_type = ctx.r5.u32;
    const uint32_t initial_state = ctx.r6.u32;
    if (attributes || event_type > 1 || initial_state > 1 || output % 4 ||
        output > UINT32_MAX - 3 || !guest_arena->is_accessible(output, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    auto object = std::make_shared<f1_thread_runtime::EventObject>(
        event_type == 0, initial_state != 0);
    const uint32_t id = diagnostic_handles.insert(
        std::shared_ptr<f1_thread_runtime::Waitable>(object));
    const uint32_t handle = encode_diagnostic_handle(id);
    if (!handle || !guest_arena->write_be32(output, handle)) {
        if (id) diagnostic_handles.close(id);
        ctx.r3.u64 = 0xC000009A;
        return;
    }
    std::fprintf(stderr, "NtCreateEvent type=%u initial=%u -> handle=0x%08x\n",
        event_type, initial_state, handle);
    ctx.r3.u64 = 0;
}
void __imp__NtSetEvent(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle = ctx.r3.u32;
    auto object = std::dynamic_pointer_cast<f1_thread_runtime::EventObject>(get_waitable(handle));
    if (!object) { std::fprintf(stderr, "TRACE_EVENT op=NtSetEvent handle=0x%08x status=0xc0000008 tid=%u lr=0x%08llx\n", handle, f1_thread_runtime::GuestThread::current_thread_id(), static_cast<unsigned long long>(ctx.lr)); ctx.r3.u64 = 0xC0000008; return; }
    if (ctx.r4.u32 && !guest_arena->is_accessible(ctx.r4.u32, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    const bool previous = object->set();
    if (ctx.r4.u32 && !guest_arena->write_be32(ctx.r4.u32, previous ? 1u : 0u)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    std::fprintf(stderr, "TRACE_EVENT op=NtSetEvent handle=0x%08x object=%p previous=%u signaled=%u status=0 tid=%u lr=0x%08llx\n", handle, static_cast<void*>(object.get()), previous ? 1u : 0u, object->is_set() ? 1u : 0u, f1_thread_runtime::GuestThread::current_thread_id(), static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}
void __imp__NtClearEvent(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto object = std::dynamic_pointer_cast<f1_thread_runtime::EventObject>(get_waitable(ctx.r3.u32));
    if (!object) { ctx.r3.u64 = 0xC0000008; return; }
    object->reset();
    std::fprintf(stderr, "TRACE_EVENT op=NtClearEvent handle=0x%08x status=0 tid=%u lr=0x%08llx\n", ctx.r3.u32, f1_thread_runtime::GuestThread::current_thread_id(), static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}
void __imp__KeSetEvent(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    if (address > UINT32_MAX - 7 ||
        !guest_arena->is_accessible(address, 8, PROT_READ | PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    std::shared_ptr<f1_thread_runtime::EventObject> event;
    {
        std::lock_guard lock(guest_inline_events_mutex);
        auto& slot = guest_inline_events[address];
        if (!slot) {
            uint32_t state = 0;
            if (!guest_arena->read_be32(address + 4, state)) { ctx.r3.u64 = 0xC000000D; return; }
            const bool manual = guest_arena->base()[address] != 1;
            slot = std::make_shared<f1_thread_runtime::EventObject>(manual, state != 0);
        }
        event = slot;
    }
    const bool previous = event->set();
    std::fprintf(stderr, "TRACE_EVENT op=KeSetEvent address=0x%08x previous=%u guest_state_before=0x%08x tid=%u lr=0x%08llx\n", address, previous ? 1u : 0u, guest_arena->base()[address+4]*0x1000000u | guest_arena->base()[address+5]*0x10000u | guest_arena->base()[address+6]*0x100u | guest_arena->base()[address+7], f1_thread_runtime::GuestThread::current_thread_id(), static_cast<unsigned long long>(ctx.lr));
    if (!guest_arena->write_be32(address + 4, 1)) { ctx.r3.u64 = 0xC000000D; return; }
    ctx.r3.u64 = previous ? 1 : 0;
}
void __imp__KeResetEvent(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    if (address > UINT32_MAX - 7 ||
        !guest_arena->is_accessible(address, 8, PROT_READ | PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    std::shared_ptr<f1_thread_runtime::EventObject> event;
    {
        std::lock_guard lock(guest_inline_events_mutex);
        auto& slot = guest_inline_events[address];
        if (!slot) {
            uint32_t state = 0;
            if (!guest_arena->read_be32(address + 4, state)) { ctx.r3.u64 = 0xC000000D; return; }
            const bool manual = guest_arena->base()[address] != 1;
            slot = std::make_shared<f1_thread_runtime::EventObject>(manual, state != 0);
        }
        event = slot;
    }
    const bool previous = event->reset();
    std::fprintf(stderr, "TRACE_EVENT op=KeResetEvent address=0x%08x previous=%u guest_state_before=0x%08x tid=%u lr=0x%08llx\n", address, previous ? 1u : 0u, guest_arena->base()[address+4]*0x1000000u | guest_arena->base()[address+5]*0x10000u | guest_arena->base()[address+6]*0x100u | guest_arena->base()[address+7], f1_thread_runtime::GuestThread::current_thread_id(), static_cast<unsigned long long>(ctx.lr));
    if (!guest_arena->write_be32(address + 4, 0)) { ctx.r3.u64 = 0xC000000D; return; }
    ctx.r3.u64 = previous ? 1 : 0;
}
void __imp__KeQuerySystemTime(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    if (!guest_arena || address % alignof(uint32_t) || address > UINT32_MAX - 7 ||
        !guest_arena->is_accessible(address, 8, PROT_WRITE)) {
        std::fprintf(stderr, "Invalid KeQuerySystemTime output pointer: 0x%08x\n", address);
        std::exit(78);
    }
    constexpr uint64_t nt_epoch_ticks = 116444736000000000ull;
    const auto unix_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    const uint64_t nt_ticks = nt_epoch_ticks + uint64_t(unix_ns / 100);
    if (!guest_arena->write_be32(address, uint32_t(nt_ticks >> 32)) ||
        !guest_arena->write_be32(address + 4, uint32_t(nt_ticks))) {
        std::fprintf(stderr, "Could not write KeQuerySystemTime output at 0x%08x\n", address);
        std::exit(78);
    }
}

void __imp__KeTlsAlloc(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    std::lock_guard lock(tls_slots_mutex);
    for (uint32_t slot = 0; slot < tls_slot_count; ++slot) {
        if (tls_slots[slot]) continue;
        if (!clear_tls_slot_for_all_threads(slot)) {
            ctx.r3.u64 = UINT32_MAX;
            return;
        }
        tls_slots[slot] = true;
        ctx.r3.u64 = slot;
        return;
    }
    ctx.r3.u64 = UINT32_MAX;
}

void __imp__KeTlsFree(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t slot = ctx.r3.u32;
    std::lock_guard lock(tls_slots_mutex);
    if (slot >= tls_slot_count || slot >= tls_slots.size() || !tls_slots[slot]) {
        ctx.r3.u64 = 0;
        return;
    }
    tls_slots[slot] = false;
    (void)clear_tls_slot_for_all_threads(slot);
    ctx.r3.u64 = 1;
}

void __imp__KeTlsGetValue(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t slot = ctx.r3.u32;
    std::lock_guard lock(tls_slots_mutex);
    uint32_t value = 0;
    if (slot >= tls_slot_count || slot >= tls_slots.size() || !tls_slots[slot] ||
        !guest_arena->read_be32(current_tls_dynamic_address() + slot * 4, value)) value = 0;
    ctx.r3.u64 = value;
}

void __imp__KeTlsSetValue(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t slot = ctx.r3.u32;
    const uint32_t value = ctx.r4.u32;
    std::lock_guard lock(tls_slots_mutex);
    ctx.r3.u64 = slot < tls_slot_count && slot < tls_slots.size() && tls_slots[slot] &&
        guest_arena->write_be32(current_tls_dynamic_address() + slot * 4, value) ? 1 : 0;
}

void __imp__NtAllocateVirtualMemory(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (!memory_imports) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    memory_imports->NtAllocateVirtualMemory(ctx);
}

void __imp__MmGetPhysicalAddress(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const auto physical = physical_memory
        ? physical_memory->physical_address(ctx.r3.u32, 1) : std::nullopt;
    if (!physical) {
        std::fprintf(stderr, "MmGetPhysicalAddress rejected untracked guest address 0x%08x\n",
                     ctx.r3.u32);
        ctx.r3.u64 = 0;
        return;
    }
    ctx.r3.u64 = *physical;
}

void __imp__VdInitializeRingBuffer(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (!graphics_device || ctx.r4.u32 > 23) {
        std::fprintf(stderr, "VdInitializeRingBuffer invalid device/size (phys=0x%08x log2=%u)\n",
                     ctx.r3.u32, ctx.r4.u32);
        return;
    }
    const uint32_t bytes = uint32_t{1} << (ctx.r4.u32 + 3);
    const auto guest_address = physical_memory
        ? physical_memory->guest_address_from_physical(ctx.r3.u32, bytes, true)
        : std::nullopt;
    std::string error;
    if (!guest_address || !graphics_device->initialize_ring(*guest_address,
                                                             ctx.r4.u32, error)) {
        std::fprintf(stderr, "VdInitializeRingBuffer failed: phys=0x%08x bytes=0x%x %s\n",
                     ctx.r3.u32, bytes, error.c_str());
        return;
    }
    active_guest_ring_address = *guest_address;
    active_guest_ring_bytes = bytes;
    std::fprintf(stderr,
        "VdInitializeRingBuffer phys=0x%08x guest=0x%08x bytes=0x%x log2=%u\n",
        ctx.r3.u32, *guest_address, bytes, ctx.r4.u32);
}

void __imp__VdEnableRingBufferRPtrWriteBack(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const auto guest_address = physical_memory
        ? physical_memory->guest_address_from_physical(ctx.r3.u32, 4, true)
        : std::nullopt;
    std::string error;
    if (!graphics_device || !guest_address ||
        !graphics_device->enable_rptr_writeback(*guest_address, ctx.r4.u32, error))
        std::fprintf(stderr, "VdEnableRingBufferRPtrWriteBack failed: phys=0x%08x log2=%u %s\n",
                     ctx.r3.u32, ctx.r4.u32, error.c_str());
}

void __imp__VdSetGraphicsInterruptCallback(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t callback = ctx.r3.u32;
    const uint32_t user_data = ctx.r4.u32;
    if (callback && !ppc_diagnostic::valid_target(callback)) {
        std::fprintf(stderr, "VdSetGraphicsInterruptCallback invalid target 0x%08x\n",
                     callback);
        return;
    }
    {
        std::lock_guard lock(graphics_callback_mutex);
        graphics_callback_address = callback;
    }
    if (graphics_device) {
        graphics_device->set_graphics_interrupt_dispatcher(
            callback ? std::function<void(uint32_t, uint32_t, uint32_t)>(
                dispatch_guest_graphics_interrupt) :
                std::function<void(uint32_t, uint32_t, uint32_t)>{}, user_data);
    }
}

void __imp__VdInitializeEngines(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const bool mapped_microcode = guest_arena &&
        guest_arena->is_accessible(ctx.r6.u32, 4, PROT_READ) &&
        guest_arena->is_accessible(ctx.r7.u32, 4, PROT_READ);
    std::string error;
    if (!mapped_microcode || !graphics_device ||
        !graphics_device->initialize_software_engines(ctx.r6.u32, ctx.r7.u32,
                                                       error)) {
        std::fprintf(stderr,
            "VdInitializeEngines cannot start software PM4 engines PFP=0x%08x ME=0x%08x mapped=%u: %s\n",
            ctx.r6.u32, ctx.r7.u32, mapped_microcode ? 1u : 0u,
            mapped_microcode ? error.c_str() : "guest microcode address is unreadable");
        _Exit(78);
    }
    std::fprintf(stderr,
        "VdInitializeEngines started software PM4 command engines for PFP=0x%08x ME=0x%08x; firmware is not executed, unsupported PM4 still fails\n",
        ctx.r6.u32, ctx.r7.u32);
    ctx.r3.u64 = 1;
}

void __imp__ExGetXConfigSetting(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint16_t category = uint16_t(ctx.r3.u32);
    const uint16_t setting = uint16_t(ctx.r4.u32);
    const uint32_t buffer = ctx.r5.u32;
    const uint16_t buffer_size = uint16_t(ctx.r6.u32);
    const uint32_t required_size_address = ctx.r7.u32;
    constexpr uint32_t status_invalid_category = 0xC00000EF;
    constexpr uint32_t status_invalid_setting = 0xC00000F0;
    constexpr uint32_t status_invalid_buffer = 0xC00000F1;
    constexpr uint32_t status_buffer_too_small = 0xC0000023;

    uint8_t value[4]{};
    uint16_t value_size = 0;
    uint32_t dword_value = 0;
    bool recognized_category = true;
    bool recognized_setting = true;
    if (category == 0x0002 && setting == 0x0002) {
        value_size = 4; dword_value = 0x00001000; // XCONFIG_SECURED_AV_REGION
    } else if (category == 0x0003) {
        if (setting >= 0x0001 && setting <= 0x0007) {
            value_size = 4; dword_value = 0; // timezone values (Xenia default)
        } else if (setting == 0x0009) {
            value_size = 4; dword_value = 1; // XCONFIG_USER_LANGUAGE, English default
        } else if (setting == 0x000A) {
            value_size = 4; dword_value = 0x00040000; // XCONFIG_USER_VIDEO_FLAGS
        } else if (setting == 0x000C) {
            value_size = 4; dword_value = 0; // XCONFIG_USER_RETAIL_FLAGS
        } else if (setting == 0x000E) {
            value_size = 1; value[0] = 103; // XCONFIG_USER_COUNTRY, US default
        } else {
            recognized_setting = false;
        }
    } else {
        recognized_category = false;
    }

    uint32_t status = 0;
    if (!recognized_category) status = status_invalid_category;
    else if (!recognized_setting) status = status_invalid_setting;
    else {
        if (value_size == 4) {
            value[0] = uint8_t(dword_value >> 24);
            value[1] = uint8_t(dword_value >> 16);
            value[2] = uint8_t(dword_value >> 8);
            value[3] = uint8_t(dword_value);
        }
        if (buffer) {
            if (buffer_size < value_size) {
                status = status_buffer_too_small;
            } else if (!guest_arena ||
                       !guest_arena->is_accessible(buffer, value_size, PROT_WRITE) ||
                       !guest_arena->write_bytes(buffer, value, value_size)) {
                status = status_invalid_buffer;
            }
        } else if (buffer_size) {
            status = status_invalid_buffer;
        }
    }

    if (required_size_address && guest_arena) {
        const uint8_t size_bytes[2] = {uint8_t(value_size >> 8), uint8_t(value_size)};
        if (!guest_arena->write_bytes(required_size_address, size_bytes, sizeof(size_bytes)))
            status = status_invalid_buffer;
    }
    std::fprintf(stderr,
        "ExGetXConfigSetting category=0x%04x setting=0x%04x buffer=0x%08x size=%u required=0x%08x -> status=0x%08x value_size=%u\n",
        category, setting, buffer, buffer_size, required_size_address, status, value_size);
    ctx.r3.u64 = status;
}

void __imp__KeInitializeDpc(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    const uint32_t routine = ctx.r4.u32;
    const uint32_t context = ctx.r5.u32;
    if (!guest_arena || (address & 3u) || !routine ||
        !ppc_diagnostic::valid_target(routine) ||
        !guest_arena->is_accessible(address, 32, PROT_WRITE)) {
        std::fprintf(stderr,
            "KeInitializeDpc invalid dpc=0x%08x routine=0x%08x context=0x%08x\n",
            address, routine, context);
        _Exit(78);
    }
    uint8_t bytes[32]{};
    auto put_be32 = [](uint8_t* out, uint32_t value) {
        out[0] = uint8_t(value >> 24);
        out[1] = uint8_t(value >> 16);
        out[2] = uint8_t(value >> 8);
        out[3] = uint8_t(value);
    };
    // 32-bit Xbox KDPC: type/importance/number, self-linked LIST_ENTRY,
    // DeferredRoutine, DeferredContext, two system arguments and DpcData.
    put_be32(bytes, 0x13010000u);
    put_be32(bytes + 4, address + 4);
    put_be32(bytes + 8, address + 4);
    put_be32(bytes + 12, routine);
    put_be32(bytes + 16, context);
    if (!guest_arena->write_bytes(address, bytes, sizeof(bytes))) {
        std::fprintf(stderr, "KeInitializeDpc could not write guest KDPC 0x%08x\n",
                     address);
        _Exit(78);
    }
    std::fprintf(stderr,
        "KeInitializeDpc dpc=0x%08x routine=0x%08x context=0x%08x\n",
        address, routine, context);
}

void __imp__KiApcNormalRoutineNop(PPCContext&, uint8_t*) {
    thread_checkpoint();
    // Xbox kernel export intentionally used as an empty APC normal routine.
}

void __imp__VdSetSystemCommandBufferGpuIdentifierAddress(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // Xenia also models this export as a no-op stub. The software PM4 backend
    // does not consume a system-command-buffer GPU identifier address.
    std::fprintf(stderr,
        "VdSetSystemCommandBufferGpuIdentifierAddress value=0x%08x (Xenia-compatible no-op)\n",
        ctx.r3.u32);
}

void __imp__ExRegisterTitleTerminateNotification(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    constexpr uint32_t registration_size = 16;
    const uint32_t registration = ctx.r3.u32;
    const bool create = ctx.r4.u32 != 0;
    uint32_t callback = 0;
    uint32_t priority = 0;
    if (!guest_arena || (registration & 3u) ||
        registration > UINT32_MAX - registration_size ||
        !guest_arena->is_accessible(registration, 8, PROT_READ) ||
        !guest_arena->read_be32(registration, callback) ||
        !guest_arena->read_be32(registration + 4, priority) ||
        !ppc_diagnostic::valid_target(callback)) {
        std::fprintf(stderr,
            "ExRegisterTitleTerminateNotification invalid registration=0x%08x create=%u callback=0x%08x priority=%u\n",
            registration, create ? 1u : 0u, callback, priority);
        _Exit(78);
    }
    std::lock_guard lock(title_termination_mutex);
    if (create) {
        title_termination_callbacks[callback] = priority;
    } else {
        title_termination_callbacks.erase(callback);
    }
}

void __imp__VdShutdownEngines(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (graphics_device) graphics_device->shutdown();
    ctx.r3.u64 = 0;
}

void __imp__MmFreePhysicalMemory(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t type = ctx.r3.u32;
    const uint32_t address = ctx.r4.u32;
    const auto allocation = physical_memory ? physical_memory->allocation_identity(address) : std::nullopt;
    const bool released = physical_memory && physical_memory->release(address);
    // The current title trace frees 4 KiB physical pages; this probe observes, but does not erase,
    // host event identities that might survive release/reallocation.
    if (released) trace_inline_events_in_range("free-4k-page", address, 0x1000);
    std::fprintf(stderr,
        "MmFreePhysicalMemory type=0x%08x base=0x%08x allocation_id=%s%llu -> %s\n",
        type, address, allocation ? "" : "none/", allocation ? static_cast<unsigned long long>(allocation->id) : 0ull,
        released ? "released" : "rejected (not a live tracked allocation)");
}

void __imp__MmAllocatePhysicalMemoryEx(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (!physical_memory) { ctx.r3.u64 = 0; return; }
    const uint32_t flags = ctx.r3.u32;
    const uint32_t size = ctx.r4.u32;
    const uint32_t protection = ctx.r5.u32;
    const uint32_t min_physical = ctx.r6.u32;
    const uint32_t max_physical = ctx.r7.u32;
    const uint32_t alignment = ctx.r8.u32;
    const auto address = physical_memory->allocate(flags, size, protection,
        min_physical, max_physical, alignment);
    if (address) {
        const uint64_t tracked_size = (uint64_t(size) + 0xFFFu) & ~uint64_t(0xFFFu);
        trace_inline_events_in_range("allocate", *address, tracked_size);
    }
    const auto allocation = address && physical_memory
        ? physical_memory->allocation_identity(*address) : std::nullopt;
    std::fprintf(stderr,
        "MmAllocatePhysicalMemoryEx flags=0x%08x size=0x%08x protect=0x%08x range=0x%08x-0x%08x align=0x%08x -> 0x%08x allocation_id=%s%llu\n",
        flags, size, protection, min_physical, max_physical, alignment, address.value_or(0),
        allocation ? "" : "none/", allocation ? static_cast<unsigned long long>(allocation->id) : 0ull);
    ctx.r3.u64 = address.value_or(0);
}

void __imp__NtFreeVirtualMemory(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (!memory_imports) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t freed_address = 0, freed_size = 0;
    if (guest_arena && guest_arena->read_be32(ctx.r3.u32, freed_address) &&
        guest_arena->read_be32(ctx.r4.u32, freed_size) &&
        (freed_address & ~uint32_t(0xfff)) == 0x34dfc000) {
        std::fprintf(stderr, "NtFreeVirtualMemory target-page address=0x%08x size=0x%08x type=0x%08x\n",
                     freed_address, freed_size, ctx.r5.u32);
    }
    memory_imports->NtFreeVirtualMemory(ctx);
}

void __imp__RtlImageXexHeaderField(PPCContext& ctx, uint8_t* base) {
    using namespace guest_module;
    if (ctx.r3.u32 != header) {
        std::fprintf(stderr, "Unrecognized executable header address: 0x%08x\n", ctx.r3.u32);
        std::exit(78);
    }
    const uint32_t key = ctx.r4.u32;
    const auto* bytes = base + header;
    const uint32_t count = be32(bytes + 20);
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t offset = 24 + 8 * i;
        if (be32(bytes + offset) != key) continue;
        if ((key & 0xff) == 1) {
            ctx.r3.u64 = header + offset + 4;
            return;
        }
        // v194: demais formatos guardam offset dos dados no header.
        ctx.r3.u64 = header + guest_module::be32(bytes + offset + 4);
        return;
    }
    ctx.r3.u64 = 0; // The field is absent from the real optional-header table.
}


// ================= v194: implementacoes HLE =================
// ---- File IO (antes: trap noreturn; nenhum arquivo do jogo abria) ----
void __imp__NtCreateFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle_out = ctx.r3.u32;
    const uint32_t access = ctx.r4.u32;
    uint32_t root = 0;
    auto path = object_attributes_path(ctx.r5.u32, root);
    if (!path || !guest_write_u32(handle_out, 0)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    // disposition em r10; create_options (9o arg) fica na stack guest,
    // fora dos registradores — diretorio e detectado pelo stat.
    auto result = vfs_open(*path, access, ctx.r10.u32, false);
    write_io_status(ctx.r6.u32, result.status, result.information);
    if (result.status == kStatusSuccess) {
        const uint32_t handle = guest_file_handle(result.file);
        if (!handle || !guest_write_u32(handle_out, handle)) {
            ctx.r3.u64 = 0xC000009A;
            return;
        }
    }
    ctx.r3.u64 = result.status;
}
void __imp__NtOpenFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle_out = ctx.r3.u32;
    uint32_t root = 0;
    auto path = object_attributes_path(ctx.r5.u32, root);
    if (!path || !guest_write_u32(handle_out, 0)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    const bool want_dir = (ctx.r8.u32 & 1u) != 0;  // FILE_DIRECTORY_FILE
    auto result = vfs_open(*path, ctx.r4.u32, 1 /*OPEN*/, want_dir);
    write_io_status(ctx.r6.u32, result.status, result.information);
    if (result.status == kStatusSuccess) {
        const uint32_t handle = guest_file_handle(result.file);
        if (!handle || !guest_write_u32(handle_out, handle)) {
            ctx.r3.u64 = 0xC000009A;
            return;
        }
    }
    ctx.r3.u64 = result.status;
}
static uint32_t guest_file_transfer(PPCContext& ctx, bool is_read) {
    // (handle, event, apc_routine, apc_context, iosb, buffer, length,
    //  byte_offset_ptr, key[stack]) — sincrono; evento sinalizado no fim.
    auto file = get_guest_file(ctx.r3.u32);
    const uint32_t iosb = ctx.r7.u32;
    const uint32_t buffer = ctx.r8.u32;
    const uint32_t length = ctx.r9.u32;
    if (!file || file->is_dir) {
        write_io_status(iosb, kStatusInvalidHandle, 0);
        return kStatusInvalidHandle;
    }
    if (ctx.r5.u32) hle_stub_once("file-apc-routine");
    if (length && !guest_arena->is_accessible(
            buffer, length, is_read ? PROT_WRITE : PROT_READ)) {
        write_io_status(iosb, kStatusInvalidParameter, 0);
        return kStatusInvalidParameter;
    }
    std::lock_guard lock(file->mutex);
    uint64_t offset = file->position;
    bool append = false;
    if (ctx.r10.u32) {
        uint64_t requested = 0;
        if (!guest_read_u64(ctx.r10.u32, requested)) {
            write_io_status(iosb, kStatusInvalidParameter, 0);
            return kStatusInvalidParameter;
        }
        if (requested == ~uint64_t(0) || requested == 0xFFFFFFFFull)
            append = !is_read;
        else offset = requested;
    }
    if (append) {
        struct stat st{};
        offset = ::fstat(file->fd, &st) == 0 ? uint64_t(st.st_size) : 0;
    }
    std::vector<uint8_t> bounce;
    uint8_t* host_buf = nullptr;
    if (length) {
        bounce.resize(length);
        host_buf = bounce.data();
        if (!is_read &&
            !guest_arena->read_bytes(buffer, host_buf, length)) {
            write_io_status(iosb, kStatusInvalidParameter, 0);
            return kStatusInvalidParameter;
        }
    }
    ssize_t done = 0;
    if (length) {
        done = is_read ? ::pread(file->fd, host_buf, length, off_t(offset))
                       : ::pwrite(file->fd, host_buf, length, off_t(offset));
        while (done < 0 && errno == EINTR)
            done = is_read ? ::pread(file->fd, host_buf, length, off_t(offset))
                           : ::pwrite(file->fd, host_buf, length, off_t(offset));
    }
    uint32_t status = kStatusSuccess;
    if (done < 0) status = 0xC0000185;  // STATUS_IO_DEVICE_ERROR
    else if (is_read && done == 0 && length) status = kStatusEndOfFile;
    if (done > 0) {
        file->position = offset + uint64_t(done);
        if (is_read)
            (void)guest_arena->write_bytes(buffer, host_buf, size_t(done));
    }
    write_io_status(iosb, status, done > 0 ? uint32_t(done) : 0);
    if (ctx.r4.u32) {
        if (auto ev = std::dynamic_pointer_cast<f1_thread_runtime::EventObject>(
                get_waitable(ctx.r4.u32)))
            ev->set();
    }
    return status;
}
void __imp__NtReadFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    ctx.r3.u64 = guest_file_transfer(ctx, true);
}
void __imp__NtWriteFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    ctx.r3.u64 = guest_file_transfer(ctx, false);
}
void __imp__NtReadFileScatter(PPCContext& ctx, uint8_t*) {
    hle_stub_once("NtReadFileScatter");
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__NtWriteFileGather(PPCContext& ctx, uint8_t*) {
    hle_stub_once("NtWriteFileGather");
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__NtFlushBuffersFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto file = get_guest_file(ctx.r3.u32);
    if (!file) { ctx.r3.u64 = kStatusInvalidHandle; return; }
    const int rc = file->is_dir ? 0 : ::fsync(file->fd);
    write_io_status(ctx.r4.u32, rc == 0 ? 0 : 0xC0000185, 0);
    ctx.r3.u64 = rc == 0 ? 0 : 0xC0000185;
}
void __imp__NtCancelIoFile(PPCContext& ctx, uint8_t*) {
    // IO e sincrono neste runner: nada pendente p/ cancelar.
    write_io_status(ctx.r4.u32, kStatusSuccess, 0);
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__NtDeviceIoControlFile(PPCContext& ctx, uint8_t*) {
    hle_stub_once("NtDeviceIoControlFile");
    write_io_status(ctx.r7.u32, kStatusNotSupported, 0);
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__NtDuplicateObject(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // Forma Xbox: (handle, handle_out). Duplica na mesma tabela.
    const uint32_t id = decode_diagnostic_handle(ctx.r3.u32);
    if (!id || !ctx.r4.u32) { ctx.r3.u64 = kStatusInvalidHandle; return; }
    const uint32_t new_id = diagnostic_handles.duplicate(id);
    const uint32_t handle = encode_diagnostic_handle(new_id);
    if (!handle || !guest_write_u32(ctx.r4.u32, handle)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    ctx.r3.u64 = kStatusSuccess;
}

void __imp__NtQueryInformationFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto file = get_guest_file(ctx.r3.u32);
    const uint32_t iosb = ctx.r4.u32, out = ctx.r5.u32;
    const uint32_t length = ctx.r6.u32, info_class = ctx.r7.u32;
    if (!file) { ctx.r3.u64 = kStatusInvalidHandle; return; }
    struct stat st{};
    if (::fstat(file->fd, &st) != 0) { ctx.r3.u64 = 0xC0000185; return; }
    auto need = [&](uint32_t bytes) {
        if (length < bytes) {
            write_io_status(iosb, kStatusInfoLengthMismatch, 0);
            ctx.r3.u64 = kStatusInfoLengthMismatch;
            return false;
        }
        return true;
    };
    uint32_t written = 0;
    switch (info_class) {
        case 4:  // FileBasicInformation
            if (!need(40)) return;
            write_file_basic(out, st, file->is_dir);
            written = 40;
            break;
        case 5: {  // FileStandardInformation
            if (!need(24)) return;
            const uint64_t eof = file->is_dir ? 0 : uint64_t(st.st_size);
            guest_write_u64(out, (eof + 0xFFF) & ~uint64_t(0xFFF));
            guest_write_u64(out + 8, eof);
            guest_write_u32(out + 16, 1);  // number of links
            const uint8_t tail[4] = {0, uint8_t(file->is_dir ? 1 : 0), 0, 0};
            guest_arena->write_bytes(out + 20, tail, 4);
            written = 24;
            break;
        }
        case 6:  // FileInternalInformation
            if (!need(8)) return;
            guest_write_u64(out, uint64_t(st.st_ino));
            written = 8;
            break;
        case 9: {  // FileNameInformation (nome wide)
            const std::string& name = file->guest_path;
            if (!need(4)) return;
            guest_write_u32(out, uint32_t(name.size() * 2));
            const uint32_t fit = std::min<uint32_t>(
                uint32_t(name.size()), (length - 4) / 2);
            for (uint32_t i = 0; i < fit; ++i)
                guest_write_u16(out + 4 + i * 2, uint8_t(name[i]));
            written = 4 + fit * 2;
            break;
        }
        case 14:  // FilePositionInformation
            if (!need(8)) return;
            guest_write_u64(out, file->position);
            written = 8;
            break;
        case 16:  // FileModeInformation
            if (!need(4)) return;
            guest_write_u32(out, 0);
            written = 4;
            break;
        case 17:  // FileAlignmentInformation
            if (!need(4)) return;
            guest_write_u32(out, 0);
            written = 4;
            break;
        case 34: {  // FileNetworkOpenInformation
            if (!need(56)) return;
            write_file_basic(out, st, file->is_dir);
            const uint64_t eof = file->is_dir ? 0 : uint64_t(st.st_size);
            guest_write_u64(out + 40, (eof + 0xFFF) & ~uint64_t(0xFFF));
            guest_write_u64(out + 48, eof);
            written = 56;
            break;
        }
        case 35:  // FileAttributeTagInformation
            if (!need(8)) return;
            guest_write_u32(out, file->is_dir ? 0x10 : 0x20);
            guest_write_u32(out + 4, 0);
            written = 8;
            break;
        default:
            hle_stub_once("NtQueryInformationFile-class");
            std::fprintf(stderr, "HLE_STUB NtQueryInformationFile class=%u\n",
                         info_class);
            write_io_status(iosb, kStatusNotSupported, 0);
            ctx.r3.u64 = kStatusNotSupported;
            return;
    }
    write_io_status(iosb, kStatusSuccess, written);
    ctx.r3.u64 = kStatusSuccess;
}

void __imp__NtSetInformationFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto file = get_guest_file(ctx.r3.u32);
    const uint32_t iosb = ctx.r4.u32, in = ctx.r5.u32;
    const uint32_t length = ctx.r6.u32, info_class = ctx.r7.u32;
    if (!file) { ctx.r3.u64 = kStatusInvalidHandle; return; }
    uint32_t status = kStatusSuccess;
    std::lock_guard lock(file->mutex);
    switch (info_class) {
        case 4:  // basic (tempos/atributos): aceita, nao aplica
            break;
        case 13: {  // FileDispositionInformation
            uint32_t v = 0;
            if (length >= 1 && guest_arena->is_accessible(in, 1, PROT_READ))
                file->delete_on_close = guest_arena->base()[in] != 0;
            (void)v;
            break;
        }
        case 14: {  // FilePositionInformation
            uint64_t pos = 0;
            if (length < 8 || !guest_read_u64(in, pos))
                status = kStatusInvalidParameter;
            else file->position = pos;
            break;
        }
        case 19: case 20: {  // allocation / end-of-file
            uint64_t size = 0;
            if (length < 8 || !guest_read_u64(in, size) || file->is_dir)
                status = kStatusInvalidParameter;
            else if (::ftruncate(file->fd, off_t(size)) != 0)
                status = 0xC0000185;
            break;
        }
        case 10: {  // FileRenameInformation: u8 replace, pad, u32 root,
                    // u32 name_len, nome wide
            uint32_t name_len = 0;
            if (length < 12 || !guest_read_u32(in + 8, name_len) ||
                name_len > length - 12) {
                status = kStatusInvalidParameter;
                break;
            }
            std::string name;
            for (uint32_t i = 0; i + 1 < name_len; i += 2) {
                uint32_t hi = 0;
                guest_read_u32(in + 12 + (i & ~3u), hi);
                const uint16_t ch = uint16_t(
                    guest_arena->base()[in + 12 + i] << 8 |
                    guest_arena->base()[in + 13 + i]);
                name += ch < 128 ? char(ch) : '?';
            }
            auto rp = guest_hle_pure::resolve_guest_path(
                name, vfs_symbolic_links);
            if (!rp.valid) { status = kStatusObjectPathNotFound; break; }
            const HostPath hp = vfs_resolve_host(rp);
            if (::rename(file->host_path.c_str(), hp.path.c_str()) != 0)
                status = 0xC0000185;
            else {
                file->host_path = hp.path;
                file->guest_path = name;
            }
            break;
        }
        default:
            hle_stub_once("NtSetInformationFile-class");
            std::fprintf(stderr, "HLE_STUB NtSetInformationFile class=%u\n",
                         info_class);
            status = kStatusNotSupported;
            break;
    }
    write_io_status(iosb, status, 0);
    ctx.r3.u64 = status;
}

void __imp__NtQueryVolumeInformationFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto file = get_guest_file(ctx.r3.u32);
    const uint32_t iosb = ctx.r4.u32, out = ctx.r5.u32;
    const uint32_t length = ctx.r6.u32, info_class = ctx.r7.u32;
    if (!file) { ctx.r3.u64 = kStatusInvalidHandle; return; }
    uint32_t written = 0;
    if (info_class == 3) {  // FileFsSizeInformation
        if (length < 24) { ctx.r3.u64 = kStatusInfoLengthMismatch; return; }
        struct statvfs vfs{};
        uint64_t total = 0x100000, avail = 0x80000;
        if (::statvfs(file->host_path.c_str(), &vfs) == 0 && vfs.f_bsize) {
            total = vfs.f_blocks * vfs.f_bsize / 4096;
            avail = vfs.f_bavail * vfs.f_bsize / 4096;
        }
        guest_write_u64(out, total);
        guest_write_u64(out + 8, avail);
        guest_write_u32(out + 16, 8);     // sectors per unit
        guest_write_u32(out + 20, 512);   // bytes per sector
        written = 24;
    } else if (info_class == 1) {  // FileFsVolumeInformation
        if (length < 18) { ctx.r3.u64 = kStatusInfoLengthMismatch; return; }
        guest_write_u64(out, nt_ticks_now());
        guest_write_u32(out + 8, 0x46535431);  // serial "FST1"
        guest_write_u32(out + 12, 0);          // label length
        const uint8_t tail[2] = {0, 0};
        guest_arena->write_bytes(out + 16, tail, 2);
        written = 18;
    } else if (info_class == 5) {  // FileFsAttributeInformation
        if (length < 12) { ctx.r3.u64 = kStatusInfoLengthMismatch; return; }
        guest_write_u32(out, 0x00000003);  // case-sensitive search/preserved
        guest_write_u32(out + 4, 255);     // max component length
        guest_write_u32(out + 8, 0);       // fs name length
        written = 12;
    } else {
        hle_stub_once("NtQueryVolumeInformationFile-class");
        write_io_status(iosb, kStatusNotSupported, 0);
        ctx.r3.u64 = kStatusNotSupported;
        return;
    }
    write_io_status(iosb, kStatusSuccess, written);
    ctx.r3.u64 = kStatusSuccess;
}

void __imp__NtQueryDirectoryFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (handle, event, apc, ctx, iosb, info, length, class, [stack...])
    auto file = get_guest_file(ctx.r3.u32);
    const uint32_t iosb = ctx.r7.u32, out = ctx.r8.u32;
    const uint32_t length = ctx.r9.u32, info_class = ctx.r10.u32;
    if (!file || !file->is_dir) {
        write_io_status(iosb, kStatusInvalidHandle, 0);
        ctx.r3.u64 = kStatusInvalidHandle;
        return;
    }
    std::vector<std::pair<std::string, bool>> entries;
    if (DIR* d = ::opendir(file->host_path.c_str())) {
        while (dirent* e = ::readdir(d)) {
            if (!std::strcmp(e->d_name, ".") || !std::strcmp(e->d_name, ".."))
                continue;
            bool is_dir = false;
            host_exists(file->host_path + "/" + e->d_name, &is_dir);
            entries.emplace_back(e->d_name, is_dir);
        }
        ::closedir(d);
    }
    std::sort(entries.begin(), entries.end());
    std::lock_guard lock(file->mutex);
    // header fixo por classe (sem nome): 1=64, 2=68, 3=94, 12=12
    const uint32_t header = info_class == 12 ? 12 : info_class == 2 ? 68 :
                            info_class == 3 ? 94 : 64;
    uint32_t offset = 0;
    uint32_t previous = 0;
    bool any = false;
    while (file->dir_cursor < entries.size()) {
        const auto& [name, is_dir] = entries[file->dir_cursor];
        const uint32_t entry_size = header + uint32_t(name.size()) * 2;
        const uint32_t aligned = (entry_size + 7) & ~7u;
        if (offset + aligned > length) {
            if (!any) {
                write_io_status(iosb, kStatusInfoLengthMismatch, 0);
                ctx.r3.u64 = kStatusInfoLengthMismatch;
                return;
            }
            break;
        }
        const uint32_t at = out + offset;
        struct stat st{};
        ::stat((file->host_path + "/" + name).c_str(), &st);
        guest_write_u32(at, 0);  // next offset (preenchido abaixo)
        guest_write_u32(at + 4, uint32_t(file->dir_cursor));
        if (info_class != 12) {
            for (int i = 0; i < 4; ++i)
                guest_write_u64(at + 8 + i * 8, file_time_ticks(st, i));
            const uint64_t eof = is_dir ? 0 : uint64_t(st.st_size);
            guest_write_u64(at + 40, eof);
            guest_write_u64(at + 48, (eof + 0xFFF) & ~uint64_t(0xFFF));
            guest_write_u32(at + 56, is_dir ? 0x10 : 0x20);
            guest_write_u32(at + 60, uint32_t(name.size() * 2));
        } else {
            guest_write_u32(at + 8, uint32_t(name.size() * 2));
        }
        for (size_t i = 0; i < name.size(); ++i)
            guest_write_u16(at + header + uint32_t(i) * 2, uint8_t(name[i]));
        if (any) guest_write_u32(previous, offset - previous);
        previous = at;
        offset += aligned;
        ++file->dir_cursor;
        any = true;
    }
    if (!any) {
        file->dir_cursor = 0;  // proxima chamada recomeca
        write_io_status(iosb, kStatusNoMoreFiles, 0);
        ctx.r3.u64 = kStatusNoMoreFiles;
        return;
    }
    write_io_status(iosb, kStatusSuccess, offset);
    ctx.r3.u64 = kStatusSuccess;
}

// ---- symbolic links / devices ----
void __imp__ObCreateSymbolicLink(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto link = guest_read_ansi_string(ctx.r3.u32);
    auto target = guest_read_ansi_string(ctx.r4.u32);
    if (!link || !target) { ctx.r3.u64 = kStatusInvalidParameter; return; }
    {
        std::lock_guard lock(vfs_mutex);
        vfs_symbolic_links.emplace_back(*link, *target);
    }
    std::fprintf(stderr, "GUEST_SYMLINK %s -> %s\n", link->c_str(),
                 target->c_str());
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__ObDeleteSymbolicLink(PPCContext& ctx, uint8_t*) {
    auto link = guest_read_ansi_string(ctx.r3.u32);
    if (link) {
        std::lock_guard lock(vfs_mutex);
        std::erase_if(vfs_symbolic_links, [&](const auto& p) {
            return guest_hle_pure::lower_ascii(p.first) ==
                   guest_hle_pure::lower_ascii(*link);
        });
    }
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__ObIsTitleObject(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = decode_diagnostic_handle(ctx.r3.u32) ? 1 : 0;
}
void __imp__ObReferenceObject(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__IoDismountVolume(PPCContext& ctx, uint8_t*) {
    hle_stub_once("IoDismountVolume");
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__IoDismountVolumeByFileHandle(PPCContext& ctx, uint8_t*) {
    hle_stub_once("IoDismountVolumeByFileHandle");
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__IoCheckShareAccess(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__IoSetShareAccess(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__IoRemoveShareAccess(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__IoCompleteRequest(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__IoCreateDevice(PPCContext& ctx, uint8_t*) {
    hle_stub_once("IoCreateDevice");
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__IoDeleteDevice(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__IoInvalidDeviceRequest(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__StfsCreateDevice(PPCContext& ctx, uint8_t*) {
    hle_stub_once("StfsCreateDevice");
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__StfsControlDevice(PPCContext& ctx, uint8_t*) {
    hle_stub_once("StfsControlDevice");
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__FscSetCacheElementCount(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }

// ---- timing / sync / threads ----
void __imp__KeQueryPerformanceCounter(PPCContext& ctx, uint8_t*) {
    // Nao importado pelo titulo hoje (frequencia sim); consistente com
    // KeQueryPerformanceFrequency (steady_clock, ns no Android).
    ctx.r3.u64 = monotonic_ns();
}
void __imp__KeDelayExecutionThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (wait_mode, alertable, interval_ptr i64 em 100ns; negativo=relativo)
    uint64_t raw = 0;
    if (!guest_read_u64(ctx.r5.u32, raw)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    const int64_t ticks = int64_t(raw);
    uint64_t delay_100ns = 0;
    if (ticks < 0) delay_100ns = uint64_t(-(ticks + 1)) + 1;
    else {
        const uint64_t now = nt_ticks_now();
        delay_100ns = uint64_t(ticks) > now ? uint64_t(ticks) - now : 0;
    }
    if (!delay_100ns) std::this_thread::yield();
    else std::this_thread::sleep_for(
        std::chrono::nanoseconds(delay_100ns * 100));
    thread_checkpoint();
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__NtYieldExecution(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    std::this_thread::yield();
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__KeLockL2(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__KeUnlockL2(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__KeSetCurrentProcessType(PPCContext& ctx, uint8_t*) {
    hle_stub_once("KeSetCurrentProcessType");
    ctx.r3.u64 = 0;
}
void __imp__KfAcquireSpinLock(PPCContext& ctx, uint8_t*) {
    spinlock_acquire(ctx.r3.u32);
    ctx.r3.u64 = 0;  // IRQL anterior
}
void __imp__KfReleaseSpinLock(PPCContext& ctx, uint8_t*) {
    spinlock_release(ctx.r3.u32);
    ctx.r3.u64 = 0;
}
void __imp__KeAcquireSpinLockAtRaisedIrql(PPCContext& ctx, uint8_t*) {
    spinlock_acquire(ctx.r3.u32);
    ctx.r3.u64 = 0;
}
void __imp__KeReleaseSpinLockFromRaisedIrql(PPCContext& ctx, uint8_t*) {
    spinlock_release(ctx.r3.u32);
    ctx.r3.u64 = 0;
}
void __imp__RtlTryEnterCriticalSection(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto section = find_critical_section(ctx.r3.u32);
    if (!section) { ctx.r3.u64 = 0; return; }
    const uint32_t id = f1_thread_runtime::GuestThread::current_thread_id();
    ctx.r3.u64 = section->try_enter(id) ? 1 : 0;
}
void __imp__KeInsertQueueDpc(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // KDPC: routine em +12, contexto em +16 (layout de KeInitializeDpc).
    uint32_t routine = 0, context = 0;
    if (!guest_read_u32(ctx.r3.u32 + 12, routine) ||
        !guest_read_u32(ctx.r3.u32 + 16, context) ||
        !ppc_diagnostic::valid_target(routine) || !thread_services) {
        hle_stub_once("KeInsertQueueDpc-invalid");
        ctx.r3.u64 = 0;
        return;
    }
    if (ctx.r4.u32 || ctx.r5.u32) hle_stub_once("KeInsertQueueDpc-args");
    const uint32_t tid = next_guest_thread_id.fetch_add(1);
    // r3=dpc, r4=contexto (arg1/arg2 nao cabem no dispatch atual).
    auto thread = f1_thread_runtime::GuestThread::create(
        *thread_services, tid, 0x4000, 0, routine, ctx.r3.u32, 1u, context);
    if (!thread) { ctx.r3.u64 = 0; return; }
    {
        std::lock_guard lock(guest_threads_mutex);
        guest_threads.emplace_back(thread);
    }
    uint32_t previous = 0;
    ctx.r3.u64 = thread->resume(previous) ? 1 : 0;
}
static uint32_t wait_multiple_impl(
        const std::vector<std::shared_ptr<f1_thread_runtime::Waitable>>& objects,
        bool wait_all, f1_thread_runtime::Clock::time_point deadline) {
    if (objects.empty() || objects.size() > 64) return kStatusInvalidParameter;
    const uint32_t tid = f1_thread_runtime::GuestThread::current_thread_id();
    for (;;) {
        thread_checkpoint();
        const auto now = f1_thread_runtime::Clock::now();
        size_t ready_count = 0;
        uint32_t first_ready = UINT32_MAX;
        uint32_t abandoned_index = UINT32_MAX;
        for (size_t i = 0; i < objects.size(); ++i) {
            // Peek sem consumir quando possivel (evento); os demais tipos
            // consomem no probe — aproximacao documentada no REPORT.
            bool ready = false;
            uint32_t status = 0;
            if (auto ev = std::dynamic_pointer_cast<
                    f1_thread_runtime::EventObject>(objects[i])) {
                ready = ev->is_set();
                if (ready && !wait_all) {
                    // consome auto-reset de verdade
                    uint32_t s = 0;
                    ready = objects[i]->wait_until(now, tid, s) ==
                            runtime_services::WaitResult::ready;
                }
            } else {
                ready = objects[i]->wait_until(now, tid, status) ==
                        runtime_services::WaitResult::ready;
                if (ready && status == kStatusAbandonedWait0)
                    abandoned_index = uint32_t(i);
            }
            if (ready) {
                ++ready_count;
                if (first_ready == UINT32_MAX) first_ready = uint32_t(i);
                if (!wait_all)
                    return (abandoned_index == i ? kStatusAbandonedWait0 : 0) + i;
            }
        }
        if (wait_all && ready_count == objects.size()) {
            // Consome os eventos (auto-reset) agora que todos estao prontos.
            for (auto& object : objects) {
                if (std::dynamic_pointer_cast<
                        f1_thread_runtime::EventObject>(object)) {
                    uint32_t s = 0;
                    (void)object->wait_until(now, tid, s);
                }
            }
            return abandoned_index != UINT32_MAX ? kStatusAbandonedWait0 : 0;
        }
        if (now >= deadline) return kStatusTimeout;
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}
void __imp__NtWaitForMultipleObjectsEx(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (count, handle_array, wait_type 0=all/1=any, mode, alertable, timeout)
    const uint32_t count = ctx.r3.u32;
    if (!count || count > 64 || ctx.r7.u32) {
        ctx.r3.u64 = ctx.r7.u32 ? 0xC0000002 : kStatusInvalidParameter;
        return;
    }
    std::vector<std::shared_ptr<f1_thread_runtime::Waitable>> objects;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t handle = 0;
        if (!guest_read_u32(ctx.r4.u32 + i * 4, handle)) {
            ctx.r3.u64 = kStatusInvalidParameter;
            return;
        }
        auto object = get_waitable(handle);
        if (!object) {
            if (auto timer = get_guest_timer(handle)) object = timer->event;
            else { ctx.r3.u64 = kStatusInvalidHandle; return; }
        }
        objects.push_back(object);
    }
    f1_thread_runtime::Clock::time_point deadline;
    if (!read_nt_timeout(ctx.r8.u32, deadline)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    ctx.r3.u64 = wait_multiple_impl(objects, ctx.r5.u32 == 0, deadline);
}
void __imp__KeWaitForMultipleObjects(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (count, object_array, wait_type, reason, mode, alertable, timeout)
    const uint32_t count = ctx.r3.u32;
    if (!count || count > 64 || ctx.r8.u32) {
        ctx.r3.u64 = ctx.r8.u32 ? 0xC0000002 : kStatusInvalidParameter;
        return;
    }
    std::vector<std::shared_ptr<f1_thread_runtime::Waitable>> objects;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t address = 0;
        if (!guest_read_u32(ctx.r4.u32 + i * 4, address)) {
            ctx.r3.u64 = kStatusInvalidParameter;
            return;
        }
        std::shared_ptr<f1_thread_runtime::Waitable> object;
        {
            std::lock_guard lock(guest_object_references_mutex);
            auto it = guest_object_references.find(address);
            if (it != guest_object_references.end()) object = it->second.object;
        }
        if (!object && guest_arena &&
            guest_arena->is_accessible(address, 8, PROT_READ | PROT_WRITE)) {
            std::lock_guard lock(guest_inline_events_mutex);
            auto& slot = guest_inline_events[address];
            if (!slot) {
                uint32_t state = 0;
                guest_arena->read_be32(address + 4, state);
                slot = std::make_shared<f1_thread_runtime::EventObject>(
                    guest_arena->base()[address] != 1, state != 0);
            }
            object = slot;
        }
        if (!object) { ctx.r3.u64 = kStatusInvalidHandle; return; }
        objects.push_back(object);
    }
    f1_thread_runtime::Clock::time_point deadline;
    if (!read_nt_timeout(ctx.r9.u32, deadline)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    ctx.r3.u64 = wait_multiple_impl(objects, ctx.r5.u32 == 0, deadline);
}
void __imp__NtCreateTimer(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (handle_out, attributes, timer_type 0=notification/1=sync)
    if (!guest_write_u32(ctx.r3.u32, 0)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    auto timer = std::make_shared<GuestTimer>();
    const uint32_t id = diagnostic_handles.insert(timer);
    const uint32_t handle = encode_diagnostic_handle(id);
    if (!handle || !guest_write_u32(ctx.r3.u32, handle)) {
        ctx.r3.u64 = 0xC000009A;
        return;
    }
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__NtSetTimerEx(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (handle, due_time_ptr i64 100ns, period_ms, resume?)
    auto timer = get_guest_timer(ctx.r3.u32);
    uint64_t raw = 0;
    if (!timer || !guest_read_u64(ctx.r4.u32, raw)) {
        ctx.r3.u64 = kStatusInvalidHandle;
        return;
    }
    const int64_t ticks = int64_t(raw);
    uint64_t delay = 0;
    if (ticks < 0) delay = uint64_t(-(ticks + 1)) + 1;
    else {
        const uint64_t now = nt_ticks_now();
        delay = uint64_t(ticks) > now ? uint64_t(ticks) - now : 0;
    }
    timer->event->reset();
    timer->arm(delay, ctx.r5.u32);
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__NtCancelTimer(PPCContext& ctx, uint8_t*) {
    auto timer = get_guest_timer(ctx.r3.u32);
    if (!timer) { ctx.r3.u64 = kStatusInvalidHandle; return; }
    const bool was_set = timer->event->is_set();
    timer->cancel();
    if (ctx.r4.u32) (void)guest_write_u32(ctx.r4.u32, was_set ? 1 : 0);
    ctx.r3.u64 = kStatusSuccess;
}

// ---- memoria ----
void __imp__ExAllocatePoolTypeWithTag(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    ctx.r3.u64 = pool_allocate(ctx.r3.u32);
}
void __imp__ExFreePool(PPCContext& ctx, uint8_t*) {
    if (ctx.r3.u32 && !pool_free(ctx.r3.u32))
        hle_stub_once("ExFreePool-unknown");
    ctx.r3.u64 = 0;
}
void __imp__XamAlloc(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    ctx.r3.u64 = pool_allocate(ctx.r3.u32);
}
void __imp__XamFree(PPCContext& ctx, uint8_t*) {
    if (ctx.r3.u32 && !pool_free(ctx.r3.u32))
        hle_stub_once("XamFree-unknown");
    ctx.r3.u64 = 0;
}
void __imp__MmQueryAllocationSize(PPCContext& ctx, uint8_t*) {
    std::lock_guard lock(pool_mutex);
    auto it = pool_allocations.find(ctx.r3.u32);
    ctx.r3.u64 = it != pool_allocations.end() ? uint32_t(it->second) : 0;
}
void __imp__MmQueryAddressProtect(PPCContext& ctx, uint8_t*) {
    const bool ok = guest_arena &&
        guest_arena->is_accessible(ctx.r3.u32, 1, PROT_READ);
    ctx.r3.u64 = ok ? 0x04 : 0x01;  // PAGE_READWRITE / PAGE_NOACCESS
}
void __imp__MmQueryStatistics(PPCContext& ctx, uint8_t*) {
    hle_stub_once("MmQueryStatistics");
    // Zera a estrutura (tamanho nao documentado; 0x60 cobre o uso comum).
    if (ctx.r3.u32 && guest_arena->is_accessible(ctx.r3.u32, 0x60, PROT_WRITE))
        std::memset(guest_arena->base() + ctx.r3.u32, 0, 0x60);
    ctx.r3.u64 = 0;
}
void __imp__MmMapIoSpace(PPCContext& ctx, uint8_t*) {
    hle_stub_once("MmMapIoSpace");
    // Alias fisico A0000000 cobre 512 MiB (arena ja mapeia).
    ctx.r3.u64 = ctx.r3.u32 < 0x20000000 ? 0xA0000000u | ctx.r3.u32 : 0;
}
void __imp__MmSetAddressProtect(PPCContext& ctx, uint8_t*) {
    hle_stub_once("MmSetAddressProtect");
    ctx.r3.u64 = 0;
}
void __imp__NtQueryVirtualMemory(PPCContext& ctx, uint8_t*) {
    hle_stub_once("NtQueryVirtualMemory");
    ctx.r3.u64 = kStatusNotSupported;
}

// ---- video / present ----
void __imp__VdSwap(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // Fronteira de apresentacao do guest. Antes era trap noreturn: o
    // titulo morria no 1o present. Pacing ~60 Hz p/ nao girar a 100%
    // nem travar esperando vsync que nunca vem; o frame real sai pelo
    // EVENT_WRITE_SHD/host blit (integration).
    static std::mutex swap_mutex;
    static std::chrono::steady_clock::time_point next_frame{};
    static std::atomic<uint64_t> swap_count{0};
    {
        std::lock_guard lock(swap_mutex);
        const auto now = std::chrono::steady_clock::now();
        if (next_frame.time_since_epoch().count() && now < next_frame)
            std::this_thread::sleep_until(next_frame);
        const auto after = std::chrono::steady_clock::now();
        next_frame = std::max(after, next_frame) +
                     std::chrono::microseconds(16667);
        if (next_frame < after) next_frame = after;
    }
    const uint64_t count = swap_count.fetch_add(1) + 1;
    if (count == 1 || count % 600 == 0)
        std::fprintf(stderr, "VD_SWAP count=%llu (pacing 60Hz)\n",
                     static_cast<unsigned long long>(count));
    ctx.r3.u64 = 0;
}
void __imp__VdPersistDisplay(PPCContext& ctx, uint8_t*) {
    hle_stub_once("VdPersistDisplay");
    ctx.r3.u64 = 0;
}
void __imp__VdSetDisplayMode(PPCContext& ctx, uint8_t*) {
    hle_stub_once("VdSetDisplayMode");
    ctx.r3.u64 = 0;
}
void __imp__VdSetDisplayModeOverride(PPCContext& ctx, uint8_t*) {
    hle_stub_once("VdSetDisplayModeOverride");
    ctx.r3.u64 = 0;
}
void __imp__VdGetCurrentDisplayInformation(PPCContext& ctx, uint8_t*) {
    hle_stub_once("VdGetCurrentDisplayInformation");
    ctx.r3.u64 = 0;
}
void __imp__VdGetSystemCommandBuffer(PPCContext& ctx, uint8_t*) {
    hle_stub_once("VdGetSystemCommandBuffer");
    if (ctx.r3.u32) (void)guest_write_u32(ctx.r3.u32, 0);
    ctx.r3.u64 = 0;
}
void __imp__VdInitializeScalerCommandBuffer(PPCContext& ctx, uint8_t*) {
    hle_stub_once("VdInitializeScalerCommandBuffer");
    ctx.r3.u64 = 0;
}
void __imp__VdEnableDisableClockGating(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;
}

// ---- audio (consome sem bloquear; sem saida de som) ----
void __imp__XAudioRegisterRenderDriverClient(PPCContext& ctx, uint8_t*) {
    // Callback de render nao e invocado (exigiria thread guest a 187 Hz);
    // o pacing fica no Submit. Audio nao bloqueia o menu.
    hle_stub_once("XAudioRegisterRenderDriverClient-callback");
    std::fprintf(stderr, "XAUDIO_REGISTER callback=0x%08x context=0x%08x\n",
                 ctx.r3.u32, ctx.r4.u32);
    ctx.r3.u64 = 0;
}
void __imp__XAudioUnregisterRenderDriverClient(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;
}
void __imp__XAudioSubmitRenderDriverFrame(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // Frame XAudio = 256 amostras @48kHz = 5,33 ms. Consome com pacing
    // p/ a thread de audio nao girar nem estourar fila.
    static std::mutex audio_mutex;
    static std::chrono::steady_clock::time_point next_frame{};
    static std::atomic<uint64_t> frame_count{0};
    {
        std::lock_guard lock(audio_mutex);
        const auto now = std::chrono::steady_clock::now();
        if (next_frame.time_since_epoch().count() && now < next_frame)
            std::this_thread::sleep_until(next_frame);
        const auto after = std::chrono::steady_clock::now();
        next_frame = std::max(after, next_frame) +
                     std::chrono::microseconds(5333);
        if (next_frame < after) next_frame = after;
    }
    const uint64_t count = frame_count.fetch_add(1) + 1;
    if (count == 1 || count % 6000 == 0)
        std::fprintf(stderr, "XAUDIO_SUBMIT count=%llu (consumido, sem som)\n",
                     static_cast<unsigned long long>(count));
    ctx.r3.u64 = 0;
}
void __imp__XAudioGetSpeakerConfig(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XAudioGetSpeakerConfig");
    if (ctx.r3.u32) (void)guest_write_u32(ctx.r3.u32, 0x00010001);
    ctx.r3.u64 = 0;
}
void __imp__XAudioEnableDucker(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
static void xaudio_float_out(PPCContext& ctx, float value) {
    uint32_t bits;
    std::memcpy(&bits, &value, 4);
    if (ctx.r3.u32) (void)guest_write_u32(ctx.r3.u32, bits);
    ctx.r3.u64 = 0;
}
void __imp__XAudioGetDuckerLevel(PPCContext& ctx, uint8_t*) {
    xaudio_float_out(ctx, 0.0f);
}
void __imp__XAudioGetDuckerThreshold(PPCContext& ctx, uint8_t*) {
    xaudio_float_out(ctx, -30.0f);
}
void __imp__XAudioGetDuckerAttackTime(PPCContext& ctx, uint8_t*) {
    xaudio_float_out(ctx, 0.0f);
}
void __imp__XAudioGetDuckerHoldTime(PPCContext& ctx, uint8_t*) {
    xaudio_float_out(ctx, 0.0f);
}
void __imp__XAudioGetDuckerReleaseTime(PPCContext& ctx, uint8_t*) {
    xaudio_float_out(ctx, 0.0f);
}
void __imp__XAudioGetVoiceCategoryVolume(PPCContext& ctx, uint8_t*) {
    // (category, float* out)
    uint32_t bits;
    const float one = 1.0f;
    std::memcpy(&bits, &one, 4);
    if (ctx.r4.u32) (void)guest_write_u32(ctx.r4.u32, bits);
    ctx.r3.u64 = 0;
}
void __imp__XMACreateContext(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XMACreateContext");
    ctx.r3.u64 = 0x80004005;  // E_FAIL: sem decoder XMA
}
void __imp__XMAReleaseContext(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamVoiceCreate(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamVoiceCreate");
    ctx.r3.u64 = 0x80004005;
}
void __imp__XamVoiceClose(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamVoiceSubmitPacket(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamVoiceHeadsetPresent(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamVoiceIsActiveProcess(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }

// ---- input / usuario / locale ----
// Perfil local unico (user 0) + controle conectado neutro: sem isso o
// menu tende a parar em "conecte o controle / faca sign-in".
constexpr uint32_t kLocalXuidHi = 0xE0000000;
constexpr uint32_t kLocalXuidLo = 0x00000001;
void __imp__XamInputGetCapabilities(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (user, flags, XINPUT_CAPABILITIES* out) — 20 bytes
    if (ctx.r3.u32 != 0) { ctx.r3.u64 = 1167; return; }
    const uint32_t out = ctx.r5.u32;
    if (!out || !guest_arena->is_accessible(out, 20, PROT_WRITE)) {
        ctx.r3.u64 = 87;  // ERROR_INVALID_PARAMETER
        return;
    }
    std::memset(guest_arena->base() + out, 0, 20);
    guest_arena->base()[out] = 1;      // type: gamepad
    guest_arena->base()[out + 1] = 1;  // subtype: gamepad
    ctx.r3.u64 = 0;
}
void __imp__XamInputSetState(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = ctx.r3.u32 == 0 ? 0 : 1167;  // rumble: aceita e ignora
}
void __imp__XamInputGetKeystrokeEx(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 1167;  // sem teclado/tecla
}
void __imp__XCustomGetLastActionPressEx(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XCustomGetLastActionPressEx");
    ctx.r3.u64 = 1167;
}
void __imp__XamGetLanguage(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 1;  // English, consistente com ExGetXConfigSetting
}
void __imp__XamUserGetName(PPCContext& ctx, uint8_t*) {
    // (user, buffer, size)
    if (ctx.r3.u32 != 0) { ctx.r3.u64 = 1167; return; }
    static constexpr char name[] = "Player 1";
    const uint32_t size = std::min<uint32_t>(ctx.r5.u32, sizeof(name));
    if (!ctx.r4.u32 || !guest_arena->is_accessible(ctx.r4.u32, size, PROT_WRITE)) {
        ctx.r3.u64 = 87;
        return;
    }
    guest_arena->write_bytes(ctx.r4.u32, name, size);
    if (size) guest_arena->base()[ctx.r4.u32 + size - 1] = 0;
    ctx.r3.u64 = 0;
}
void __imp__XamUserGetXUID(PPCContext& ctx, uint8_t*) {
    // (user, flags, u64* out) — XUID local fixo, nao e conta real.
    hle_stub_once("XamUserGetXUID-local");
    if (ctx.r3.u32 != 0) { ctx.r3.u64 = 1167; return; }
    if (!guest_write_u64(ctx.r5.u32,
                         (uint64_t(kLocalXuidHi) << 32) | kLocalXuidLo)) {
        ctx.r3.u64 = 87;
        return;
    }
    ctx.r3.u64 = 0;
}
void __imp__XamUserGetSigninInfo(PPCContext& ctx, uint8_t*) {
    // (user, flags, XUSER_SIGNIN_INFO* out)
    if (ctx.r3.u32 != 0) { ctx.r3.u64 = 1167; return; }
    const uint32_t out = ctx.r5.u32;
    if (!out || !guest_arena->is_accessible(out, 0x30, PROT_WRITE)) {
        ctx.r3.u64 = 87;
        return;
    }
    std::memset(guest_arena->base() + out, 0, 0x30);
    guest_write_u64(out, (uint64_t(kLocalXuidHi) << 32) | kLocalXuidLo);
    guest_write_u32(out + 12, 1);  // signin_state: SignedInLocally
    std::memcpy(guest_arena->base() + out + 0x20, "Player 1", 9);
    ctx.r3.u64 = 0;
}
void __imp__XamUserCheckPrivilege(PPCContext& ctx, uint8_t*) {
    // (user, privilege, BOOL* out)
    if (ctx.r5.u32) (void)guest_write_u32(ctx.r5.u32, ctx.r3.u32 == 0 ? 1 : 0);
    ctx.r3.u64 = ctx.r3.u32 == 0 ? 0 : 1167;
}
void __imp__XamUserGetAgeGroup(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamUserGetAgeGroup");
    if (ctx.r4.u32) (void)guest_write_u32(ctx.r4.u32, 3);  // adulto
    ctx.r3.u64 = ctx.r3.u32 == 0 ? 0 : 1167;
}
void __imp__XamUserAreUsersFriends(PPCContext& ctx, uint8_t*) {
    if (ctx.r5.u32) (void)guest_write_u32(ctx.r5.u32, 0);
    ctx.r3.u64 = 0;
}
void __imp__XamUserGetMembershipTierFromXUID(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;  // sem assinatura
}
void __imp__XamUserGetOnlineCountryFromXUID(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;
}
void __imp__XamUserGetDeviceContext(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamUserGetDeviceContext");
    ctx.r3.u64 = 1167;
}
void __imp__XamUserReadProfileSettings(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamUserReadProfileSettings");
    complete_overlapped_from_args({ctx.r3.u32, ctx.r4.u32, ctx.r5.u32,
        ctx.r6.u32, ctx.r7.u32, ctx.r8.u32, ctx.r9.u32, ctx.r10.u32}, 1167);
    ctx.r3.u64 = 1167;
}
void __imp__XamGetSystemVersion(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamGetSystemVersion");
    ctx.r3.u64 = 0x00020000;
}
void __imp__XamGetExecutionId(PPCContext& ctx, uint8_t*) {
    // Copia o optional header 0x00040006 (execution id) se existir.
    const uint32_t out = ctx.r3.u32;
    if (!out || !guest_arena->is_accessible(out, 24, PROT_WRITE)) {
        ctx.r3.u64 = 87;
        return;
    }
    std::memset(guest_arena->base() + out, 0, 24);
    const uint32_t count = guest_module::be32(header_bytes.data() + 20);
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t offset = 24 + 8 * i;
        if (guest_module::be32(header_bytes.data() + offset) != 0x00040006)
            continue;
        const uint32_t field_offset =
            guest_module::be32(header_bytes.data() + offset + 4);
        if (field_offset + 24 <= header_bytes.size())
            guest_arena->write_bytes(out, header_bytes.data() + field_offset, 24);
        break;
    }
    ctx.r3.u64 = 0;
}
void __imp__XNetLogonGetTitleID(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;
}

// ---- conteudo/save, enumerators, UI, overlapped ----
static uint32_t enumerator_or_error(PPCContext& ctx, const char* name) {
    // Enumerator vazio: menu ve "sem saves/itens" e continua, em vez de
    // morrer no trap. Handle gravado no ultimo arg plausivel nao e
    // determinavel p/ todas as assinaturas; devolvemos o handle em r3
    // via convencao XamCreateEnumeratorHandle e erro nas demais.
    hle_stub_once(name);
    (void)ctx;
    return 0;
}
void __imp__XamCreateEnumeratorHandle(PPCContext& ctx, uint8_t*) {
    // (buffer_size, handle_out?) — grava handle se r4 for ponteiro valido.
    const uint32_t handle = make_empty_enumerator();
    if (ctx.r4.u32 && guest_write_u32(ctx.r4.u32, handle)) {
        ctx.r3.u64 = 0;
        return;
    }
    ctx.r3.u64 = handle;
}
void __imp__XamContentCreateEnumerator(PPCContext& ctx, uint8_t*) {
    enumerator_or_error(ctx, "XamContentCreateEnumerator");
    ctx.r3.u64 = 259;  // ERROR_NO_MORE_ITEMS: sem conteudo enumerado
}
void __imp__XamUserCreateAchievementEnumerator(PPCContext& ctx, uint8_t*) {
    enumerator_or_error(ctx, "XamUserCreateAchievementEnumerator");
    ctx.r3.u64 = 259;
}
void __imp__XamUserCreateStatsEnumerator(PPCContext& ctx, uint8_t*) {
    enumerator_or_error(ctx, "XamUserCreateStatsEnumerator");
    ctx.r3.u64 = 259;
}
void __imp__XamEnumerate(PPCContext& ctx, uint8_t*) {
    // (handle, flags, buffer, size, items_returned_out, overlapped)
    if (ctx.r7.u32) (void)guest_write_u32(ctx.r7.u32, 0);
    complete_overlapped(ctx.r8.u32, 259);
    ctx.r3.u64 = is_empty_enumerator(ctx.r3.u32) ? 259 : 6;
}
void __imp__XamGetPrivateEnumStructureFromHandle(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamGetPrivateEnumStructureFromHandle");
    ctx.r3.u64 = 0;
}
void __imp__XamContentCreateEx(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (user, root_name, content_data, flags, disposition, ...) — cria o
    // diretorio do save em save/<root_name>; arquivos vem via VFS.
    hle_stub_once("XamContentCreateEx");
    auto root_name = guest_read_cstr(ctx.r4.u32, 64);
    if (root_name && !root_name->empty()) {
        const std::string clean =
            guest_hle_pure::normalize_relative(*root_name);
        if (!clean.empty())
            host_mkdir_p(vfs_roots.save + "/" + clean);
        std::fprintf(stderr, "GUEST_CONTENT_CREATE root=%s\n",
                     root_name->c_str());
    }
    complete_overlapped_from_args({ctx.r6.u32, ctx.r7.u32, ctx.r8.u32,
                                   ctx.r9.u32, ctx.r10.u32}, 0);
    ctx.r3.u64 = 0;
}
void __imp__XamContentClose(PPCContext& ctx, uint8_t*) {
    complete_overlapped_from_args({ctx.r4.u32, ctx.r5.u32}, 0);
    ctx.r3.u64 = 0;
}
void __imp__XamContentDelete(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamContentDelete");
    complete_overlapped_from_args({ctx.r5.u32, ctx.r6.u32, ctx.r7.u32}, 0);
    ctx.r3.u64 = 0;
}
void __imp__XamContentGetDeviceData(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamContentGetDeviceData");
    ctx.r3.u64 = 1167;
}
void __imp__XamContentGetDeviceState(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamContentGetDeviceState");
    complete_overlapped_from_args({ctx.r5.u32, ctx.r6.u32}, 0);
    ctx.r3.u64 = 0;  // device presente (save local)
}
void __imp__XamContentGetThumbnail(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamContentGetThumbnail");
    ctx.r3.u64 = 1167;
}
void __imp__XamContentSetThumbnail(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamContentSetThumbnail");
    ctx.r3.u64 = 0;
}
void __imp__XamGetOverlappedResult(PPCContext& ctx, uint8_t*) {
    // (overlapped, result_out, wait) — tudo completa sincrono aqui.
    uint32_t result = 0;
    guest_read_u32(ctx.r3.u32, result);
    if (ctx.r4.u32) (void)guest_write_u32(ctx.r4.u32, result);
    ctx.r3.u64 = 0;
}
static void show_ui_stub(PPCContext& ctx, const char* name) {
    // UI do sistema nao existe; cancela na hora e completa o overlapped
    // p/ o guest nao esperar evento que nunca vem.
    hle_stub_once(name);
    complete_overlapped_from_args({ctx.r3.u32, ctx.r4.u32, ctx.r5.u32,
        ctx.r6.u32, ctx.r7.u32, ctx.r8.u32, ctx.r9.u32, ctx.r10.u32},
        1223);  // ERROR_CANCELLED
    ctx.r3.u64 = 1223;
}
void __imp__XamShowSigninUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowSigninUI"); }
void __imp__XamShowDeviceSelectorUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowDeviceSelectorUI"); }
void __imp__XamShowMessageBoxUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowMessageBoxUI"); }
void __imp__XamShowMessageBoxUIEx(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowMessageBoxUIEx"); }
void __imp__XamShowKeyboardUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowKeyboardUI"); }
void __imp__XamShowAchievementsUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowAchievementsUI"); }
void __imp__XamShowFriendsUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowFriendsUI"); }
void __imp__XamShowGamerCardUIForXUID(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowGamerCardUIForXUID"); }
void __imp__XamShowMarketplaceUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowMarketplaceUI"); }
void __imp__XamShowDirtyDiscErrorUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowDirtyDiscErrorUI"); }
void __imp__XNotifyPositionUI(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamWriteGamerTile(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamWriteGamerTile");
    ctx.r3.u64 = 1167;
}
void __imp__XamTaskSchedule(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamTaskSchedule");
    ctx.r3.u64 = 0;
}
void __imp__XamTaskCloseHandle(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamTaskShouldExit(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamLoaderSetLaunchData(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamLoaderLaunchTitle(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamLoaderLaunchTitle");
    ctx.r3.u64 = 1167;
}
void __imp__XamLoaderTerminateTitle(PPCContext& ctx, uint8_t*) {
    std::fprintf(stderr, "HLE_STUB XamLoaderTerminateTitle: guest pediu "
                         "terminar o titulo, encerrando runner\n");
    std::fflush(stderr);
    _Exit(0);
}
void __imp__XamSessionCreateHandle(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamSessionCreateHandle");
    ctx.r3.u64 = 1167;
}
void __imp__XamSessionRefObjByHandle(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamSessionRefObjByHandle");
    ctx.r3.u64 = 1167;
}
void __imp__XMsgStartIORequest(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XMsgStartIORequest");
    complete_overlapped_from_args({ctx.r6.u32, ctx.r7.u32, ctx.r8.u32,
                                   ctx.r9.u32, ctx.r10.u32}, 1167);
    ctx.r3.u64 = 1167;
}
void __imp__XMsgStartIORequestEx(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XMsgStartIORequestEx");
    complete_overlapped_from_args({ctx.r6.u32, ctx.r7.u32, ctx.r8.u32,
                                   ctx.r9.u32, ctx.r10.u32}, 1167);
    ctx.r3.u64 = 1167;
}
void __imp__XMsgInProcessCall(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XMsgInProcessCall");
    ctx.r3.u64 = 1167;
}
void __imp__XMsgCancelIORequest(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XMsgCompleteIORequest(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XexLoadImageHeaders(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XexLoadImageHeaders");
    ctx.r3.u64 = kStatusNoSuchFile;
}

// ---- rede: offline gracioso (sem link, sem travar) ----
static std::atomic<uint32_t> net_last_error{10050};  // WSAENETDOWN
void __imp__NetDll_WSAStartup(PPCContext& ctx, uint8_t*) {
    if (ctx.r4.u32 && guest_arena->is_accessible(ctx.r4.u32, 0x190, PROT_WRITE))
        std::memset(guest_arena->base() + ctx.r4.u32, 0, 0x190);
    ctx.r3.u64 = 0;
}
void __imp__NetDll_WSACleanup(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_WSAGetLastError(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = net_last_error.load();
}
static void net_fail(PPCContext& ctx) {
    net_last_error = 10050;
    ctx.r3.u64 = 0xFFFFFFFF;  // SOCKET_ERROR / INVALID_SOCKET
}
void __imp__NetDll_socket(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_bind(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_connect(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_recv(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_recvfrom(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_send(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_sendto(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_closesocket(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_select(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_ioctlsocket(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_setsockopt(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll___WSAFDIsSet(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetStartup(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetCleanup(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetGetEthernetLinkStatus(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;  // sem link
}
void __imp__NetDll_XnpLogonGetStatus(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;  // nao logado
}
void __imp__NetDll_XNetGetTitleXnAddr(PPCContext& ctx, uint8_t*) {
    if (ctx.r3.u32 && guest_arena->is_accessible(ctx.r3.u32, 36, PROT_WRITE))
        std::memset(guest_arena->base() + ctx.r3.u32, 0, 36);
    ctx.r3.u64 = 0;
}
void __imp__NetDll_XNetGetDebugXnAddr(PPCContext& ctx, uint8_t*) {
    if (ctx.r3.u32 && guest_arena->is_accessible(ctx.r3.u32, 36, PROT_WRITE))
        std::memset(guest_arena->base() + ctx.r3.u32, 0, 36);
    ctx.r3.u64 = 0;
}
void __imp__NetDll_XNetConnect(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetGetConnectStatus(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;  // XNET_CONNECT_STATUS_IDLE
}
void __imp__NetDll_XNetCreateKey(PPCContext& ctx, uint8_t*) {
    if (ctx.r3.u32) guest_arena->write_bytes(ctx.r3.u32,
        std::array<uint8_t,16>{}.data(), 16);
    ctx.r3.u64 = 0;
}
void __imp__NetDll_XNetRegisterKey(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetUnregisterKey(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetUnregisterInAddr(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetXnAddrToInAddr(PPCContext& ctx, uint8_t*) {
    net_last_error = 10050;
    ctx.r3.u64 = 1;  // erro
}
void __imp__NetDll_XNetInAddrToXnAddr(PPCContext& ctx, uint8_t*) {
    net_last_error = 10050;
    ctx.r3.u64 = 1;
}
void __imp__NetDll_XNetServerToInAddr(PPCContext& ctx, uint8_t*) {
    net_last_error = 10050;
    ctx.r3.u64 = 1;
}
void __imp__NetDll_XNetXnAddrToMachineId(PPCContext& ctx, uint8_t*) {
    if (ctx.r4.u32) (void)guest_write_u64(ctx.r4.u32, 0);
    ctx.r3.u64 = 0;
}
void __imp__NetDll_XNetQosListen(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetQosLookup(PPCContext& ctx, uint8_t*) {
    hle_stub_once("NetDll_XNetQosLookup");
    ctx.r3.u64 = 1;
}
void __imp__NetDll_XNetQosRelease(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }

// ---- RTL / debug / printf ----
void __imp__DbgPrint(PPCContext& ctx, uint8_t*) {
    auto fmt = guest_read_cstr(ctx.r3.u32, 1024);
    if (fmt) {
        GuestVarArgs args{ctx, 1};
        std::fprintf(stderr, "GUEST_DBGPRINT %s\n",
                     guest_format(*fmt, args).c_str());
    }
    ctx.r3.u64 = 0;
}
void __imp__DbgBreakPoint(PPCContext& ctx, uint8_t*) {
    std::fprintf(stderr, "HLE_STUB DbgBreakPoint lr=0x%08llx (ignorado)\n",
                 static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}
void __imp__sprintf(PPCContext& ctx, uint8_t*) {
    auto fmt = guest_read_cstr(ctx.r4.u32, 4096);
    if (!fmt || !ctx.r3.u32) { ctx.r3.u64 = 0xFFFFFFFF; return; }
    GuestVarArgs args{ctx, 2};
    const std::string out = guest_format(*fmt, args);
    if (!guest_arena->is_accessible(ctx.r3.u32, out.size() + 1, PROT_WRITE)) {
        ctx.r3.u64 = 0xFFFFFFFF;
        return;
    }
    guest_arena->write_bytes(ctx.r3.u32, out.data(), out.size() + 1);
    ctx.r3.u64 = uint32_t(out.size());
}
void __imp___snprintf(PPCContext& ctx, uint8_t*) {
    // (buffer, size, format, ...)
    auto fmt = guest_read_cstr(ctx.r5.u32, 4096);
    const uint32_t size = ctx.r4.u32;
    if (!fmt || !ctx.r3.u32 || !size) { ctx.r3.u64 = 0xFFFFFFFF; return; }
    GuestVarArgs args{ctx, 3};
    const std::string out = guest_format(*fmt, args);
    const uint32_t fit = std::min<uint32_t>(uint32_t(out.size()), size - 1);
    if (!guest_arena->is_accessible(ctx.r3.u32, fit + 1, PROT_WRITE)) {
        ctx.r3.u64 = 0xFFFFFFFF;
        return;
    }
    guest_arena->write_bytes(ctx.r3.u32, out.data(), fit);
    guest_arena->base()[ctx.r3.u32 + fit] = 0;
    ctx.r3.u64 = uint32_t(out.size());
}
void __imp___vsnprintf(PPCContext& ctx, uint8_t*) {
    // va_list guest nao e determinavel aqui; trata como _snprintf sem args.
    hle_stub_once("_vsnprintf-va_list");
    auto fmt = guest_read_cstr(ctx.r5.u32, 4096);
    const uint32_t size = ctx.r4.u32;
    if (!fmt || !ctx.r3.u32 || !size) { ctx.r3.u64 = 0xFFFFFFFF; return; }
    GuestVarArgs args{ctx, 8};  // sem args: conversoes viram 0/(null)
    const std::string out = guest_format(*fmt, args);
    const uint32_t fit = std::min<uint32_t>(uint32_t(out.size()), size - 1);
    if (!guest_arena->is_accessible(ctx.r3.u32, fit + 1, PROT_WRITE)) {
        ctx.r3.u64 = 0xFFFFFFFF;
        return;
    }
    guest_arena->write_bytes(ctx.r3.u32, out.data(), fit);
    guest_arena->base()[ctx.r3.u32 + fit] = 0;
    ctx.r3.u64 = uint32_t(out.size());
}
void __imp__RtlCompareMemoryUlong(PPCContext& ctx, uint8_t*) {
    // (source, length_bytes, pattern) -> bytes iguais no prefixo
    const uint32_t addr = ctx.r3.u32, length = ctx.r4.u32;
    const uint32_t pattern = ctx.r5.u32;
    uint32_t matched = 0;
    while (matched + 4 <= length) {
        uint32_t value = 0;
        if (!guest_read_u32(addr + matched, value) || value != pattern) break;
        matched += 4;
    }
    ctx.r3.u64 = matched;
}
void __imp__RtlFillMemoryUlong(PPCContext& ctx, uint8_t*) {
    const uint32_t addr = ctx.r3.u32, length = ctx.r4.u32;
    for (uint32_t i = 0; i + 4 <= length; i += 4)
        if (!guest_write_u32(addr + i, ctx.r5.u32)) break;
    ctx.r3.u64 = 0;
}
void __imp__RtlCompareStringN(PPCContext& ctx, uint8_t*) {
    auto a = guest_read_cstr(ctx.r3.u32, ctx.r5.u32 + 1);
    auto b = guest_read_cstr(ctx.r4.u32, ctx.r5.u32 + 1);
    if (!a || !b) { ctx.r3.u64 = 0; return; }
    ctx.r3.s64 = std::strncmp(a->c_str(), b->c_str(), ctx.r5.u32);
}
void __imp__RtlMultiByteToUnicodeN(PPCContext& ctx, uint8_t*) {
    // (dest_wide, dest_bytes, bytes_written_out, src, src_bytes)
    const uint32_t count = std::min(ctx.r7.u32, ctx.r4.u32 / 2);
    uint32_t written = 0;
    for (; written < count; ++written) {
        if (!guest_arena->is_accessible(ctx.r6.u32 + written, 1, PROT_READ) ||
            !guest_write_u16(ctx.r3.u32 + written * 2,
                             guest_arena->base()[ctx.r6.u32 + written]))
            break;
    }
    if (ctx.r5.u32) (void)guest_write_u32(ctx.r5.u32, written * 2);
    ctx.r3.u64 = 0;
}
void __imp__RtlUnicodeToMultiByteN(PPCContext& ctx, uint8_t*) {
    // (dest, dest_bytes, bytes_written_out, src_wide, src_bytes)
    const uint32_t count = std::min(ctx.r4.u32, ctx.r7.u32 / 2);
    uint32_t written = 0;
    for (; written < count; ++written) {
        if (!guest_arena->is_accessible(ctx.r6.u32 + written * 2, 2, PROT_READ))
            break;
        const uint16_t ch = uint16_t(
            guest_arena->base()[ctx.r6.u32 + written * 2] << 8 |
            guest_arena->base()[ctx.r6.u32 + written * 2 + 1]);
        if (!guest_arena->is_accessible(ctx.r3.u32 + written, 1, PROT_WRITE))
            break;
        guest_arena->base()[ctx.r3.u32 + written] = ch < 128 ? char(ch) : '?';
    }
    if (ctx.r5.u32) (void)guest_write_u32(ctx.r5.u32, written);
    ctx.r3.u64 = 0;
}
void __imp__RtlUpcaseUnicodeChar(PPCContext& ctx, uint8_t*) {
    const uint32_t ch = ctx.r3.u32 & 0xFFFF;
    ctx.r3.u64 = (ch >= 'a' && ch <= 'z') ? ch - 32 : ch;
}
static bool write_time_fields(uint32_t out, const guest_hle_pure::TimeFields& f) {
    const uint16_t values[8] = {f.year, f.month, f.day, f.hour,
                                f.minute, f.second, f.milliseconds, f.weekday};
    for (int i = 0; i < 8; ++i)
        if (!guest_write_u16(out + i * 2, values[i])) return false;
    return true;
}
void __imp__RtlTimeToTimeFields(PPCContext& ctx, uint8_t*) {
    uint64_t ticks = 0;
    if (!guest_read_u64(ctx.r3.u32, ticks) ||
        !write_time_fields(ctx.r4.u32,
                           guest_hle_pure::nt_ticks_to_fields(ticks))) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    ctx.r3.u64 = 0;
}
void __imp__RtlTimeFieldsToTime(PPCContext& ctx, uint8_t*) {
    guest_hle_pure::TimeFields f{};
    uint16_t* fields[8] = {&f.year, &f.month, &f.day, &f.hour,
                           &f.minute, &f.second, &f.milliseconds, &f.weekday};
    for (int i = 0; i < 8; ++i) {
        if (!guest_arena->is_accessible(ctx.r3.u32 + i * 2, 2, PROT_READ)) {
            ctx.r3.u64 = 0;
            return;
        }
        *fields[i] = uint16_t(guest_arena->base()[ctx.r3.u32 + i * 2] << 8 |
                              guest_arena->base()[ctx.r3.u32 + i * 2 + 1]);
    }
    ctx.r3.u64 = guest_write_u64(ctx.r4.u32,
                                 guest_hle_pure::fields_to_nt_ticks(f)) ? 1 : 0;
}

// ---- XeCrypt SHA (contexto host-side por endereco) ----
void __imp__XeCryptShaInit(PPCContext& ctx, uint8_t*) {
    std::lock_guard lock(sha_mutex);
    sha1_ctx[ctx.r3.u32] = guest_hle_pure::Sha1{};
    ctx.r3.u64 = 0;
}
void __imp__XeCryptShaUpdate(PPCContext& ctx, uint8_t*) {
    std::lock_guard lock(sha_mutex);
    auto it = sha1_ctx.find(ctx.r3.u32);
    if (it != sha1_ctx.end() && guest_span_readable(ctx.r4.u32, ctx.r5.u32))
        it->second.update(guest_arena->base() + ctx.r4.u32, ctx.r5.u32);
    ctx.r3.u64 = 0;
}
void __imp__XeCryptShaFinal(PPCContext& ctx, uint8_t*) {
    std::lock_guard lock(sha_mutex);
    auto it = sha1_ctx.find(ctx.r3.u32);
    if (it != sha1_ctx.end() && ctx.r4.u32 &&
        guest_arena->is_accessible(ctx.r4.u32, 20, PROT_WRITE)) {
        auto digest = it->second.finish();
        guest_arena->write_bytes(ctx.r4.u32, digest.data(), 20);
        sha1_ctx.erase(it);
    }
    ctx.r3.u64 = 0;
}
void __imp__XeCryptSha(PPCContext& ctx, uint8_t*) {
    // (input, input_len, output, output_len)
    guest_hle_pure::Sha1 sha;
    if (guest_span_readable(ctx.r3.u32, ctx.r4.u32))
        sha.update(guest_arena->base() + ctx.r3.u32, ctx.r4.u32);
    auto digest = sha.finish();
    const uint32_t fit = std::min<uint32_t>(ctx.r6.u32 ? ctx.r6.u32 : 20, 20);
    if (ctx.r5.u32 && guest_arena->is_accessible(ctx.r5.u32, fit, PROT_WRITE))
        guest_arena->write_bytes(ctx.r5.u32, digest.data(), fit);
    ctx.r3.u64 = 0;
}
#define F1_SHA_IMPL(name, map, type, digest_len, is384)                        \
void __imp__XeCrypt##name##Init(PPCContext& ctx, uint8_t*) {                   \
    std::lock_guard lock(sha_mutex);                                           \
    map[ctx.r3.u32] = type(is384);                                             \
    ctx.r3.u64 = 0;                                                            \
}                                                                              \
void __imp__XeCrypt##name##Update(PPCContext& ctx, uint8_t*) {                 \
    std::lock_guard lock(sha_mutex);                                           \
    auto it = map.find(ctx.r3.u32);                                            \
    if (it != map.end() && guest_span_readable(ctx.r4.u32, ctx.r5.u32))        \
        it->second.update(guest_arena->base() + ctx.r4.u32, ctx.r5.u32);      \
    ctx.r3.u64 = 0;                                                            \
}                                                                              \
void __imp__XeCrypt##name##Final(PPCContext& ctx, uint8_t*) {                  \
    std::lock_guard lock(sha_mutex);                                           \
    auto it = map.find(ctx.r3.u32);                                            \
    if (it != map.end() && ctx.r4.u32 &&                                       \
        guest_arena->is_accessible(ctx.r4.u32, digest_len, PROT_WRITE)) {     \
        auto digest = it->second.finish();                                     \
        guest_arena->write_bytes(ctx.r4.u32, digest.data(), digest_len);       \
        map.erase(it);                                                         \
    }                                                                          \
    ctx.r3.u64 = 0;                                                            \
}
F1_SHA_IMPL(Sha256, sha256_ctx, guest_hle_pure::Sha256, 32, )
F1_SHA_IMPL(Sha384, sha512_ctx, guest_hle_pure::Sha512, 48, true)
F1_SHA_IMPL(Sha512, sha512_ctx, guest_hle_pure::Sha512, 64, false)
#undef F1_SHA_IMPL
void __imp__XeKeysConsolePrivateKeySign(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XeKeysConsolePrivateKeySign");
    ctx.r3.u64 = 0x80004005;
}
void __imp__XeKeysConsoleSignatureVerification(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XeKeysConsoleSignatureVerification");
    ctx.r3.u64 = 0x80004005;
}

// ---- terminacao / bugcheck (log nomeado, mesmo destino do trap) ----
void __imp__KeBugCheck(PPCContext& ctx, uint8_t*) {
    std::fprintf(stderr, "GUEST_BUGCHECK code=0x%08x lr=0x%08llx\n",
                 ctx.r3.u32, static_cast<unsigned long long>(ctx.lr));
    std::fflush(stderr);
    _Exit(78);
}
void __imp__KeBugCheckEx(PPCContext& ctx, uint8_t*) {
    std::fprintf(stderr,
        "GUEST_BUGCHECK code=0x%08x p1=0x%08x p2=0x%08x p3=0x%08x p4=0x%08x lr=0x%08llx\n",
        ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32, ctx.r7.u32,
        static_cast<unsigned long long>(ctx.lr));
    std::fflush(stderr);
    _Exit(78);
}
void __imp__HalReturnToFirmware(PPCContext& ctx, uint8_t*) {
    std::fprintf(stderr, "GUEST_HAL_RETURN_TO_FIRMWARE mode=%u (runner encerra)\n",
                 ctx.r3.u32);
    std::fflush(stderr);
    _Exit(0);
}

static PPC_FUNC(enter_main_module) {
    using namespace guest_module;
    thread_services->guest_base = base;
    put32(base + variable, module);
    put32(base + module + 88, header);
    std::memcpy(base + header, header_bytes.data(), header_bytes.size());
    if (!active_pages4k || !guest_arena) {
        std::fputs("Kernel data imports require guest virtual memory\n", stderr);
        _Exit(78);
    }
    const auto map_kernel_data = [&](uint32_t slot, uint32_t token,
                                     const char* name,
                                     std::span<const uint8_t> contents) -> uint32_t {
        if (guest_module::be32(base + slot) != token || contents.empty() ||
            contents.size() > 0x1000) {
            std::fprintf(stderr,
                "xboxkrnl data import mismatch: %s slot=0x%08x token=0x%08x\n",
                name, slot, guest_module::be32(base + slot));
            _Exit(78);
        }
        const auto page = active_pages4k->reserve(0x1000, 0x1000, true);
        if (!page || !active_pages4k->commit(*page, 0x1000,
                GuestVirtualMemory::Access::read_write) ||
            !guest_arena->write_bytes(*page, contents.data(), contents.size())) {
            if (page) (void)active_pages4k->release(*page);
            std::fprintf(stderr, "Could not map xboxkrnl data export %s\n", name);
            _Exit(78);
        }
        put32(base + slot, *page);
        std::fprintf(stderr,
            "Resolved xboxkrnl data export %s slot=0x%08x -> guest=0x%08x (%zu bytes)\n",
            name, slot, *page, contents.size());
        return *page;
    };
    const std::array<uint8_t, 4> null_word{};
    const std::array<uint8_t, 0x1C> object_type{};
    const std::array<uint8_t, 0x1C> critical_section{};
    const std::array<uint8_t, 16> hardware_info = {
        0, 0, 0, 0x20, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    const std::array<uint8_t, 8> kernel_version = {
        0, 2, 0xff, 0xff, 0xff, 0xff, 0x80, 0};
    const std::array<uint8_t, 4> gpu_clock = {0, 0, 1, 0xf4};
    const std::array<uint8_t, 4> module_handle = {
        uint8_t(guest_module::module >> 24), uint8_t(guest_module::module >> 16),
        uint8_t(guest_module::module >> 8), uint8_t(guest_module::module)};
    std::array<uint8_t, 0x400> command_line{};
    constexpr char command[] = "\"default.xex\"";
    std::memcpy(command_line.data(), command, sizeof(command));
    const std::array<uint8_t, 24> timestamp_bundle{};

    // Slots and loader tokens below were decoded from the original XEX's
    // xboxkrnl.exe import descriptors. Values/layouts follow Xenia's public
    // variable mappings; exact-token checks prevent patching another build.
    (void)map_kernel_data(0x820007CC, 0xAE010100, "ExLoadedCommandLine", command_line);
    (void)map_kernel_data(0x820007D0, 0x56010100, "XboxHardwareInfo", hardware_info);
    (void)map_kernel_data(0x820007D4, 0xBE010100, "VdGlobalDevice", null_word);
    (void)map_kernel_data(0x820007D8, 0xBF010100, "VdGlobalXamDevice", null_word);
    (void)map_kernel_data(0x820007E8, 0x66020100, "KeCertMonitorData", null_word);
    (void)map_kernel_data(0x82000828, 0xC0010100, "VdGpuClockInMHz", gpu_clock);
    const uint32_t hsio_lock = map_kernel_data(
        0x82000838, 0xC1010100, "VdHSIOCalibrationLock", critical_section);
    guest_arena->base()[hsio_lock] = 1;
    (void)guest_arena->write_be32(hsio_lock + 16, UINT32_MAX);
    {
        std::lock_guard lock(guest_critical_sections_mutex);
        guest_critical_sections[hsio_lock] = std::make_shared<GuestCriticalSection>();
    }
    (void)map_kernel_data(0x820008EC, 0x58010100, "XboxKrnlVersion", kernel_version);
    (void)map_kernel_data(0x820008FC, 0x59000100, "KeDebugMonitorData", null_word);
    ex_thread_object_type_address = map_kernel_data(
        0x8200090C, 0x1B000100, "ExThreadObjectType", object_type);
    (void)map_kernel_data(0x8200096C, 0x93010100,
        "XexExecutableModuleHandle", module_handle);
    (void)map_kernel_data(0x82000990, 0x0E000100, "ExEventObjectType", object_type);
    const uint32_t timestamp_bundle_addr = map_kernel_data(
        0x820009EC, 0xAD000100, "KeTimeStampBundle", timestamp_bundle);
    // v194: bundle de tempo vivo. Antes era 24 bytes zerados p/ sempre:
    // qualquer espera baseada em tick do guest nunca avancava. Layout
    // (semantica publica Xenia): interrupt_time, system_time, tick_count
    // em u64 BE; tick_count em ns, consistente com
    // KeQueryPerformanceFrequency/KeQueryPerformanceCounter.
    std::thread([timestamp_bundle_addr] {
        while (guest_runtime_alive.load()) {
            const uint64_t mono = monotonic_ns();
            guest_write_u64(timestamp_bundle_addr, mono / 100);
            guest_write_u64(timestamp_bundle_addr + 8, nt_ticks_now());
            guest_write_u64(timestamp_bundle_addr + 16, mono);
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }).detach();
    prepare_title_thread(*active_pages4k, ctx);
    std::fputs("Entering _xstart with original image and module header\n", stderr);
    _xstart(ctx, base);
}

static int run_mapped_guest(int argc, char** argv,
                            const F1RunnerVulkanContext* external_vulkan) {
    Dl_info runner_image_info{};
    if (dladdr(reinterpret_cast<void*>(&fault), &runner_image_info) != 0)
        runner_image_base = reinterpret_cast<uintptr_t>(runner_image_info.dli_fbase);
    if (argc != 3) return 2;
    vfs_init(argv[2]);  // v194: raizes game/save/cache a partir do XEX
    std::ifstream xex(argv[2], std::ios::binary);
    uint8_t prefix[24];
    if (!xex.read(reinterpret_cast<char*>(prefix), sizeof(prefix))) return 2;
    const auto header_length = guest_module::be32(prefix + 8);
    const auto security_offset = guest_module::be32(prefix + 16);
    if (header_length < sizeof(prefix) || header_length > 0x10000 || !security_offset ||
        uint64_t(security_offset) + 0x17c > UINT32_MAX) return 2;
    uint8_t region_bytes[4]{};
    xex.seekg(uint64_t(security_offset) + 0x178);
    if (!xex.read(reinterpret_cast<char*>(region_bytes), sizeof(region_bytes))) return 2;
    xex_region_mask = guest_module::be32(region_bytes);
    header_bytes.resize(header_length);
    xex.seekg(0);
    if (!xex.read(reinterpret_cast<char*>(header_bytes.data()), header_length) ||
        !guest_module::valid_header(header_bytes)) return 2;
    const uint32_t header_count = guest_module::be32(header_bytes.data() + 20);
    for (uint32_t i = 0; i < header_count; ++i) {
        const uint32_t offset = 24 + 8 * i;
        if (guest_module::be32(header_bytes.data() + offset) != 0x00020104) continue;
        const uint32_t tls_info_offset = guest_module::be32(header_bytes.data() + offset + 4);
        xex.clear();
        xex.seekg(tls_info_offset);
        uint8_t tls_info[16];
        if (!xex.read(reinterpret_cast<char*>(tls_info), sizeof(tls_info))) return 2;
        tls_slot_count = guest_module::be32(tls_info);
        tls_raw_address = guest_module::be32(tls_info + 4);
        tls_data_size = guest_module::be32(tls_info + 8);
        tls_raw_size = guest_module::be32(tls_info + 12);
        break;
    }
    if (!tls_slot_count) { std::fputs("XEX TLS header is missing\n", stderr); return 2; }
    std::ifstream input(argv[1], std::ios::binary);
    std::vector<uint8_t> image(PPC_IMAGE_SIZE);
    if (!input.read(reinterpret_cast<char*>(image.data()), image.size()) ||
        input.peek() != std::char_traits<char>::eof() || input.bad()) {
        std::fputs("Invalid mapped image size or read failure\n", stderr);
        return 2;
    }
    struct sigaction action{};
    action.sa_flags = SA_SIGINFO;
    action.sa_sigaction = fault;
    sigemptyset(&action.sa_mask);
    for (int sig : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGTRAP, SIGABRT})
        if (sigaction(sig, &action, nullptr) != 0) return 2;

    std::vector<ppc_diagnostic::Mapping> mappings;
    for (const auto* symbol = PPCFuncMappings; symbol->host; ++symbol) {
        if (symbol->guest > UINT32_MAX) return 2;
        mappings.push_back({uint32_t(symbol->guest), symbol->host});
    }
    mappings.push_back({0x82C5CE38, f1_guest_82c5ce38});
    mappings.push_back({0x82C5CEF0, f1_guest_82c5cef0});
    mappings.push_back({0x82EBDD90, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD84, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD78, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD6C, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD64, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD58, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD4C, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD40, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD34, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD28, f1_guest_hash_tail});
    mappings.push_back({xam_party_get_user_list, f1_xam_party_get_user_list});
    mappings.push_back({xam_party_send_game_invites, f1_xam_party_send_game_invites});
    mappings.push_back({xam_party_set_custom_data, f1_xam_party_set_custom_data});
    mappings.push_back({xam_unimplemented_export, f1_xam_unimplemented_export});
    PPCContext ctx{};
    active_context = &ctx;
    GuestArena arena;
    guest_arena = &arena;
    GuestVirtualMemory pages4k(arena, 0x00010000, 0x40000000, 0x1000);
    GuestVirtualMemory pages64k(arena, 0x40000000, 0x70000000, 0x10000);
    active_pages64k = &pages64k;
    XboxMemoryImports imports(arena, pages4k, pages64k);
    memory_imports = &imports;
    active_pages4k = &pages4k;
    thread_services = std::make_unique<f1_thread_runtime::ThreadServices>(
        f1_thread_runtime::ThreadServices{arena, pages4k, nullptr, tls_slot_count,
            tls_data_size, tls_raw_address, tls_raw_size, dispatch_guest_entry,
            guest_thread_enter, guest_thread_leave});
    // The original image's .rdata contains a kernel-global pointer to
    // 0x56010100. Model the containing 64 KiB page as zero-filled diagnostic
    // kernel state; the exact console contents have not been verified.
    constexpr uint32_t kernel_global_page = 0x56010000;
    constexpr uint32_t kernel_global_page_size = 0x10000;
    if (!pages64k.reserve_at(kernel_global_page, kernel_global_page_size) ||
        !pages64k.commit(kernel_global_page, kernel_global_page_size,
                         GuestVirtualMemory::Access::read_write)) {
        std::fputs("Could not map inferred guest kernel-global page\n", stderr);
        return 2;
    }
    // Xenia maps 0xA0000000-0xBFFFFFFF as 64 KiB physical-memory aliases.
    // The XEX has a pointer to 0xAD000100; provide only its referenced
    // 64 KiB page as zero-filled diagnostic physical state. The contents and
    // alias coherence are not verified against a console.
    constexpr uint32_t referenced_physical_page = 0xAD000000;
    constexpr uint32_t physical_page_size = 0x10000;
    if (!arena.protect(referenced_physical_page, physical_page_size,
                       PROT_READ | PROT_WRITE)) {
        std::fputs("Could not map referenced diagnostic physical-memory page\n", stderr);
        return 2;
    }
    std::memset(arena.base() + referenced_physical_page, 0, physical_page_size);
    std::fprintf(stderr, "Mapped inferred zero-filled physical alias page: 0x%08x\n",
        referenced_physical_page);
    physical_memory = std::make_unique<XboxPhysicalMemory>(arena);
    xenos_vk::VulkanDeviceOwner graphics_vulkan_owner;
    xenos_vk::VulkanDeviceView graphics_vulkan_view{};
    // DrawIntegration declarado antes do device: destrói depois dele; o
    // shutdown explícito abaixo roda com o worker já parado.
    f1_integration::DrawIntegration draw_integration;
    xenos_vk::XenosGraphicsDevice graphics_backend;
    graphics_device = &graphics_backend;
    std::string graphics_error;
    if (!initialize_graphics_backend(graphics_vulkan_owner, graphics_vulkan_view,
                                     graphics_backend, draw_integration,
                                     graphics_error, external_vulkan)) {
        std::fprintf(stderr, "Vulkan/Xenos backend initialization failed: %s\n",
                     graphics_error.c_str());
        graphics_device = nullptr;
        return 2;
    }
    std::fprintf(stderr, "Preparing guest entry: host-base=%p dispatch-entries=%zu\n",
        static_cast<void*>(arena.base()), mappings.size());
    if (!arena.protect(0x93010000, 0x20000, PROT_READ | PROT_WRITE) ||
        !ppc_diagnostic::run(arena, image, mappings, enter_main_module, 0x70000000, 0x200000, ctx)) {
        std::fputs("Guest layout rejected\n", stderr);
        graphics_backend.shutdown();
        draw_integration.shutdown();
        graphics_vulkan_owner.shutdown();
        graphics_device = nullptr;
        return 2;
    }
    guest_runtime_alive = false;
    graphics_backend.shutdown();
    draw_integration.shutdown();
    graphics_vulkan_owner.shutdown();
    graphics_device = nullptr;
    std::fprintf(stderr, "Guest entry returned: r3=0x%llx\n",
        static_cast<unsigned long long>(ctx.r3.u64));
    return 0;
}

extern "C" void __real__Z12sub_82F8FA28R10PPCContextPh(PPCContext&, uint8_t*);
extern "C" void __wrap__Z12sub_82F8FA28R10PPCContextPh(PPCContext& ctx, uint8_t* base) {
    const uint32_t c3 = ctx.r3.u32 & 0x0FFFFFFFu;
    const uint32_t c4 = ctx.r4.u32 & 0x0FFFFFFFu;
    const uint32_t caller_lr = static_cast<uint32_t>(ctx.lr);
    const auto relevant = [](uint32_t p) {
        return (p >= 0x0CDFC450u && p <= 0x0CDFC460u) ||
               (p >= 0x0CDFD260u && p <= 0x0CDFD2D0u);
    };
    const bool trace = caller_lr == 0x82FE6DE4u || relevant(c3) || relevant(c4);
    auto word = [](uint32_t address, uint32_t& value) {
        return guest_arena && guest_arena->read_be32(address, value);
    };
    auto dump = [&](const char* stage) {
        if (!trace) return;
        uint32_t f0=0, f4=0, f8=0, f12=0, f16=0;
        const bool node_ok = word(ctx.r4.u32+0,f0) && word(ctx.r4.u32+4,f4) &&
                             word(ctx.r4.u32+8,f8) && word(ctx.r4.u32+12,f12) &&
                             word(ctx.r4.u32+16,f16);
        std::fprintf(stderr,
            "TRACE_V182_MEMBER stage=%s caller_lr=%08x r3=%08x r4=%08x r31=%08x node_readable=%u node=%08x,%08x,%08x,%08x,%08x guest_tid=%u\n",
            stage, caller_lr, ctx.r3.u32, ctx.r4.u32, ctx.r31.u32, node_ok ? 1u : 0u,
            f0,f4,f8,f12,f16,f1_thread_runtime::GuestThread::current_thread_id());
        auto bytes = [&](const char* label, uint32_t address) {
            if (!guest_arena || !guest_arena->is_accessible(address, 24, PROT_READ)) return;
            std::fprintf(stderr, "TRACE_V182_BYTES stage=%s %s ea=%08x bytes=", stage, label, address);
            for (uint32_t i=0; i<24; ++i) std::fprintf(stderr, "%02x", unsigned(base[address+i]));
            std::fputc('\n', stderr);
        };
        if (relevant(c3) || caller_lr == 0x82FE6DE4u) bytes("list", ctx.r3.u32);
        if (relevant(c4) || caller_lr == 0x82FE6DE4u) bytes("item", ctx.r4.u32);
        std::fflush(stderr);
    };
    dump("before");
    __real__Z12sub_82F8FA28R10PPCContextPh(ctx, base);
    dump("after");
}

int main(int argc, char** argv) {
    return run_mapped_guest(argc, argv, nullptr);
}

extern "C" int f1_runner_run_embedded(const char* mapped_image,
                                       const char* xex_path,
                                       const F1RunnerVulkanContext* vulkan) {
    if (!mapped_image || !xex_path || !vulkan) return 2;
    char* argv[] = {const_cast<char*>("f1runner-embedded"),
                    const_cast<char*>(mapped_image),
                    const_cast<char*>(xex_path)};
    return run_mapped_guest(3, argv, vulkan);
}

extern "C" int f1_runner_validate_vulkan_context(
        const F1RunnerVulkanContext* vulkan) {
    if (!vulkan) return 2;
    if (vulkan->bridge_version < 2 || !vulkan->shared_frame ||
        !vulkan->swapchain_extent.width || !vulkan->swapchain_extent.height) {
        std::fprintf(stderr,
            "SHARED_VULKAN_BRIDGE_GATE version=%u shared_frame=%p extent=%ux%u\n",
            vulkan->bridge_version,
            static_cast<const void*>(vulkan->shared_frame),
            vulkan->swapchain_extent.width, vulkan->swapchain_extent.height);
        return 5;
    }
    xenos_vk::VulkanDeviceView view{};
    std::string error;
    if (!xenos_vk::VulkanDeviceView::attach(
            vulkan->physical_device, vulkan->device, vulkan->graphics_queue,
            vulkan->graphics_queue_family, view, error,
            vulkan->graphics_queue_mutex)) {
        std::fprintf(stderr, "SHARED_VULKAN_ATTACH_FAILED=%s\n", error.c_str());
        return 3;
    }
    xenos_vk::VulkanQueueFence fence;
    if (!fence.initialize(view, error) ||
        !fence.wait_for_prior_submissions(error)) {
        std::fprintf(stderr, "SHARED_VULKAN_FENCE_FAILED=%s\n", error.c_str());
        return 4;
    }
    std::fprintf(stderr,
        "SHARED_VULKAN_CONTEXT_PASS device=%s queue_family=%u synchronized=1 "
        "bridge=v%u swapchain=%ux%u format=%d\n",
        view.properties.deviceName, view.graphics_queue_family,
        vulkan->bridge_version, vulkan->swapchain_extent.width,
        vulkan->swapchain_extent.height,
        static_cast<int>(vulkan->swapchain_format));
    fence.reset();
    return 0;
}
