#include "CameraFeed.hpp"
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

} // namespace morta

#undef MORTA_CAMERAFEED_READMATE
