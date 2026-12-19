#pragma once
#include "logger.hpp"
#include <cstdint>
#include <jni.h>

namespace DeviceCapabilities {
// 0: success
// 1: missing arguments
// 2: failed to get the check perms method
uint8_t hasPermission(JNIEnv *env, jobject context,
                      const char *permissionName) {
  if (!env || !context || !permissionName) {
    return 1;
  }

  jclass contextClass = env->GetObjectClass(context);
  jmethodID checkSelfPermMethod = env->GetMethodID(
      contextClass, "checkSelfPermission", "(Ljava/lang/String;)I");

  if (!checkSelfPermMethod) {
    env->DeleteLocalRef(contextClass);
    return 2;
  }

  jstring jPermission = env->NewStringUTF(permissionName);

  // PackageManager.PERMISSION_GRANTED is guaranteed to be 0
  jint result = env->CallIntMethod(context, checkSelfPermMethod, jPermission);

  bool hasException = env->ExceptionCheck();
  if (hasException) {
    env->ExceptionClear();
  }

  env->DeleteLocalRef(jPermission);
  env->DeleteLocalRef(contextClass);

  return 0;
}

} // namespace DeviceCapabilities