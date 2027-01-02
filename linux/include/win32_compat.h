#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>

#ifndef _WIN32
typedef uint8_t BYTE;
typedef uint16_t WORD;
typedef uint32_t DWORD;
typedef uint32_t UINT;
typedef uint32_t UINT32;
typedef int32_t LONG;
typedef int64_t LONGLONG;
typedef int BOOL;
typedef wchar_t WCHAR;
typedef void* HANDLE;
typedef void* HWND;
typedef void* HDC;
typedef void* HMONITOR;
typedef struct _LUID { DWORD LowPart; LONG HighPart; } LUID;
typedef union _LARGE_INTEGER { LONGLONG QuadPart; struct { DWORD LowPart; LONG HighPart; }; } LARGE_INTEGER;

#ifndef APIENTRY
#define APIENTRY
#endif
#ifndef WINAPI
#define WINAPI
#endif
#ifndef __stdcall
#define __stdcall
#endif
#ifndef __forceinline
#define __forceinline inline __attribute__((always_inline))
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef CP_UTF8
#define CP_UTF8 65001
#endif
#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
#endif

#ifndef MEM_COMMIT
#define MEM_COMMIT 0x1000
#endif
#ifndef PAGE_NOACCESS
#define PAGE_NOACCESS 0x01
#endif
#ifndef PAGE_GUARD
#define PAGE_GUARD 0x100
#endif
typedef struct _MEMORY_BASIC_INFORMATION {
    void* BaseAddress;
    size_t RegionSize;
    unsigned State;
    unsigned Protect;
} MEMORY_BASIC_INFORMATION;
static inline size_t VirtualQuery(const void* addr, MEMORY_BASIC_INFORMATION* m, size_t sz) {
    if (m) { m->BaseAddress = (void*)addr; m->RegionSize = 4096; m->State = MEM_COMMIT; m->Protect = 0; }
    return sz;
}

#ifndef FO_DELETE
#define FO_DELETE 3
#endif
#ifndef FOF_ALLOWUNDO
#define FOF_ALLOWUNDO 0x0040
#endif
#ifndef FOF_NOCONFIRMATION
#define FOF_NOCONFIRMATION 0x0010
#endif
#ifndef FOF_NOERRORUI
#define FOF_NOERRORUI 0x0400
#endif
#ifndef FOF_SILENT
#define FOF_SILENT 0x0004
#endif
typedef struct _SHFILEOPSTRUCTW {
    HWND hwnd;
    UINT wFunc;
    const WCHAR* pFrom;
    const WCHAR* pTo;
    WORD fFlags;
    BOOL fAnyOperationsAborted;
    void* hNameMappings;
    const WCHAR* lpszProgressTitle;
} SHFILEOPSTRUCTW;
static inline int SHFileOperationW(SHFILEOPSTRUCTW*) { return 0; }

#ifndef WS_POPUP
#define WS_POPUP 0x80000000u
#endif
#ifndef WS_CAPTION
#define WS_CAPTION 0x00C00000u
#endif
#ifndef WS_SYSMENU
#define WS_SYSMENU 0x00080000u
#endif
#ifndef DS_MODALFRAME
#define DS_MODALFRAME 0x80u
#endif
#ifndef DS_CENTER
#define DS_CENTER 0x0800u
#endif
#ifndef DS_SETFONT
#define DS_SETFONT 0x40u
#endif

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002u
#endif
#ifndef TIMER_ALL_ACCESS
#define TIMER_ALL_ACCESS 0x1F0003u
#endif
#ifndef FIBER_FLAG_FLOAT_SWITCH
#define FIBER_FLAG_FLOAT_SWITCH 0x1u
#endif

static inline uint16_t _byteswap_ushort(uint16_t x) { return __builtin_bswap16(x); }
static inline uint32_t _byteswap_ulong(uint32_t x) { return __builtin_bswap32(x); }
static inline uint64_t _byteswap_uint64(uint64_t x) { return __builtin_bswap64(x); }

static inline void* GetCurrentThread() { return nullptr; }
static inline DWORD GetLastError() { return 0; }
static inline int MultiByteToWideChar(UINT, DWORD, const char* s, int cb, WCHAR* out, int cch) {
    if (!s || cb <= 0) return 0;
    if (out && cch > 0) {
        int n = cb < cch ? cb : cch;
        for (int i = 0; i < n; ++i) out[i] = (WCHAR)(unsigned char)s[i];
        return n;
    }
    return cb;
}
static inline BOOL QueryPerformanceFrequency(LARGE_INTEGER* f) { if (f) f->QuadPart = 10000000LL; return 1; }
static inline HANDLE CreateWaitableTimerExW(void*, const WCHAR*, DWORD, DWORD) { return nullptr; }
static inline HANDLE CreateWaitableTimerW(void*, BOOL, const WCHAR*) { return nullptr; }
static inline BOOL SetWaitableTimer(HANDLE, const LARGE_INTEGER*, LONG, void*, void*, BOOL) { return 1; }
static inline BOOL IsThreadAFiber() { return 1; }
static inline void* GetCurrentFiber() { return (void*)1; }
static inline void* ConvertThreadToFiberEx(void*, DWORD) { return (void*)1; }
static inline void* CreateFiberEx(size_t, size_t, DWORD, void (*)(void*), void*) { return nullptr; }
static inline void SwitchToFiber(void*) {}
static inline BOOL SetProcessAffinityMask(HANDLE, uintptr_t) { return 1; }
#endif

