#include <android/looper.h>
#include <android/sensor.h>

namespace morta {

struct GyroState {
  // NOTE: maybe looper can be stored in the global state instead of here
  ALooper *looper = nullptr;
  ASensorManager *sensorManager = nullptr;
  ASensor *sensor = nullptr;
  ASensorEventQueue *eventQueue = nullptr;
  //
  int reference_frame = 0;
};

} // namespace morta