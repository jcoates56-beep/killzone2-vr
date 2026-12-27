# OpenXR Handoff
- Repo: C:\K2XPC_src\K2XPC-source (main.cpp probe call + openxr_init.cpp pending header fix)
- Loader: C:\K2XPC_src\OpenXR-SDK\build\src\loader\openxr_loader.lib (/MT patched in build.ninja; untracked build_openxr_loader.cmd)
- Binary: C:\K2XPC_src\K2XPC-source\build\rel\kz2.exe
- Next single step: Fix windows.h/vulkan.h include order in runtime/src/openxr_init.cpp, then run cmake --build build\rel --target kz2.