#ifndef _WIN32
#include <cstdio>
#include <ctime>
#include <unistd.h>
typedef uintptr_t DWORD_PTR;
#ifndef THREAD_PRIORITY_BELOW_NORMAL
#define THREAD_PRIORITY_BELOW_NORMAL (-1)
#endif
#ifndef _SH_DENYRW
#define _SH_DENYRW 0x10
#endif
#ifndef _SH_DENYWR
#define _SH_DENYWR 0x20
#endif
#ifndef MOVEFILE_REPLACE_EXISTING
#define MOVEFILE_REPLACE_EXISTING 0x1
#endif
#ifndef _fileno
#define _fileno fileno
#endif
static inline HANDLE GetCurrentProcess() { return (HANDLE)(intptr_t)-1; }
static inline BOOL GetProcessAffinityMask(HANDLE, DWORD_PTR* p, DWORD_PTR* s) {
    if (p) *p = 0xFF;
    if (s) *s = 0xFF;
    return 1;
}
static inline BOOL SetThreadPriority(HANDLE, int) { return 1; }
static inline long SetThreadDescription(HANDLE, const WCHAR*) { return 0; }
static inline void Sleep(DWORD ms) { usleep((useconds_t)ms * 1000u); }
static inline BOOL QueryPerformanceCounter(LARGE_INTEGER* c) {
    struct timespec ts{};
    clock_gettime(CLOCK_MONOTONIC, &ts);
    if (c) c->QuadPart = (LONGLONG)ts.tv_sec * 10000000LL + ts.tv_nsec / 100;
    return 1;
}
static inline FILE* _fsopen(const char* path, const char* mode, int) { return fopen(path, mode); }
static inline int _chsize_s(int fd, long long sz) { return ftruncate(fd, (off_t)sz); }
static inline BOOL MoveFileExA(const char* src, const char* dst, DWORD) { return rename(src, dst) == 0; }
#endif

#ifndef _WIN32
static inline unsigned __popcnt64(uint64_t x) { return (unsigned)__builtin_popcountll(x); }
#endif

#ifndef _WIN32
#include <sched.h>
#include <cstdlib>
static inline BOOL SwitchToThread() { return sched_yield() == 0; }
static inline BOOL TerminateProcess(HANDLE, UINT code) { _exit((int)code); return 1; }
static inline uint64_t GetTickCount64() {
    struct timespec ts{};
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000ULL + (uint64_t)ts.tv_nsec / 1000000ULL;
}
#endif

#ifndef _WIN32
#include <cwchar>
typedef uint64_t ULONGLONG;
typedef intptr_t INT_PTR;
typedef uintptr_t WPARAM;
typedef intptr_t LPARAM;
typedef void* HMODULE;
typedef const void* LPCDLGTEMPLATEW;
#ifndef CALLBACK
#define CALLBACK
#endif
#ifndef ERROR_SUCCESS
#define ERROR_SUCCESS 0L
#endif
#ifndef QDC_ONLY_ACTIVE_PATHS
#define QDC_ONLY_ACTIVE_PATHS 0x00000002u
#endif
#ifndef DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME
#define DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME 1
#endif
#ifndef ENUM_CURRENT_SETTINGS
#define ENUM_CURRENT_SETTINGS ((DWORD)-1)
#endif
typedef struct _DISPLAYCONFIG_MODE_INFO { int dummy; } DISPLAYCONFIG_MODE_INFO;
typedef struct _DISPLAYCONFIG_DEVICE_INFO_HEADER { UINT32 type; UINT32 size; LUID adapterId; UINT32 id; } DISPLAYCONFIG_DEVICE_INFO_HEADER;
typedef struct _DISPLAYCONFIG_SOURCE_DEVICE_NAME { DISPLAYCONFIG_DEVICE_INFO_HEADER header; WCHAR viewGdiDeviceName[32]; } DISPLAYCONFIG_SOURCE_DEVICE_NAME;
typedef struct _MONITORINFOEXW { DWORD cbSize; WCHAR szDevice[32]; } MONITORINFOEXW;

