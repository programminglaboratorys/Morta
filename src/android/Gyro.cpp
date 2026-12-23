#include "Gyro.hpp"
#include "logger.hpp"

namespace morta {

int Gyro_Enable(GyroState *state) {
  state->looper = ALooper_prepare(0);
  state->sensor_manager = ASensorManager_getInstance();
  auto frameref = state->reference_frame;
  int sensor_type = 0;
  if (frameref >= 3) {
    MORTA_LOG_WARNING("Unknown reference frame %d", frameref);
    sensor_type = 15;
  } else {
    sensor_type = K_REF_FRAME_SESNORS[frameref];
  }
  state->sensor =
      ASensorManager_getDefaultSensor(state->sensor_manager, sensor_type);
  state->event_queue = ASensorManager_createEventQueue(
      state->sensor_manager, state->looper, -2, nullptr, nullptr);
}
}

} // namespace morta
