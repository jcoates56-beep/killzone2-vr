#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <functional>
#include <string>
#include <thread>
#include "../../runtime/src/launcher.h"
#include "../../runtime/src/game_build.h"

struct Picture;
struct GlyphOutline;
struct PPUContext;
struct PadState;
struct GameBuild;

extern "C" void main_loop_start() {}
unsigned int sdl_start(unsigned int) { return 0; }
bool glyph_outline(unsigned int, int, GlyphOutline&) { return false; }

PackState pack_check(const std::filesystem::path&) { return {}; }
std::string packs_id(const std::filesystem::path*) { return {}; }

bool game_build_run(GameBuild&) { return false; }
std::filesystem::path game_install_root() { return "."; }
std::filesystem::path game_tools_root() { return "."; }
LaunchChoice launcher_run(bool direct) { LaunchChoice c; c.play = direct; return c; }

void md5(const void*, unsigned long, unsigned char* out) { if (out) std::memset(out, 0, 16); }
void random_bytes(void* dst, unsigned long n) {
    auto* p = static_cast<unsigned char*>(dst);
    for (unsigned long i = 0; i < n; ++i) p[i] = static_cast<unsigned char>(std::rand() & 0xff);
}

void sdl_window_thread(std::function<void()> fn, bool) {
    if (fn) { std::thread t(std::move(fn)); t.detach(); }
}
void sdl_window_turn() {}
void steam_hid_start() {}

int ds4_count() { return 0; }
bool ds4_start() { return false; }
bool ds4_get(int, PadState&) { return false; }
void ds4_rumble(int, unsigned char, unsigned char) {}

int xpad_count() { return 0; }
int xpad_kind(int) { return 0; }
bool xpad_get(int, PadState&) { return false; }
void pad_tilt(PadState&, float) {}
void xpad_rumble(int, unsigned char, unsigned char) {}

#define STUB_PPU(sym) void sym(PPUContext&, unsigned char*) {}
STUB_PPU(orig_0004FAA0)
STUB_PPU(orig_00062F18)
STUB_PPU(orig_000819E8)
STUB_PPU(orig_00081D00)
STUB_PPU(orig_00081F10)
STUB_PPU(orig_00082248)
STUB_PPU(orig_00082290)
STUB_PPU(orig_000822F0)
STUB_PPU(orig_00082350)
STUB_PPU(orig_00082418)
STUB_PPU(orig_000C49B0)
STUB_PPU(orig_00101CC0)
STUB_PPU(orig_00119C90)
STUB_PPU(orig_00125BF0)
STUB_PPU(orig_00173E80)
STUB_PPU(orig_00174DD8)
STUB_PPU(orig_00176040)
STUB_PPU(orig_002772E8)
STUB_PPU(orig_0027FB88)
STUB_PPU(orig_00293950)
STUB_PPU(orig_002939D0)
STUB_PPU(orig_00293A48)
STUB_PPU(orig_002D93B8)
STUB_PPU(orig_002DC278)
STUB_PPU(orig_002F6750)
STUB_PPU(orig_0039E068)
STUB_PPU(orig_0039E1E8)
STUB_PPU(orig_004DCD38)
STUB_PPU(orig_0054CE18)
STUB_PPU(orig_0066F688)
STUB_PPU(orig_00685D70)
STUB_PPU(orig_006977E0)
STUB_PPU(orig_007A84E0)
STUB_PPU(orig_009BC6C0)
STUB_PPU(sub_00061DF8)
STUB_PPU(sub_00061E20)
STUB_PPU(sub_00062070)
STUB_PPU(sub_000621A0)
STUB_PPU(sub_000622C0)
STUB_PPU(sub_00064768)
STUB_PPU(sub_00127368)
STUB_PPU(sub_00135448)
STUB_PPU(sub_00143630)
STUB_PPU(sub_001976A0)
STUB_PPU(sub_004776E8)
STUB_PPU(sub_00478BD8)
STUB_PPU(sub_0047BA48)
STUB_PPU(sub_0047E358)
STUB_PPU(sub_0049FD48)
STUB_PPU(sub_00517398)
STUB_PPU(sub_00517D18)
STUB_PPU(sub_009BA668)
STUB_PPU(sub_00B12268)
#undef STUB_PPU

extern "C" {
__attribute__((weak)) int32_t xrAcquireSwapchainImage(void*, const void*, uint32_t*) { return -1; }
__attribute__((weak)) int32_t xrBeginFrame(void*, const void*) { return -1; }
__attribute__((weak)) int32_t xrBeginSession(void*, const void*) { return -1; }
__attribute__((weak)) int32_t xrCreateInstance(const void*, void**) { return -1; }
__attribute__((weak)) int32_t xrCreateReferenceSpace(void*, const void*, void**) { return -1; }
__attribute__((weak)) int32_t xrCreateSession(void*, const void*, void**) { return -1; }
__attribute__((weak)) int32_t xrCreateSwapchain(void*, const void*, void**) { return -1; }
__attribute__((weak)) int32_t xrDestroyInstance(void*) { return 0; }
__attribute__((weak)) int32_t xrDestroySession(void*) { return 0; }
__attribute__((weak)) int32_t xrDestroySpace(void*) { return 0; }
__attribute__((weak)) int32_t xrDestroySwapchain(void*) { return 0; }
__attribute__((weak)) int32_t xrEndFrame(void*, const void*) { return -1; }
__attribute__((weak)) int32_t xrEndSession(void*) { return 0; }
__attribute__((weak)) int32_t xrEnumerateInstanceExtensionProperties(const char*, uint32_t, uint32_t*, void*) { return -1; }
__attribute__((weak)) int32_t xrEnumerateSwapchainFormats(void*, uint32_t, uint32_t*, int64_t*) { return -1; }
__attribute__((weak)) int32_t xrEnumerateSwapchainImages(void*, uint32_t, uint32_t*, void*) { return -1; }
__attribute__((weak)) int32_t xrEnumerateViewConfigurationViews(void*, uint32_t, int32_t, uint32_t, uint32_t*, void*) { return -1; }
__attribute__((weak)) int32_t xrGetInstanceProcAddr(void*, const char*, void**) { return -1; }
__attribute__((weak)) int32_t xrGetInstanceProperties(void*, void*) { return -1; }
__attribute__((weak)) int32_t xrGetSystem(void*, const void*, uint64_t*) { return -1; }
__attribute__((weak)) int32_t xrGetSystemProperties(void*, uint64_t, void*) { return -1; }
__attribute__((weak)) int32_t xrLocateViews(void*, const void*, void*, uint32_t, uint32_t*, void*) { return -1; }
__attribute__((weak)) int32_t xrPollEvent(void*, void*) { return -1; }
__attribute__((weak)) int32_t xrReleaseSwapchainImage(void*, const void*) { return -1; }
__attribute__((weak)) int32_t xrWaitFrame(void*, const void*, void*) { return -1; }
__attribute__((weak)) int32_t xrWaitSwapchainImage(void*, const void*) { return -1; }
}
