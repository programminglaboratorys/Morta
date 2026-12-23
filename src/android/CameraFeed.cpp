#include "CameraFeed.hpp"
#include "JNI.hpp"
#include "logger.hpp"
#include <camera/NdkCameraManager.h>
#include <camera/NdkCameraMetadata.h>
#include <jni.h>
#include <vector>

namespace morta {

// CameraFeed_CreateSurfaceTexture(CameraFeedState* camera_feed) {
//     if (cameraTextureId_ != 0) {
//         glDeleteTextures(1, &cameraTextureId_);
//         cameraTextureId_ = 0;
//     }z
//     glGenTextures(1, &cameraTextureId_);
//     glBindTexture(GL_TEXTURE_EXTERNAL_OES, cameraTextureId_);
//     glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MIN_FILTER,
//     GL_LINEAR); glTexParameteri(GL_TEXTURE_EXTERNAL_OES,
//     GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//     glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_S,
//     GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_EXTERNAL_OES,
//     GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); texturePointers_[0] =
//     reinterpret_cast<void*>(static_cast<uintptr_t>(cameraTextureId_));
// }

#define MORTA_CAMERAFEED_READMATE(tag, min_count, entry)                       \
  (ACameraMetadata_getConstEntry(metadata, (tag), &(entry)) == ACAMERA_OK &&   \
   (entry).count >= (min_count))

std::vector<CameraInfo> CameraFeed_GetAllCameraInfo() {
  std::vector<CameraInfo> cameras;

  ACameraManager *manager = ACameraManager_create();
  if (!manager)
    return cameras;

  ACameraIdList *cameraIds = nullptr;
  if (ACameraManager_getCameraIdList(manager, &cameraIds) != ACAMERA_OK ||
      !cameraIds) {
    MORTA_LOG_ERROR("getAllCameraInfo() unable to get camera id list");
    ACameraManager_delete(manager);
    return cameras;
  }

  cameras.reserve(cameraIds->numCameras);

  for (int i = 0; i < cameraIds->numCameras; ++i) {
    ACameraMetadata *metadata = nullptr;
    if (ACameraManager_getCameraCharacteristics(
            manager, cameraIds->cameraIds[i], &metadata) != ACAMERA_OK ||
        !metadata) {
      MORTA_LOG_ERROR(
          "getAllCameraInfo() unable to get camera characteristics");
      continue;
    }

    CameraInfo info{};
    ACameraMetadata_const_entry entry{};

    if (MORTA_CAMERAFEED_READMATE(ACAMERA_SENSOR_INFO_PIXEL_ARRAY_SIZE, 2,
                                  entry)) {
      info.width = entry.data.i32[0];
      info.height = entry.data.i32[1];
    }

    if (MORTA_CAMERAFEED_READMATE(ACAMERA_SENSOR_ORIENTATION, 1, entry)) {
      info.orientation = entry.data.i32[0];
    }

    if (MORTA_CAMERAFEED_READMATE(ACAMERA_SENSOR_INFO_PHYSICAL_SIZE, 2,
                                  entry)) {
      info.phys_w = entry.data.f[0];
      info.phys_h = entry.data.f[1];
    }

    if (MORTA_CAMERAFEED_READMATE(ACAMERA_LENS_INFO_AVAILABLE_FOCAL_LENGTHS, 1,
                                  entry)) {
      info.focal_len = entry.data.f[0];
    }

    if (MORTA_CAMERAFEED_READMATE(ACAMERA_LENS_FACING, 1, entry)) {
      info.facing = entry.data.u8[0];
    }

    cameras.push_back(info);
    ACameraMetadata_free(metadata);
  }

  ACameraManager_deleteCameraIdList(cameraIds);
  ACameraManager_delete(manager);

  return cameras;
}

int CameraFeed_Enable(CameraFeedState *state) {
  ACameraManager *manager = ACameraManager_create();
  if (!manager) {
    MORTA_LOG_ERROR("CameraFeed_Enable() unable to create camera manager");
    return 1;
  }

  ACameraIdList *camera_ids = nullptr;
  if (ACameraManager_getCameraIdList(manager, &camera_ids) != ACAMERA_OK ||
      !camera_ids) {
    MORTA_LOG_ERROR("CameraFeed_Enable() unable to get camera id list");
    ACameraManager_delete(manager);
    return 2;
  }

  for (int i = 0; i < camera_ids->numCameras; ++i) {
    ACameraMetadata *metadata = nullptr;

    if (ACameraManager_getCameraCharacteristics(
            manager, camera_ids->cameraIds[i], &metadata) != ACAMERA_OK ||
        !metadata) {
      // TODO: log the camera id
      MORTA_LOG_ERROR(
          "CameraFeed_Enable() unable to get camera characteristics");
      continue;
    }

    CameraInfo info{};
    ACameraMetadata_const_entry entry{};

    info.camera_id = i;

    // get all camera info
    if (MORTA_CAMERAFEED_READMATE(ACAMERA_LENS_FACING, 1, entry)) {
      info.facing = entry.data.u8[0];
      if (info.facing != ACAMERA_LENS_FACING_BACK) {
        ACameraMetadata_free(metadata);
        continue; // skip non back facing cameras
      }
    } else {
      // TODO: log the id
      MORTA_LOG_ERROR("CameraFeed_Enable() unable to get ACAMERA_LENS_FACING");
      ACameraMetadata_free(metadata);
      continue;
    }

    if (MORTA_CAMERAFEED_READMATE(ACAMERA_SENSOR_INFO_PIXEL_ARRAY_SIZE, 2,
                                  entry)) {
      info.width = entry.data.i32[0];
      info.height = entry.data.i32[1];
    }

    if (MORTA_CAMERAFEED_READMATE(ACAMERA_SENSOR_ORIENTATION, 1, entry)) {
      info.orientation = entry.data.i32[0];
    }

    if (MORTA_CAMERAFEED_READMATE(ACAMERA_SENSOR_INFO_PHYSICAL_SIZE, 2,
                                  entry)) {
      info.phys_w = entry.data.f[0];
      info.phys_h = entry.data.f[1];
    }

    if (MORTA_CAMERAFEED_READMATE(ACAMERA_LENS_INFO_AVAILABLE_FOCAL_LENGTHS, 1,
                                  entry)) {
      info.focal_len = entry.data.f[0];
    }

    state->camera_id =
        camera_ids->cameraIds[i]; // copys the const char* to a std::string
    state->camera_info = info;    // save our back facing camera data
    ACameraMetadata_free(metadata);
    break; // we found our back facing camera
  }

  if (state->camera_id.empty()) {
    // TODO: log camera information for debugging
    MORTA_LOG_DEBUG("CameraFeed_Enable() found back facing camera!");
  } else {
    MORTA_LOG_DEBUG("CameraFeed_Enable() no camera was found");
  }

  state->manager = manager;
  state->camera_ids = camera_ids;

  return 0;
}

static void OnCameraDisconnected(void *, ACameraDevice *) {
  MORTA_LOG_ERROR("CameraFeed: camera device disconnected");
}

static void OnCameraError(void *, ACameraDevice *, int error) {
  MORTA_LOG_ERROR("CameraFeed: camera device error %d", error);
}

static void OnSessionClosed(void *, ACameraCaptureSession *) {}
static void OnSessionReady(void *, ACameraCaptureSession *) {}
static void OnSessionActive(void *, ACameraCaptureSession *) {}

void Camerafeed_Activate(CameraFeedState *state) {
  if (!state || !state->manager || state->camera_id.empty()) {
    MORTA_LOG_ERROR("Camerafeed_Activate() called without a valid camera");
    return;
  }

  JNIEnv *env = GetJNIEnv();
  if (!env) {
    MORTA_LOG_ERROR("Camerafeed_Activate() failed to get JNIEnv");
    return;
  }

  CameraFeedSessionManager &session = state->session;

  glGenTextures(1, &state->camera_texture_id);
  glBindTexture(GL_TEXTURE_EXTERNAL_OES, state->camera_texture_id);
  glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  jclass st_cls = env->FindClass("android/graphics/SurfaceTexture");
  jmethodID st_ctor = env->GetMethodID(st_cls, "<init>", "(I)V");
  jobject st_local =
      env->NewObject(st_cls, st_ctor, (jint)state->camera_texture_id);
  session.surface_texture = env->NewGlobalRef(st_local);
  env->DeleteLocalRef(st_local);

  jmethodID set_size =
      env->GetMethodID(st_cls, "setDefaultBufferSize", "(II)V");
  env->CallVoidMethod(session.surface_texture, set_size,
                      state->camera_info.width, state->camera_info.height);
  env->DeleteLocalRef(st_cls);

  jclass surf_cls = env->FindClass("android/view/Surface");
  jmethodID surf_ctor = env->GetMethodID(
      surf_cls, "<init>", "(Landroid/graphics/SurfaceTexture;)V");
  jobject surf_local =
      env->NewObject(surf_cls, surf_ctor, session.surface_texture);
  session.surface = env->NewGlobalRef(surf_local);
  env->DeleteLocalRef(surf_local);
  env->DeleteLocalRef(surf_cls);

  session.window = ANativeWindow_fromSurface(env, session.surface);
  if (!session.window) {
    MORTA_LOG_ERROR("Camerafeed_Activate() ANativeWindow_fromSurface failed");
    return;
  }

  state->device_callbacks = {};
  state->device_callbacks.onDisconnected = OnCameraDisconnected;
  state->device_callbacks.onError = OnCameraError;

  camera_status_t status = ACameraManager_openCamera(
      state->manager, state->camera_id.c_str(), &state->device_callbacks,
      &state->camera_device);
  if (status != ACAMERA_OK || !state->camera_device) {
    MORTA_LOG_ERROR("Camerafeed_Activate() openCamera failed: %d", status);
    return;
  }

  ACaptureSessionOutputContainer_create(&session.output_container);
  ACaptureSessionOutput_create(session.window, &session.session_output);
  ACaptureSessionOutputContainer_add(session.output_container,
                                     session.session_output);

  ACameraCaptureSession_stateCallbacks session_callbacks = {};
  session_callbacks.onClosed = OnSessionClosed;
  session_callbacks.onReady = OnSessionReady;
  session_callbacks.onActive = OnSessionActive;

  status = ACameraDevice_createCaptureSession(
      state->camera_device, session.output_container, &session_callbacks,
      &session.capture_session);
  if (status != ACAMERA_OK || !session.capture_session) {
    MORTA_LOG_ERROR("Camerafeed_Activate() createCaptureSession failed: %d",
                    status);
    return;
  }

  ACameraDevice_createCaptureRequest(state->camera_device, TEMPLATE_RECORD,
                                     &session.capture_request);
  ACameraOutputTarget_create(session.window, &session.output_target);
  ACaptureRequest_addTarget(session.capture_request, session.output_target);

  status = ACameraCaptureSession_setRepeatingRequest(
      session.capture_session, nullptr, 1, &session.capture_request, nullptr);
  if (status != ACAMERA_OK) {
    MORTA_LOG_ERROR("Camerafeed_Activate() setRepeatingRequest failed: %d",
                    status);
  }
}

void Camerafeed_OpenCamera(CameraFeedState *state) {}

// void Camerafeed_IsValid(CameraFeedState *state) {}

} // namespace morta

#undef MORTA_CAMERAFEED_READMATE
