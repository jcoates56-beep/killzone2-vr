#include "watch.h"
#include "../runtime.h"
#include <algorithm>
#include <condition_variable>
#include <cstring>
#include <functional>
#include <mutex>
#include <thread>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <pthread.h>
#include <signal.h>
#include <sys/mman.h>
#include <unistd.h>
#endif

namespace rsx {
std::atomic<u32> watch_epoch{ 1 }, watch_waiting{ 0 };
std::atomic<u64> stat_write_faults{ 0 }, stat_read_faults{ 0 };
enum : u8 { FREE, ARMED, GPU };
static constexpr u32 PAGES = 1u << 20, HOT = 6, GROUP = 16;
static u8 state[PAGES], heat[PAGES];
static std::atomic<u32> gen[PAGES];

#ifdef _WIN32
static SRWLOCK lock = SRWLOCK_INIT;
static CONDITION_VARIABLE served = CONDITION_VARIABLE_INIT;
using Tid = DWORD;
struct Guard {
    Guard() { AcquireSRWLockExclusive(&lock); }
    ~Guard() { ReleaseSRWLockExclusive(&lock); }
};
static Tid cur_tid() { return GetCurrentThreadId(); }
static constexpr u32 PROT_NONE_V = PAGE_NOACCESS;
static constexpr u32 PROT_RO_V   = PAGE_READONLY;
static constexpr u32 PROT_RW_V   = PAGE_READWRITE;
static void protect(u32 p, u32 n, u32 how) {
    DWORD old;
    if (VirtualProtect(g_mem + ((u64)p << 12), (u64)n << 12, how, &old)) return;
    for (u64 a = (u64)p << 12, end = a + ((u64)n << 12); a < end;) {
        MEMORY_BASIC_INFORMATION m;
        if (!VirtualQuery(g_mem + a, &m, sizeof m)) kz_fatal(nullptr, "gpu: cannot query %08llX", a);
        u64 e = std::min<u64>((u8*)m.BaseAddress - g_mem + m.RegionSize, end);
        if (m.State != MEM_COMMIT || !VirtualProtect(g_mem + a, e - a, how, &old))
            kz_fatal(nullptr, "gpu: cannot change the protection of %08llX, %llX bytes", a, e - a);
        a = e;
    }
}
static void wake_waiters() { WakeAllConditionVariable(&served); }
#else
static pthread_mutex_t g_mtx = PTHREAD_MUTEX_INITIALIZER;
static std::mutex g_cv_mtx;
static std::condition_variable g_cv;
using Tid = uintptr_t;
struct Guard {
    Guard() { pthread_mutex_lock(&g_mtx); }
    ~Guard() { pthread_mutex_unlock(&g_mtx); }
};
static Tid cur_tid() { return (Tid)pthread_self(); }
static constexpr int PROT_NONE_V = PROT_NONE;
static constexpr int PROT_RO_V   = PROT_READ;
static constexpr int PROT_RW_V   = PROT_READ | PROT_WRITE;
static void protect(u32 p, u32 n, int how) {
    void* addr = g_mem + ((u64)p << 12);
    size_t len = (size_t)n << 12;
    if (mprotect(addr, len, how) != 0)
        kz_fatal(nullptr, "gpu: mprotect failed at %08llX (%zu bytes, errno %d)", (u64)p << 12, len, errno);
}
static void wake_waiters() { g_cv.notify_all(); }
static struct sigaction prev_segv{};
#endif

static u32 wanted[64];
static Tid queue_thread;
static void (*flush)(u32);
static bool (*holds_texel)(u32);
static u32 opened[8], opened_n;

static bool shared(u32 p) { return p >= (0x30000000u >> 12) && p < (0xC0000000u >> 12); }
template <class W, class F> static void runs(u32 a, u32 e, W want, F f) {
    for (u32 p = a; p < e;) {
        if (!want(p)) { p++; continue; }
        u32 q = p;
        while (q < e && want(q)) q++;
        f(p, q - p);
        p = q;
    }
}
static void bump(u32 p) {
    gen[p].fetch_add(1, std::memory_order_relaxed);
    watch_epoch.fetch_add(1, std::memory_order_release);
}

#ifdef _WIN32
static u64 exe_base() { return (u64)GetModuleHandleW(nullptr); }
static LONG CALLBACK on_fault(EXCEPTION_POINTERS* x) {
    auto& r = *x->ExceptionRecord;
    if (r.ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    u64 a = r.ExceptionInformation[1] - (u64)g_mem;
    if (a >= (1ull << 32) || r.ExceptionInformation[0] > 1) return EXCEPTION_CONTINUE_SEARCH;
    u32 p = (u32)(a >> 12);
    bool write = r.ExceptionInformation[0] == 1;
    DWORD err = GetLastError();
    Guard g;
    if (state[p] == GPU) {
        stat_read_faults++;
        if (cur_tid() == queue_thread) {
            u64 at = (u64)r.ExceptionAddress - exe_base();
            if (holds_texel && holds_texel((u32)a))
                kz_fatal(nullptr, "gpu: the renderer touched %08llX while the GPU owns it", a);
            if (opened_n == 8) kz_fatal(nullptr, "gpu: too many open pages");
            protect(p, 1, PROT_RW_V);
            opened[opened_n++] = p;
            if (write) bump(p);
            SetLastError(err);
            return EXCEPTION_CONTINUE_EXECUTION;
        }
        for (u32& w : wanted) if (!w) { w = p; break; }
        watch_waiting++;
        while (state[p] == GPU) SleepConditionVariableSRW(&served, &lock, 100, 0);
        watch_waiting--;
        SetLastError(err);
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (state[p] == ARMED && write) {
        stat_write_faults++;
        if (heat[p] < 255) heat[p]++;
        u32 b = p & ~(GROUP - 1);
        runs(b, b + GROUP, [](u32 q) { return state[q] == ARMED; },
             [](u32 q, u32 n) { protect(q, n, PROT_RW_V); for (u32 k = q; k < q + n; k++) { state[k] = FREE; bump(k); } });
        SetLastError(err);
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    SetLastError(err);
    return EXCEPTION_CONTINUE_EXECUTION;
}
#else
static void on_segv(int sig, siginfo_t* info, void* uctx) {
    if (!info || !g_mem) {
        if (prev_segv.sa_flags & SA_SIGINFO) prev_segv.sa_sigaction(sig, info, uctx);
        else if (prev_segv.sa_handler != SIG_DFL && prev_segv.sa_handler != SIG_IGN) prev_segv.sa_handler(sig);
        _exit(128 + sig);
    }
    u64 addr = (u64)info->si_addr;
    u64 base = (u64)g_mem;
    if (addr < base || addr >= base + (1ull << 32)) {
        if (prev_segv.sa_flags & SA_SIGINFO) prev_segv.sa_sigaction(sig, info, uctx);
        else if (prev_segv.sa_handler != SIG_DFL && prev_segv.sa_handler != SIG_IGN) prev_segv.sa_handler(sig);
        raise(sig);
        return;
    }
    u64 a = addr - base;
    u32 p = (u32)(a >> 12);
    bool write = false;
#if defined(__x86_64__)
    ucontext_t* uc = (ucontext_t*)uctx;
    write = (uc->uc_mcontext.gregs[REG_ERR] & 0x2) != 0;
#elif defined(__aarch64__)
    write = (info->si_code == SEGV_ACCERR);
#endif
    Guard g;
    if (state[p] == GPU) {
        stat_read_faults++;
        if (cur_tid() == queue_thread) {
            if (holds_texel && holds_texel((u32)a))
                kz_fatal(nullptr, "gpu: the renderer touched %08llX while the GPU owns it", a);
            if (opened_n == 8) kz_fatal(nullptr, "gpu: too many open pages");
            protect(p, 1, PROT_RW_V);
            opened[opened_n++] = p;
            if (write) bump(p);
            return;
        }
        for (u32& w : wanted) if (!w) { w = p; break; }
        watch_waiting++;
        pthread_mutex_unlock(&g_mtx);
        {
            std::unique_lock<std::mutex> lk(g_cv_mtx);
            g_cv.wait_for(lk, std::chrono::milliseconds(100), [&] { return state[p] != GPU; });
        }
        pthread_mutex_lock(&g_mtx);
        watch_waiting--;
        return;
    }
    if (state[p] == ARMED && write) {
        stat_write_faults++;
        if (heat[p] < 255) heat[p]++;
        u32 b = p & ~(GROUP - 1);
        runs(b, b + GROUP, [](u32 q) { return state[q] == ARMED; },
             [](u32 q, u32 n) { protect(q, n, PROT_RW_V); for (u32 k = q; k < q + n; k++) { state[k] = FREE; bump(k); } });
        return;
    }
    if (state[p] == FREE) {
        protect(p, 1, PROT_RW_V);
    }
}
#endif

void watch_reclose() {
    if (!opened_n) return;
    Guard g;
    for (u32 i = 0; i < opened_n; i++)
        if (state[opened[i]] == GPU) protect(opened[i], 1, PROT_NONE_V);
    opened_n = 0;
}

void watch_init(void (*f)(u32), bool (*h)(u32)) {
    static bool once;
    flush = f;
    holds_texel = h;
    queue_thread = 0;
    if (once) return;
    once = true;
#ifdef _WIN32
    AddVectoredExceptionHandler(1, on_fault);
#else
    struct sigaction sa{};
    sa.sa_sigaction = on_segv;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGSEGV, &sa, &prev_segv);
#endif
}

static void span(u32 ea, u32 size, u32& a, u32& e) {
    a = ea >> 12;
    e = (u32)(((u64)ea + size + 4095) >> 12);
}

u64 watch_sum(u32 ea, u32 size, bool arm, bool& hot) {
    u32 a, e;
    span(ea, size, a, e);
    u64 s = 0;
    hot = false;
    if (arm) {
        Guard g;
        runs(a, e, [](u32 p) { return state[p] == FREE && heat[p] < HOT && !shared(p); },
             [](u32 p, u32 n) { protect(p, n, PROT_RO_V); std::memset(state + p, ARMED, n); });
    }
    for (u32 p = a; p < e; p++) {
        s += gen[p].load(std::memory_order_relaxed);
        hot |= state[p] == FREE;
    }
    return s;
}

void watch_wake() { wake_waiters(); }
void watch_cool(u32 ea, u32 size) {
    u32 a, e;
    span(ea, size, a, e);
    Guard g;
    std::memset(heat + a, 0, e - a);
}
u32 watch_gen(u32 ea) { return gen[ea >> 12].load(std::memory_order_relaxed); }
bool watch_arm(u32 ea, u32 size) {
    u32 a, e;
    span(ea, size, a, e);
    bool all = true;
    for (u32 p = a; p < e; p++) all &= state[p] == ARMED;
    if (all) return true;
    bool hot;
    watch_sum(ea, size, true, hot);
    return !hot;
}
void chores_before_write(u32 ea, u32 size);
void watch_gpu_owned(u32 ea, u32 size) {
    chores_before_write(ea, size);
    u32 a, e;
    span(ea, size, a, e);
    Guard g;
    runs(a, e, [](u32 p) { return state[p] != GPU; },
         [](u32 p, u32 n) { protect(p, n, PROT_NONE_V); for (u32 k = p; k < p + n; k++) { state[k] = GPU; bump(k); } });
}
void watch_guest_owned(u32 ea, u32 size, bool ro) {
    u32 a, e;
    span(ea, size, a, e);
    {
        Guard g;
        runs(a, e, [&](u32 p) { return state[p] != (ro ? ARMED : FREE); },
             [&](u32 p, u32 n) { protect(p, n, ro ? PROT_RO_V : PROT_RW_V); std::memset(state + p, ro ? ARMED : FREE, n); });
    }
    wake_waiters();
}
bool watch_is_gpu_owned(u32 ea, u32 size) {
    u32 a, e;
    span(ea, size, a, e);
    for (u32 p = a; p < e; p++) if (state[p] == GPU) return true;
    return false;
}
void watch_write_begin(u32 ea, u32 size) {
    chores_before_write(ea, size);
    u32 a, e;
    span(ea, size, a, e);
    Guard g;
    runs(a, e, [](u32 p) { return state[p] != FREE; },
         [](u32 p, u32 n) { protect(p, n, PROT_RW_V); std::memset(state + p, FREE, n); });
    for (u32 p = a; p < e; p++) bump(p);
}
void watch_peek(u32 ea, u32 size, const std::function<void()>& f) {
    u32 a, e;
    span(ea, size, a, e);
    Guard g;
    auto gpu = [](u32 p) { return state[p] == GPU; };
    runs(a, e, gpu, [](u32 p, u32 n) { protect(p, n, PROT_RO_V); });
    f();
    runs(a, e, gpu, [](u32 p, u32 n) { protect(p, n, PROT_NONE_V); });
}
void watch_discard(u32 ea, u32 size) {
    u32 a, e;
    span(ea, size, a, e);
    Guard g;
    for (u32 p = a; p < e; p++) { state[p] = FREE; heat[p] = 0; bump(p); }
}
void watch_service() {
    queue_thread = cur_tid();
    watch_reclose();
    if (!watch_waiting.load(std::memory_order_acquire)) return;
    u32 w[64];
    {
        Guard g;
        std::memcpy(w, wanted, sizeof w);
        std::memset(wanted, 0, sizeof wanted);
    }
    for (u32 p : w) if (p && state[p] == GPU) flush(p << 12);
}
u64 hash_bytes(const void* d, size_t n) {
    const u8* p = (const u8*)d;
    u64 h[4] = { n, n ^ 0x9E3779B97F4A7C15ull, n * 3, ~(u64)n }, w[4];
    auto mix = [](u64 a, u64 b) {
        __uint128_t prod = (__uint128_t)(a ^ 0xA0761D6478BD642Full) * (b ^ 0xE7037ED1A0B428DBull);
        return (u64)prod ^ (u64)(prod >> 64);
    };
    for (; n >= 64; n -= 64, p += 64)
        for (int k = 0; k < 4; k++) { u64 v[2]; std::memcpy(v, p + k * 16, 16); h[k] = mix(h[k] ^ v[0], v[1]) + k; }
    if (n) {
        u8 t[64]{};
        std::memcpy(t, p, n);
        for (int k = 0; k < 4; k++) { std::memcpy(w, t + k * 16, 16); h[k] = mix(h[k] ^ w[0], w[1]) + k; }
    }
    return mix(h[0] ^ h[1], h[2] ^ h[3]) ^ h[3];
}
}
