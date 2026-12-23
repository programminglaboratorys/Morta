#pragma once

#ifdef __ANDROID__
#include <android/log.h>

#define MORTA_LOG_TAG "Morta"
#define MORTA_LOG_DEBUG(...)                                                   \
  __android_log_print(ANDROID_LOG_DEBUG, MORTA_LOG_TAG, __VA_ARGS__)
#define MORTA_LOG_INFO(...)                                                    \
  __android_log_print(ANDROID_LOG_INFO, MORTA_LOG_TAG, __VA_ARGS__)
#define MORTA_LOG_WARNING(...)                                                 \
  __android_log_print(ANDROID_LOG_WARN, MORTA_LOG_TAG, __VA_ARGS__)
#define MORTA_LOG_ERROR(...)                                                   \
  __android_log_print(ANDROID_LOG_ERROR, MORTA_LOG_TAG, __VA_ARGS__)
#else
#define MORTA_LOG_DEBUG(...) ((void)0)
#define MORTA_LOG_INFO(...) ((void)0)
#define MORTA_LOG_WARNING(...) ((void)0)
#define MORTA_LOG_ERROR(...) ((void)0)
#endif
