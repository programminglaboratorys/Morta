#pragma once
#include <jni.h>

static JavaVM *g_vm = nullptr;

extern "C" JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *) {
  g_vm = vm;
  return JNI_VERSION_1_6;
}

// another way, later

// static JavaVM *g_vm = nullptr;

// void morta_init_vm(JavaVM *vm) { g_vm = vm; }

// void morta_init_env(JNIEnv *env) { env->GetJavaVM(&g_vm); }