#pragma once
#include "morta/types.hpp"
#include <camera/NdkCameraManager.h>
#include <cstdint>
#include <string>


namespace morta {

typedef struct {
  int32_t width = 0;
  int32_t height = 0;
  int32_t orientation = 0;
  float phys_w = 0.0f;
  float phys_h = 0.0f;
  float focal_len = 0.0f;
  uint8_t facing = 0;
} CameraInfo;

struct CameraFeedState {
  ModuleFlags flags;
  //
  ACameraManager *manager;
  std::string camera_id;
  int camera_texture_id = 0;
  uint32_t referenceFrame = 0;
};

} // namespace morta
