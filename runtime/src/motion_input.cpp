#include "xr/motion_input.h"
namespace xr_input {
bool init(void*, void*, int64_t) { return true; }
void shutdown() {}
bool poll(int64_t, FrameState& out_state) { out_state = {}; return true; }
void apply_haptics(bool, float, float, float) {}
}
