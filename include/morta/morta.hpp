#pragma once
#include <cstdint>
#include "morta_types.hpp"

namespace morta {


struct State {
    RunState run_state = RunState::Idle;
    ModuleFlags camera;
    ModuleFlags gyro;
    ModuleFlags ar; // planned
    ModuleFlags detection; // planned
    ModuleFlags segmentation; // not used
    ModuleFlags sample; // not used
};

extern State g_morta;

} // namespace morta