typedef struct _DISPLAYCONFIG_RATIONAL { UINT32 Numerator; UINT32 Denominator; } DISPLAYCONFIG_RATIONAL;
typedef struct _DISPLAYCONFIG_SOURCE_PATH_INFO { LUID adapterId; UINT32 id; } DISPLAYCONFIG_SOURCE_PATH_INFO;
typedef struct _DISPLAYCONFIG_TARGET_PATH_INFO { LUID adapterId; UINT32 id; DISPLAYCONFIG_RATIONAL refreshRate; } DISPLAYCONFIG_TARGET_PATH_INFO;
typedef struct _DISPLAYCONFIG_PATH_INFO {
    DISPLAYCONFIG_SOURCE_PATH_INFO sourceInfo;
    DISPLAYCONFIG_TARGET_PATH_INFO targetInfo;
} DISPLAYCONFIG_PATH_INFO;
typedef struct _DEVMODEW {
    WORD dmSize;
    DWORD dmDisplayFrequency;
    DWORD dmPelsWidth;
    DWORD dmPelsHeight;
} DEVMODEW;
static inline LONG GetDisplayConfigBufferSizes(UINT32, UINT32* np, UINT32* nm) { if (np) *np = 0; if (nm) *nm = 0; return -1; }
static inline LONG QueryDisplayConfig(UINT32, UINT32*, DISPLAYCONFIG_PATH_INFO*, UINT32*, DISPLAYCONFIG_MODE_INFO*, void*) { return -1; }
static inline LONG DisplayConfigGetDeviceInfo(DISPLAYCONFIG_DEVICE_INFO_HEADER*) { return -1; }
static inline BOOL EnumDisplaySettingsW(const WCHAR*, DWORD, DEVMODEW*) { return 0; }
static inline BOOL DeleteDC(HDC) { return 1; }
static inline HMODULE GetModuleHandleW(const WCHAR*) { return nullptr; }
static inline HMODULE LoadLibraryW(const WCHAR*) { return nullptr; }
static inline BOOL CloseHandle(HANDLE) { return 1; }

#ifndef DS_SETFOREGROUND
#define DS_SETFOREGROUND 0x2000u
#endif
#ifndef WS_VISIBLE
#define WS_VISIBLE 0x10000000u
#endif
#ifndef WS_CHILD
#define WS_CHILD 0x40000000u
#endif
#ifndef WS_EX_TOPMOST
#define WS_EX_TOPMOST 0x00000008u
#endif
#ifndef WS_BORDER
#define WS_BORDER 0x00800000u
#endif
#ifndef WS_VSCROLL
#define WS_VSCROLL 0x00200000u
#endif
#ifndef WS_TABSTOP
#define WS_TABSTOP 0x00010000u
#endif
#ifndef LBS_NOINTEGRALHEIGHT
#define LBS_NOINTEGRALHEIGHT 0x0100u
#endif
#ifndef BS_DEFPUSHBUTTON
#define BS_DEFPUSHBUTTON 0x0001u
#endif
#ifndef WM_APP
#define WM_APP 0x8000u
#endif
#ifndef IDOK
#define IDOK 1
#endif
#ifndef IDCANCEL
#define IDCANCEL 2
#endif
typedef INT_PTR (*DLGPROC)(HWND, UINT, WPARAM, LPARAM);
static inline INT_PTR DialogBoxIndirectParamW(void*, LPCDLGTEMPLATEW, HWND, DLGPROC, LPARAM) { return IDCANCEL; }
#endif

#ifndef _WIN32
typedef struct _POINT { LONG x; LONG y; } POINT;

#ifndef MONITOR_DEFAULTTONEAREST
#define MONITOR_DEFAULTTONEAREST 2u
#endif
#ifndef MONITOR_DEFAULTTOPRIMARY
#define MONITOR_DEFAULTTOPRIMARY 1u
#endif
#ifndef WM_INITDIALOG
#define WM_INITDIALOG 0x0110u
#endif
#ifndef WM_COMMAND
#define WM_COMMAND 0x0111u
#endif
#ifndef WM_CLOSE
#define WM_CLOSE 0x0010u
#endif
#ifndef LB_ADDSTRING
#define LB_ADDSTRING 0x0180u
#endif
#ifndef LB_SETCURSEL
#define LB_SETCURSEL 0x0186u
#endif
#ifndef LB_GETCURSEL
#define LB_GETCURSEL 0x0188u
#endif
#ifndef EM_LIMITTEXT
#define EM_LIMITTEXT 0x00C5u
#endif
#ifndef DWLP_USER
#define DWLP_USER 8
#endif
#ifndef LOWORD
#define LOWORD(l) ((WORD)(((uintptr_t)(l)) & 0xffff))
#endif

