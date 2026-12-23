#pragma once
#include "JNI.hpp"
#include "morta/types.hpp"

//
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
//
#include <android/native_window_jni.h>
#include <jni.h>
//
#include <camera/NdkCameraCaptureSession.h>
#include <camera/NdkCameraDevice.h>
#include <camera/NdkCameraManager.h>
//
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

struct CameraFeedSessionManager {
  jobject surface_texture = nullptr;
  jobject surface = nullptr;
  ANativeWindow *window = nullptr;
  ACameraOutputTarget *output_target = nullptr;
  ACaptureSessionOutput *session_output = nullptr;
  ACaptureSessionOutputContainer *output_container = nullptr;
  ACameraCaptureSession *capture_session = nullptr;
  ACaptureRequest *capture_request = nullptr;
  void *texture_handle = nullptr;
};

struct CameraFeedState {
  ModuleFlags flags;
  // cam
  ACameraManager *manager = nullptr;
  ACameraIdList *camera_ids = nullptr;
  ACameraDevice *camera_device = nullptr;
  CameraInfo camera_info;
  std::string camera_id;
  GLuint camera_texture_id = 0;
  CameraFeedSessionManager session;
  ACameraDevice_StateCallbacks device_callbacks = {};
  //
};

} // namespace morta
