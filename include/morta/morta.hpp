#pragma once
#include <cstdint>

namespace morta {

enum class RunState : int32_t {
    Idle     = 0,
    Stopping = 1,
    Starting = 2,
    Running  = 3,
};

struct ModuleFlags {
    bool should_enable = false;
    bool enabled       = false;
    bool active        = false;
};

struct State {
    RunState run_state = RunState::Idle;
    ModuleFlags camera;
    ModuleFlags gyro;
    ModuleFlags ar; // planned
    ModuleFlags detection; // planned
    ModuleFlags segmentation; // not used
    ModuleFlags sample; // not used
};

struct Modules {
    
}

extern State g_morta;

} // namespace morta