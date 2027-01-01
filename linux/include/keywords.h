#if !defined(__x86_64__) && !defined(_M_X64)
#define __IMMINTRIN_H
#define __X86INTRIN_H
#define __EMMINTRIN_H
#endif
// Microsoft's keywords and the few C headers its own include for you. Included ahead of every source of the runtime (-include), see linux/ninja.py
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#if defined(__x86_64__) || defined(_M_X64)
#include <x86intrin.h>
#endif
#define __declspec(what) KZ_DECLSPEC_##what
#define KZ_DECLSPEC_noinline __attribute__((noinline))
#define KZ_DECLSPEC_dllimport
#define KZ_DECLSPEC_dllexport __attribute__((visibility("default"), used))
#define KZ_DECLSPEC_thread __thread
#define __forceinline inline __attribute__((always_inline))
#define __vectorcall
#define __cdecl
#define __stdcall
#include <ctime>
#include <strings.h>
#include <unistd.h>
#define _byteswap_uint64 __builtin_bswap64
#define _byteswap_ulong __builtin_bswap32
#define _byteswap_ushort __builtin_bswap16
#if defined(__x86_64__) || defined(_M_X64)
#define YieldProcessor _mm_pause
#elif defined(__aarch64__) || defined(_M_ARM64)
#define YieldProcessor() __asm__ __volatile__("yield")
#else
#define YieldProcessor() ((void)0)
#endif
#define _SH_DENYWR 0
#define _fileno fileno
#define _fsopen(path, mode, share) fopen(path, mode)
#define _chsize_s(f, n) ftruncate(f, n)
inline int localtime_s(tm* o, const time_t* t) { return localtime_r(t, o) ? 0 : 1; }
FILE* _wfopen(const char* path, const wchar_t* mode);
#define _fseeki64 fseeko
#define _ftelli64 ftello
