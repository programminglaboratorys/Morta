#pragma once
#include "morta/types.hpp"
#include <camera/NdkCameraManager.h>
#include <cstdint>
#include <string>

namespace morta {

typedef struct {
  int32_t camera_id = -1;
  int32_t width = -1;
  int32_t height = -1;
  int32_t orientation = 0;
  float phys_w = -1.0f;
  float phys_h = -1.0f;
  float focal_len = -1.0f;
  uint8_t facing = 0;
} CameraInfo;

struct CameraFeedState {
  ModuleFlags flags;
  // cam
  ACameraManager *manager = nullptr;
  ACameraIdList *camera_ids = nullptr;
  CameraInfo camera_info;
  std::string camera_id;
  int32_t camera_texture_id = 0;
  //
};

} // namespace morta
