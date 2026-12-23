#pragma once
#include <jni.h>

static JavaVM *g_vm = nullptr;

extern "C" JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *) {
  g_vm = vm;
  return JNI_VERSION_1_6;
}

inline JNIEnv *GetJNIEnv() {
  if (!g_vm)
    return nullptr;
  JNIEnv *env = nullptr;
  jint res = g_vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6);
  if (res == JNI_EDETACHED) {
    if (g_vm->AttachCurrentThread(&env, nullptr) != JNI_OK)
      return nullptr;
  } else if (res != JNI_OK) {
    return nullptr;
  }
  return env;
}

// another way, look into later

// static JavaVM *g_vm = nullptr;

// void morta_init_vm(JavaVM *vm) { g_vm = vm; }

// void morta_init_env(JNIEnv *env) { env->GetJavaVM(&g_vm); }