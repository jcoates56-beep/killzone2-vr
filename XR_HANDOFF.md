# Killzone 2 VR — Overarching Goal & Handoff

## Overarching Goal (Keep Alive Across Sessions)
- Target: Standalone Killzone 2 VR mod on the **Steam Frame**.
- Rendering: Move from the current OpenXR mono-to-quad baseline in `vk.cpp` to **true stereo rendering** (per-eye views, proper projection/offset in `state.cpp` and separate left/right eye buffers).
- Motion Controls & Polish: Once stereo rendering works, bring motion controls and level-by-level configuration up to the standard of **Titanfall VR** and especially **F.E.A.R. VR by The Free Mics**.
- Repo: `C:\K2XPC_src\K2XPC-source` (origin: `https://github.com/jcoates56-beep/killzone2-vr.git`).

## Current Technical State
- Loader: `C:\K2XPC_src\OpenXR-SDK\build\src\loader\openxr_loader.lib` (/MT patched in build.ninja; untracked `build_openxr_loader.cmd`)
- Binary: `C:\K2XPC_src\K2XPC-source\build\rel\kz2.exe` (builds cleanly; `ninja: no work to do`).
- `runtime/src/openxr_init.cpp`: `<windows.h>` / `<unknwn.h>` include order already fixed.
- `runtime/src/openxr_views.h`: Thread-safe `xr_publish_views` / `xr_read_views` / `xr_eye_relative_offset` implemented.
- `runtime/src/gpu/state.cpp`: `xr_apply_vu_eye_offset` has `v[0] -= delta[0]` commented out (line ~417) and `emit_right_eye = false` (line ~579) from sanity testing.
- `runtime/src/gpu/vk.cpp`: Currently blits the single presented desktop frame (`b.present.src->i`) to every OpenXR swapchain layer (`layer_n`) as a mono-to-quad baseline.

## Immediate Next Step
- Inspect how `b.present.src` and per-eye render targets can be separated in `runtime/src/gpu/vk.cpp` and `state.cpp` to move from mono-blit to true stereo rendering.

## Overarching Goal & Templates
- Universal 3-layer VR port orchestrator for Steam Frame standalone (Scanner/Router, Per-Engine Injection, Unified OpenXR Output).
- Foundation template: Killzone 2 (current active work).
- Second template: BioShock (next target after Killzone 2 foundation).

## Repositories
- Foundation/runtime repo: `https://github.com/jcoates56-beep/killzone2-vr.git` (Killzone-2-VR)
- Orchestrator repo: `https://github.com/jcoates56-beep/vr-port-orchestrator.git` (`~/vr-port-orchestrator`, local `validate.py` present)
