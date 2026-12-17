#pragma once
#include <cstdint>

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