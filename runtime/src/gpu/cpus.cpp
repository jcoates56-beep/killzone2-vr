#include "win32_compat.h" // replaced broken guard
#include <cstdint>
#ifndef _WIN32
#include "win32_compat.h"
#endif
#include "../cpus.h"
#define WIN32_LEAN_AND_MEAN
#ifdef _WIN32
#include <windows.h>
#endif
#if defined(__x86_64__) || defined(_M_X64)
#if defined(__x86_64__) || defined(_M_X64)
#include <intrin.h>
#endif
#endif
#include <cstdlib>
unsigned cpu_count() {
    static const unsigned n = [] {
        if (const char* e = getenv("KZ_AFFINITY")) if (DWORD_PTR m = (DWORD_PTR)strtoull(e, nullptr, 16)) SetProcessAffinityMask(GetCurrentProcess(), m);
        if (const char* e = getenv("KZ_CPUS")) if (int v = atoi(e); v > 0) return (unsigned)v;
        DWORD_PTR p = 0, s = 0; GetProcessAffinityMask(GetCurrentProcess(), &p, &s); unsigned c = (unsigned)__popcnt64(p); return c ? c : 1u; }();
    return n;
}
