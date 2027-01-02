#pragma once
#include <array>
#include <cstdint>

namespace xr_input {
struct Pose { std::array<float, 3> pos{}; std::array<float, 4> quat{0.f, 0.f, 0.f, 1.f}; bool valid = false; };
struct HandState { Pose grip; Pose aim; float trigger = 0.f; float squeeze = 0.f; uint32_t buttons = 0; };
struct FrameState { HandState left; HandState right; bool recenter_requested = false; };

bool init(void* xr_instance, void* xr_session, int64_t base_space);
void shutdown();
bool poll(int64_t predicted_display_time, FrameState& out_state);
void apply_haptics(bool right_hand, float amplitude, float duration_sec, float frequency_hz = 0.f);
}