static inline BOOL GetMonitorInfoW(HMONITOR, MONITORINFOEXW* mi) {
    if (mi) { mi->szDevice[0] = L'\0'; }
    return 0;
}
static inline int WideCharToMultiByte(UINT, DWORD, const WCHAR* w, int, char* out, int cb, const char*, int*) {
    if (out && cb > 0) { out[0] = '\0'; }
    return (w && w[0]) ? 1 : 0;
}
static inline HDC CreateDCW(const WCHAR*, const WCHAR*, const WCHAR*, const void*) { return nullptr; }
static inline void* GetProcAddress(HMODULE, const char*) { return nullptr; }
static inline HMONITOR MonitorFromWindow(HWND, DWORD) { return nullptr; }
static inline HMONITOR MonitorFromPoint(POINT, DWORD) { return nullptr; }
static inline intptr_t SendDlgItemMessageW(HWND, int, UINT, WPARAM, LPARAM) { return 0; }
static inline BOOL EndDialog(HWND, INT_PTR) { return 1; }
static inline intptr_t SetWindowLongPtrW(HWND, int, intptr_t) { return 0; }
static inline intptr_t GetWindowLongPtrW(HWND, int) { return 0; }
static inline BOOL SetDlgItemTextW(HWND, int, const WCHAR*) { return 1; }
static inline BOOL PostMessageW(HWND, UINT, WPARAM, LPARAM) { return 1; }
static inline UINT GetDlgItemTextW(HWND, int, WCHAR* s, int) { if (s) s[0] = L'\0'; return 0; }
#endif
#ifndef ES_AUTOHSCROLL
#define ES_AUTOHSCROLL 0x0080u
#endif
#ifndef __declspec
#define __declspec(x) __attribute__((x))
#endif
#ifndef ERROR_FILE_NOT_FOUND
#define ERROR_FILE_NOT_FOUND 2L
#define ERROR_PATH_NOT_FOUND 3L
#define ERROR_ACCESS_DENIED 5L
#define ERROR_INVALID_NAME 123L
#define ERROR_FILE_EXISTS 80L
#define ERROR_ALREADY_EXISTS 183L
#define ERROR_SHARING_VIOLATION 32L
#define ERROR_DISK_FULL 112L
#define ERROR_DIR_NOT_EMPTY 145L
#define FILE_ATTRIBUTE_DIRECTORY 0x10u
#define CREATE_NEW 1u
#define CREATE_ALWAYS 2u
#define OPEN_EXISTING 3u
#define OPEN_ALWAYS 4u
#define TRUNCATE_EXISTING 5u
#define GENERIC_READ 0x80000000u
#define GENERIC_WRITE 0x40000000u
typedef struct _FILETIME { DWORD dwLowDateTime; DWORD dwHighDateTime; } FILETIME;
typedef struct _WIN32_FILE_ATTRIBUTE_DATA {
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
} WIN32_FILE_ATTRIBUTE_DATA;
#endif
#ifndef FILE_SHARE_READ
#define FILE_SHARE_READ 0x00000001u
#define FILE_SHARE_WRITE 0x00000002u
#define FILE_BEGIN 0u
#define FILE_CURRENT 1u
#define FILE_END 2u
#define ERROR_NOACCESS 998L
#define GetFileExInfoStandard 0
typedef struct _BY_HANDLE_FILE_INFORMATION {
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD dwVolumeSerialNumber;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    DWORD nNumberOfLinks;
    DWORD nFileIndexHigh;
    DWORD nFileIndexLow;
} BY_HANDLE_FILE_INFORMATION;
static inline BOOL ReadFile(HANDLE, void*, DWORD, DWORD* r, void*) { if (r) *r = 0; return 0; }
static inline BOOL WriteFile(HANDLE, const void*, DWORD, DWORD* w, void*) { if (w) *w = 0; return 0; }
static inline BOOL SetFilePointerEx(HANDLE, LARGE_INTEGER, LARGE_INTEGER* p, DWORD) { if (p) p->QuadPart = 0; return 0; }
static inline BOOL GetFileAttributesExW(const WCHAR*, int, void*) { return 0; }
static inline BOOL GetFileInformationByHandle(HANDLE, BY_HANDLE_FILE_INFORMATION*) { return 0; }
static inline BOOL FlushFileBuffers(HANDLE) { return 1; }
static inline BOOL CreateDirectoryW(const WCHAR*, void*) { return 0; }
static inline BOOL RemoveDirectoryW(const WCHAR*) { return 0; }
#endif
#ifndef _WINUSB_STUBS_
#define _WINUSB_STUBS_
#include <stdint.h>
typedef uint8_t UCHAR;
typedef uint16_t USHORT;
typedef uint32_t ULONG;
typedef void* WINUSB_INTERFACE_HANDLE;
typedef void* HDEVINFO;
typedef struct _WINUSB_SETUP_PACKET { UCHAR RequestType; UCHAR Request; USHORT Value; USHORT Index; USHORT Length; } WINUSB_SETUP_PACKET;
typedef struct _OVERLAPPED { uintptr_t Internal; uintptr_t InternalHigh; DWORD Offset; DWORD OffsetHigh; HANDLE hEvent; } OVERLAPPED;
#define ERROR_IO_PENDING 997L
#define ERROR_SEM_TIMEOUT 121L
#define ERROR_OPERATION_ABORTED 995L
#define WAIT_OBJECT_0 0u
#define DIGCF_PRESENT 0x02u
#define DIGCF_DEVICEINTERFACE 0x10u
static inline HANDLE CreateEventW(void*, BOOL, BOOL, const WCHAR*) { return nullptr; }
static inline BOOL SetEvent(HANDLE) { return 1; }
static inline BOOL CancelIoEx(HANDLE, OVERLAPPED*) { return 1; }
static inline BOOL WinUsb_ControlTransfer(WINUSB_INTERFACE_HANDLE, WINUSB_SETUP_PACKET, uint8_t*, ULONG, ULONG* g, void*) { if (g) *g = 0; return 0; }
static inline BOOL WinUsb_ReadPipe(WINUSB_INTERFACE_HANDLE, UCHAR, uint8_t*, ULONG, ULONG* g, void*) { if (g) *g = 0; return 0; }
static inline HDEVINFO SetupDiGetClassDevsW(const void*, const WCHAR*, void*, DWORD) { return (HDEVINFO)(intptr_t)-1; }
#endif
#ifndef _KZ2_LINUX_BATCH_STUBS_
#define _KZ2_LINUX_BATCH_STUBS_
#include <strings.h>
#ifndef INFINITE
#define INFINITE 0xFFFFFFFFu
#endif
#ifndef K2XPC_VERSION
#define K2XPC_VERSION "linux-stub"
#endif
#ifndef _strnicmp
#define _strnicmp(a, b, n) strncasecmp((a), (b), (n))
#endif
static inline DWORD WaitForSingleObject(HANDLE, DWORD) { return 0u; }
#endif
#ifndef _KZ2_LINUX_PASS2_STUBS_
#define _KZ2_LINUX_PASS2_STUBS_
#ifdef __cplusplus
#include <string>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; } GUID;
typedef struct _SP_DEVICE_INTERFACE_DATA { DWORD cbSize; GUID InterfaceClassGuid; DWORD Flags; uintptr_t Reserved; } SP_DEVICE_INTERFACE_DATA;
typedef struct _SP_DEVICE_INTERFACE_DETAIL_DATA_W { DWORD cbSize; WCHAR DevicePath[1]; } SP_DEVICE_INTERFACE_DETAIL_DATA_W;
typedef struct _HIDD_ATTRIBUTES { ULONG Size; USHORT VendorID; USHORT ProductID; USHORT VersionNumber; } HIDD_ATTRIBUTES;
typedef void* PHIDP_PREPARSED_DATA;
typedef struct _HIDP_CAPS { USHORT Usage; USHORT UsagePage; USHORT InputReportByteLength; USHORT OutputReportByteLength; USHORT FeatureReportByteLength; } HIDP_CAPS;
typedef struct _MEMORYSTATUSEX { DWORD dwLength; DWORD dwMemoryLoad; uint64_t ullTotalPhys; uint64_t ullAvailPhys; uint64_t ullTotalPageFile; uint64_t ullAvailPageFile; uint64_t ullTotalVirtual; uint64_t ullAvailVirtual; uint64_t ullAvailExtendedVirtual; } MEMORYSTATUSEX;
typedef struct _TIME_ZONE_INFORMATION { int32_t Bias; WCHAR StandardName[32]; int32_t StandardBias; WCHAR DaylightName[32]; int32_t DaylightBias; } TIME_ZONE_INFORMATION;
#define FILE_FLAG_OVERLAPPED 0x40000000u
#define PIPE_TRANSFER_TIMEOUT 3u
#define INVALID_FILE_ATTRIBUTES 0xFFFFFFFFu
#define FILE_WRITE_ATTRIBUTES 0x0100u
#define FILE_SHARE_DELETE 0x00000004u
#define FILE_FLAG_BACKUP_SEMANTICS 0x02000000u
#define MOVEFILE_WRITE_THROUGH 0x00000008u
#define MEM_RESERVE 0x2000u
#define PAGE_READWRITE 0x04u
#define THREAD_PRIORITY_HIGHEST 2
#define TIME_ZONE_ID_DAYLIGHT 2u
static inline void SetupDiDestroyDeviceInfoList(HDEVINFO) {}
static inline BOOL WinUsb_Initialize(HANDLE, WINUSB_INTERFACE_HANDLE* h) { if (h) *h = nullptr; return 0; }
static inline BOOL WinUsb_Free(WINUSB_INTERFACE_HANDLE) { return 1; }
static inline BOOL GetOverlappedResult(HANDLE, OVERLAPPED*, ULONG* n, BOOL) { if (n) *n = 0; return 0; }
static inline BOOL HidD_GetFeature(HANDLE, void*, ULONG) { return 0; }
static inline BOOL DeleteFileW(const WCHAR*) { return 0; }
static inline DWORD GetFileAttributesW(const WCHAR*) { return INVALID_FILE_ATTRIBUTES; }
static inline DWORD GetFileAttributesA(const char*) { return INVALID_FILE_ATTRIBUTES; }
static inline BOOL SetFileTime(HANDLE, const FILETIME*, const FILETIME*, const FILETIME*) { return 0; }
static inline BOOL MoveFileExW(const WCHAR*, const WCHAR*, DWORD) { return 0; }
static inline FILE* _wfopen(const WCHAR*, const WCHAR*) { return nullptr; }
static inline int _fseeki64(FILE* f, long long o, int w) { return fseeko(f, (off_t)o, w); }
static inline long long _ftelli64(FILE* f) { return (long long)ftello(f); }
static inline const char* _wgetenv(const WCHAR*) { return nullptr; }
static inline int _putenv_s(const char* k, const char* v) { return setenv(k, v, 1); }
#ifdef __cplusplus
static inline std::string narrow(const char* s) { return s ? std::string(s) : std::string(); }
static inline std::string narrow(const WCHAR*) { return std::string(); }
#endif
static inline BOOL GlobalMemoryStatusEx(MEMORYSTATUSEX*) { return 0; }
static inline void YieldProcessor() {}
static inline unsigned int timeBeginPeriod(unsigned int) { return 0; }
static inline BOOL WaitOnAddress(volatile void*, void*, size_t, DWORD) { return 0; }
static inline void WakeByAddressSingle(void*) {}
#endif
#ifndef _KZ2_LINUX_PASS2_STUBS_
#define _KZ2_LINUX_PASS2_STUBS_
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; } GUID;
typedef struct _SP_DEVICE_INTERFACE_DATA { DWORD cbSize; GUID InterfaceClassGuid; DWORD Flags; uintptr_t Reserved; } SP_DEVICE_INTERFACE_DATA;
typedef struct _SP_DEVICE_INTERFACE_DETAIL_DATA_W { DWORD cbSize; WCHAR DevicePath[1]; } SP_DEVICE_INTERFACE_DETAIL_DATA_W;
typedef struct _HIDD_ATTRIBUTES { ULONG Size; USHORT VendorID; USHORT ProductID; USHORT VersionNumber; } HIDD_ATTRIBUTES;
typedef void* PHIDP_PREPARSED_DATA;
typedef struct _HIDP_CAPS { USHORT Usage; USHORT UsagePage; USHORT InputReportByteLength; USHORT OutputReportByteLength; USHORT FeatureReportByteLength; } HIDP_CAPS;
typedef struct _MEMORYSTATUSEX { DWORD dwLength; DWORD dwMemoryLoad; uint64_t ullTotalPhys; uint64_t ullAvailPhys; uint64_t ullTotalPageFile; uint64_t ullAvailPageFile; uint64_t ullTotalVirtual; uint64_t ullAvailVirtual; uint64_t ullAvailExtendedVirtual; } MEMORYSTATUSEX;
typedef struct _TIME_ZONE_INFORMATION { int32_t Bias; WCHAR StandardName[32]; int32_t StandardBias; WCHAR DaylightName[32]; int32_t DaylightBias; } TIME_ZONE_INFORMATION;
#define FILE_FLAG_OVERLAPPED 0x40000000u
#define PIPE_TRANSFER_TIMEOUT 3u
#define INVALID_FILE_ATTRIBUTES 0xFFFFFFFFu
#define FILE_WRITE_ATTRIBUTES 0x0100u
#define FILE_SHARE_DELETE 0x00000004u
#define FILE_FLAG_BACKUP_SEMANTICS 0x02000000u
#define MOVEFILE_WRITE_THROUGH 0x00000008u
#define MEM_RESERVE 0x2000u
#define PAGE_READWRITE 0x04u
#define THREAD_PRIORITY_HIGHEST 2
#define TIME_ZONE_ID_DAYLIGHT 2u
static inline void SetupDiDestroyDeviceInfoList(HDEVINFO) {}
static inline BOOL WinUsb_Initialize(HANDLE, WINUSB_INTERFACE_HANDLE* h) { if (h) *h = nullptr; return 0; }
static inline BOOL WinUsb_Free(WINUSB_INTERFACE_HANDLE) { return 1; }
static inline BOOL GetOverlappedResult(HANDLE, OVERLAPPED*, ULONG* n, BOOL) { if (n) *n = 0; return 0; }
static inline BOOL HidD_GetFeature(HANDLE, void*, ULONG) { return 0; }
static inline BOOL DeleteFileW(const WCHAR*) { return 0; }
static inline DWORD GetFileAttributesW(const WCHAR*) { return INVALID_FILE_ATTRIBUTES; }
static inline DWORD GetFileAttributesA(const char*) { return INVALID_FILE_ATTRIBUTES; }
static inline BOOL SetFileTime(HANDLE, const FILETIME*, const FILETIME*, const FILETIME*) { return 0; }
static inline BOOL MoveFileExW(const WCHAR*, const WCHAR*, DWORD) { return 0; }
static inline FILE* _wfopen(const WCHAR*, const WCHAR*) { return nullptr; }
static inline int _fseeki64(FILE* f, long long o, int w) { return fseeko(f, (off_t)o, w); }
static inline long long _ftelli64(FILE* f) { return (long long)ftello(f); }
static inline const char* _wgetenv(const WCHAR*) { return nullptr; }
static inline int _putenv_s(const char* k, const char* v) { return setenv(k, v, 1); }
#ifdef __cplusplus
static inline std::string narrow(const char* s) { return s ? std::string(s) : std::string(); }
static inline std::string narrow(const WCHAR*) { return std::string(); }
#endif
static inline BOOL GlobalMemoryStatusEx(MEMORYSTATUSEX*) { return 0; }
static inline void YieldProcessor() {}
static inline unsigned int timeBeginPeriod(unsigned int) { return 0; }
static inline BOOL WaitOnAddress(volatile void*, void*, size_t, DWORD) { return 0; }
static inline void WakeByAddressSingle(void*) {}
#endif
#ifndef _KZ2_LINUX_PASS3_STUBS_
#define _KZ2_LINUX_PASS3_STUBS_
#include <stdint.h>
#include <strings.h>
#include <time.h>
typedef union _ULARGE_INTEGER { struct { uint32_t LowPart; uint32_t HighPart; }; uint64_t QuadPart; } ULARGE_INTEGER;
typedef struct _EXCEPTION_RECORD { uint32_t ExceptionCode; void* ExceptionAddress; uintptr_t ExceptionInformation[4]; } EXCEPTION_RECORD;
typedef struct _EXCEPTION_POINTERS { EXCEPTION_RECORD* ExceptionRecord; void* ContextRecord; } EXCEPTION_POINTERS;
typedef struct _SYSTEMTIME { uint16_t wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds; } SYSTEMTIME;
#define EXCEPTION_CONTINUE_SEARCH 0L
#define EXCEPTION_ACCESS_VIOLATION 0xC0000005L
#define EXCEPTION_STACK_OVERFLOW 0xC00000FDL
#define MEM_RELEASE 0x8000u
#ifndef _stricmp
#define _stricmp(a, b) strcasecmp((a), (b))
#endif
static inline BOOL SetupDiEnumDeviceInterfaces(HDEVINFO, void*, const GUID*, DWORD, SP_DEVICE_INTERFACE_DATA*) { return 0; }
static inline BOOL SetupDiGetDeviceInterfaceDetailW(HDEVINFO, SP_DEVICE_INTERFACE_DATA*, void*, DWORD, DWORD*, void*) { return 0; }
static inline BOOL WinUsb_SetPipePolicy(WINUSB_INTERFACE_HANDLE, UCHAR, DWORD, DWORD, void*) { return 0; }
static inline void HidD_GetHidGuid(GUID* g) { if (g) *g = {}; }
static inline BOOL HidD_GetAttributes(HANDLE, HIDD_ATTRIBUTES*) { return 0; }
static inline BOOL HidD_GetPreparsedData(HANDLE, PHIDP_PREPARSED_DATA* p) { if (p) *p = nullptr; return 0; }
static inline int HidP_GetCaps(PHIDP_PREPARSED_DATA, HIDP_CAPS*) { return 0; }
static inline BOOL HidD_FreePreparsedData(PHIDP_PREPARSED_DATA) { return 1; }
static inline HANDLE CreateFileW(const WCHAR*, DWORD, DWORD, void*, DWORD, DWORD, HANDLE) { return nullptr; }
static inline void* VirtualAlloc(void*, size_t, DWORD, DWORD) { return nullptr; }
static inline DWORD GetTimeZoneInformation(TIME_ZONE_INFORMATION*) { return 0u; }
static inline int localtime_s(struct tm* out, const time_t* t) { return (out && t && localtime_r(t, out)) ? 0 : -1; }
static inline BOOL CopyFileW(const WCHAR*, const WCHAR*, BOOL) { return 0; }
static inline BOOL SetEndOfFile(HANDLE) { return 0; }
static inline void FlushProcessWriteBuffers() {}
static inline void WakeByAddressAll(void*) {}
static inline void GetSystemTimePreciseAsFileTime(FILETIME* ft) { if (ft) { ft->dwLowDateTime = 0; ft->dwHighDateTime = 0; } }
static inline long long _InterlockedCompareExchange128(volatile long long* dst, long long ex_hi, long long ex_lo, long long* cmp) { (void)ex_hi; (void)ex_lo; return cmp ? *cmp : 0; }
#endif
#ifndef _KZ2_LINUX_PASS5_STUBS_
#define _KZ2_LINUX_PASS5_STUBS_
#include <stdint.h>
#include <stdio.h>
#ifndef _KZ2_ULARGE_DEFINED
#define _KZ2_ULARGE_DEFINED
typedef union _KZ_ULARGE_UNION { struct { uint32_t LowPart; uint32_t HighPart; }; uint64_t QuadPart; } KZ_ULARGE_UNION;
#define QuadPart QuadPart
#endif
#define PAGE_READONLY 0x02u
#define MEM_DECOMMIT 0x4000u
#define WAIT_TIMEOUT 258u
#define THREAD_POWER_THROTTLING_CURRENT_VERSION 1u
#define THREAD_POWER_THROTTLING_EXECUTION_SPEED 1u
#define ThreadPowerThrottling 0
#define STACK_SIZE_PARAM_IS_A_RESERVATION 0x00010000u
typedef struct _THREAD_POWER_THROTTLING_STATE { uint32_t Version; uint32_t ControlMask; uint32_t StateMask; } THREAD_POWER_THROTTLING_STATE;
static inline HANDLE CreateFileW(const char*, DWORD, DWORD, void*, DWORD, DWORD, HANDLE) { return nullptr; }
static inline BOOL CopyFileW(const char*, const char*, BOOL) { return 0; }
static inline void winlite_watch_pages(void*, size_t) {}
static inline int winlite_pages_are(void*, size_t, DWORD) { return 0; }
static inline BOOL SetThreadStackGuarantee(uint32_t*) { return 1; }
static inline void* AddVectoredExceptionHandler(uint32_t, void*) { return nullptr; } // superseded
static inline void _endthreadex(unsigned) {}
#endif
#ifndef _KZ2_LINUX_PASS6_STUBS_
#define _KZ2_LINUX_PASS6_STUBS_
#include <stdint.h>
#include <stdio.h>
#define THREAD_PRIORITY_NORMAL 0
static inline BOOL VirtualFree(void*, size_t, DWORD) { return 1; }
static inline BOOL SetThreadInformation(HANDLE, int, void*, DWORD) { return 1; }
static inline uintptr_t _beginthreadex(void*, unsigned, unsigned (*)(void*), void*, unsigned, unsigned*) { return 0; }
static inline DWORD GetCurrentProcessorNumber() { return 0; }
static inline void DeleteFiber(void*) {}
static inline BOOL ConvertFiberToThread() { return 1; }
#ifndef GetCurrentThreadId
static inline DWORD GetCurrentThreadId() { return 0; }
#endif
#endif
#ifndef _KZ2_LINUX_PASS7_STUBS_
#define _KZ2_LINUX_PASS7_STUBS_
#include <stdint.h>
#include <stdio.h>
static inline void GetLocalTime(SYSTEMTIME* s) { if (s) *s = {}; }
static inline BOOL FileTimeToSystemTime(const FILETIME*, SYSTEMTIME* s) { if (s) *s = {}; return 0; }
static inline BOOL SystemTimeToTzSpecificLocalTime(const void*, const SYSTEMTIME* in, SYSTEMTIME* out) { if (out && in) *out = *in; return 0; }
static inline BOOL SystemTimeToFileTime(const SYSTEMTIME*, FILETIME* ft) { if (ft) { ft->dwLowDateTime = 0; ft->dwHighDateTime = 0; } return 0; }
static inline BOOL SetConsoleCtrlHandler(void*, BOOL) { return 1; }
#endif
#ifndef _KZ2_LINUX_PASS8_STUBS_
#define _KZ2_LINUX_PASS8_STUBS_
#include <stdint.h>
#include <stdio.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef void* (*PVECTORED_EXCEPTION_HANDLER)(EXCEPTION_POINTERS*);
static inline void* AddVectoredExceptionHandler(ULONG, PVECTORED_EXCEPTION_HANDLER) { return nullptr; }
#ifdef __cplusplus
}
#endif
#endif

