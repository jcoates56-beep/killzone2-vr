#pragma once
#include <cstdint>
#include <cstring>
#include <mutex>

struct XrViewSnapshot {
    int64_t display_time = 0;
    uint32_t view_count = 0;
    float poses14[14]{}; // per eye: px, py, pz, ox, oy, oz, ow
    float fovs8[8]{};    // per eye: left, right, up, down
    bool valid = false;
};

inline std::mutex& xr_view_mutex() {
    static std::mutex m;
    return m;
}

inline XrViewSnapshot& xr_view_state() {
    static XrViewSnapshot s;
    return s;
}

inline void xr_publish_views(int64_t display_time, uint32_t count, const float* poses14, const float* fovs8, bool valid) {
    std::lock_guard<std::mutex> lock(xr_view_mutex());
    auto& s = xr_view_state();
    s.display_time = display_time;
    s.view_count = valid ? (count > 2 ? 2 : count) : 0;
    s.valid = valid && s.view_count > 0;
    if (poses14) std::memcpy(s.poses14, poses14, sizeof(s.poses14));
    if (fovs8) std::memcpy(s.fovs8, fovs8, sizeof(s.fovs8));
}

inline bool xr_read_views(XrViewSnapshot& out) {
    std::lock_guard<std::mutex> lock(xr_view_mutex());
    out = xr_view_state();
    return out.valid && out.view_count > 0;
}

inline bool xr_eye_relative_offset(uint32_t eye, float out_delta[3]) {
    XrViewSnapshot s;
    if (!xr_read_views(s) || s.view_count < 2 || eye >= 2 || !out_delta) return false;
    const float* l = &s.poses14[0];
    const float* r = &s.poses14[7];
    const float cx = 0.5f * (l[0] + r[0]);
    const float cy = 0.5f * (l[1] + r[1]);
    const float cz = 0.5f * (l[2] + r[2]);
    const float* e = (eye == 0) ? l : r;
    out_delta[0] = e[0] - cx;
    out_delta[1] = e[1] - cy;
    out_delta[2] = e[2] - cz;
    return true;
}
