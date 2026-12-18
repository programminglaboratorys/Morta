#pragma once
#include <cstdint>
#include "morta/types.hpp"
namespace morta {

typedef struct {
    int32_t width = 0;
    int32_t height = 0;
    int32_t orientation = 0;
    float   phys_w = 0.0f;
    float   phys_h = 0.0f;
    float   focal_len = 0.0f;
    uint8_t facing = 0;
} CameraInfo;

struct CameraFeedState {
    ModuleFlags flags;
    int camera_texture_id = 0;

};


} // morta