#ifndef _KZ2_LINUX_CHAR_FS_OVERLOADS_
#define _KZ2_LINUX_CHAR_FS_OVERLOADS_
#include <stdio.h>
static inline BOOL GetFileAttributesExW(const char*, int, void*) { return 0; }
static inline BOOL CreateDirectoryW(const char*, void*) { return 0; }
static inline BOOL RemoveDirectoryW(const char*) { return 0; }
static inline BOOL DeleteFileW(const char*) { return 0; }
static inline DWORD GetFileAttributesW(const char*) { return INVALID_FILE_ATTRIBUTES; }
static inline BOOL MoveFileExW(const char*, const char*, DWORD) { return 0; }
static inline FILE* _wfopen(const char* path, const wchar_t*) { return fopen(path, "rb"); }
#endif
#ifndef _KZ2_LINUX_PASS9_STUBS_
#define _KZ2_LINUX_PASS9_STUBS_
#include <stdint.h>
#include <stdlib.h>
#define LONG long
#define CALLBACK
#define WINAPI
#ifndef _KZ2_EXCEPTION_RECORD_DEFINED
#define _KZ2_EXCEPTION_RECORD_DEFINED
typedef struct _KZ_EXCEPTION_RECORD { uint32_t ExceptionCode; void* ExceptionAddress; uintptr_t ExceptionInformation[4]; } KZ_EXCEPTION_RECORD;
#endif
#undef ExceptionRecord
#define ExceptionRecord ExceptionRecord
#ifdef __cplusplus
extern "C" {
#endif
typedef LONG (CALLBACK *KZ_PVECTORED_HANDLER)(EXCEPTION_POINTERS*);
static inline void* AddVectoredExceptionHandler(ULONG, KZ_PVECTORED_HANDLER) { return nullptr; }
static inline BOOL SetConsoleCtrlHandler(BOOL (WINAPI*)(DWORD), BOOL) { return 1; }
static inline const char* _wgetenv_s_utf8(const wchar_t* k) {
    if (!k) return nullptr;
    char buf[256];
    size_t n = wcstombs(buf, k, sizeof(buf) - 1);
    if (n == (size_t)-1 || n == 0) return nullptr;
    buf[n] = '\0';
    return getenv(buf);
}
#ifdef __cplusplus
}
#endif
#endif
static inline BOOL GetDiskFreeSpaceExW(const void*, ULARGE_INTEGER* free_bytes, ULARGE_INTEGER* total_bytes, ULARGE_INTEGER* total_free) { if (free_bytes) free_bytes->QuadPart = 0; if (total_bytes) total_bytes->QuadPart = 0; if (total_free) total_free->QuadPart = 0; return 1; }
