#pragma once
#include <cstdint>
#include "types.hpp"
#include "CameraFeed.hpp"

namespace morta {


struct State {
    RunState run_state = RunState::Idle;
    CameraFeedState camera;
    ModuleFlags gyro;
    ModuleFlags ar; // planned
    ModuleFlags detection; // planned
    ModuleFlags segmentation; // not used
    ModuleFlags sample; // not used
};

extern State g_morta;

} // namespace morta