#include <android/looper.h>
#include <android/sensor.h>

namespace morta {

static const int K_REF_FRAME_SESNORS[3] = {15, 11, 15};

struct GyroState {
  // NOTE: maybe looper can be stored in the global state instead of here
  ALooper *looper = nullptr;
  ASensorManager *sensor_manager = nullptr;
  const ASensor *rotation_sensor = nullptr;
  ASensorEventQueue *event_queue = nullptr;

  //
  float raw[4];
  int reference_frame = 0;
};

} // namespace morta