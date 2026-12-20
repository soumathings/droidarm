// nbshim.c: a small "native bridge" library for Android running in a container.
//
// What it does, in plain words:
//   Android asks a native bridge to run code built for another CPU (here: ARM code on an x86_64 PC).
//   This library is that bridge. It hands all the real work to the translator that already ships
//   inside the Android image (libndk_translation.so), and it adds two things for ARM apps:
//     1. Java's os.arch property says "aarch64" instead of "x86_64".
//     2. android.os.Build only lists ARM ABIs (SUPPORTED_ABIS, CPU_ABI and friends).
//   Apps and app stores then see a normal ARM phone, so they pick ARM builds and behave the same way.
//
// How it is built:
//   With the host gcc, no Android NDK needed. The few Android C library functions we use are
//   declared by hand below and resolved when Android loads the library. See build.sh.
//
// This is original code. It contains nothing copied from any emulator vendor.
#include <stddef.h>
#include <stdint.h>
#include "jni.h"

#define TAG "nbshim"
extern int __android_log_print(int prio, const char* tag, const char* fmt, ...);
extern void* dlopen(const char* file, int mode);
extern void* dlsym(void* handle, const char* name);
extern int dlclose(void* handle);
#define LOGI(...) __android_log_print(4, TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(5, TAG, __VA_ARGS__)
#define RTLD_NOW_ 2
#define RTLD_NOLOAD_ 4

static const char* const kTranslators[] = {"/system/lib64/libndk_translation.so", "/system/lib64/libhoudini.so"};
#define kItfWords 18
#define kItfBytes (kItfWords * sizeof(void*))

__attribute__((visibility("default"), aligned(16))) unsigned char NativeBridgeItf[256];

typedef int (*InitializeFn)(const void*, const char*, const char*);
static InitializeFn g_real_initialize = 0;

static int streq(const char* a, const char* b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

static JavaVM* FindVm(void) {
    typedef jint (*GetVMsFn)(JavaVM**, jsize, jsize*);
    GetVMsFn get_vms = (GetVMsFn)dlsym((void*)0, "JNI_GetCreatedJavaVMs");
    const char* libs[] = {"libnativehelper.so", "libart.so"};
    for (int i = 0; !get_vms && i < 2; i++) {
        void* h = dlopen(libs[i], RTLD_NOW_ | RTLD_NOLOAD_);
        if (!h) h = dlopen(libs[i], RTLD_NOW_);
        if (h) get_vms = (GetVMsFn)dlsym(h, "JNI_GetCreatedJavaVMs");
    }
    if (!get_vms) { LOGW("JNI_GetCreatedJavaVMs not found"); return 0; }
    JavaVM* vm = 0; jsize n = 0;
    if (get_vms(&vm, 1, &n) != JNI_OK || n < 1) { LOGW("no JavaVM"); return 0; }
    return vm;
}

static void SetOsArch(JNIEnv* env, const char* value) {
    jclass sys = (*env)->FindClass(env, "java/lang/System");
    jmethodID m = sys ? (*env)->GetStaticMethodID(env, sys, "setUnchangeableSystemProperty",
                                                  "(Ljava/lang/String;Ljava/lang/String;)V") : 0;
    if (!m) { (*env)->ExceptionClear(env); LOGW("System.setUnchangeableSystemProperty not found"); return; }
    jstring k = (*env)->NewStringUTF(env, "os.arch");
    jstring v = (*env)->NewStringUTF(env, value);
    (*env)->CallStaticVoidMethod(env, sys, m, k, v);
    if ((*env)->ExceptionCheck(env)) { (*env)->ExceptionClear(env); LOGW("setting os.arch threw"); }
    else LOGI("os.arch set to %s", value);
}

static void SetStrArray(JNIEnv* env, jclass build, jclass strcls, const char* field, const char* const* vals, int n) {
    jfieldID f = (*env)->GetStaticFieldID(env, build, field, "[Ljava/lang/String;");
    if (!f) { (*env)->ExceptionClear(env); LOGW("Build.%s not found", field); return; }
    jobjectArray arr = (*env)->NewObjectArray(env, n, strcls, 0);
    for (int i = 0; i < n; i++) (*env)->SetObjectArrayElement(env, arr, i, (*env)->NewStringUTF(env, vals[i]));
    (*env)->SetStaticObjectField(env, build, f, arr);
    if ((*env)->ExceptionCheck(env)) { (*env)->ExceptionClear(env); LOGW("setting Build.%s threw", field); }
}

static void SetStr(JNIEnv* env, jclass build, const char* field, const char* val) {
    jfieldID f = (*env)->GetStaticFieldID(env, build, field, "Ljava/lang/String;");
    if (!f) { (*env)->ExceptionClear(env); LOGW("Build.%s not found", field); return; }
    (*env)->SetStaticObjectField(env, build, f, (*env)->NewStringUTF(env, val));
    if ((*env)->ExceptionCheck(env)) { (*env)->ExceptionClear(env); LOGW("setting Build.%s threw", field); }
}

// ARM-only view of the device for this process: no x86 ABI is visible through android.os.Build.
static void SetBuildAbis(JNIEnv* env, int is64) {
    static const char* const all64[] = {"arm64-v8a", "armeabi-v7a", "armeabi"};
    static const char* const only64[] = {"arm64-v8a"};
    static const char* const only32[] = {"armeabi-v7a", "armeabi"};
    jclass build = (*env)->FindClass(env, "android/os/Build");
    jclass strcls = (*env)->FindClass(env, "java/lang/String");
    if (!build || !strcls) { (*env)->ExceptionClear(env); LOGW("android.os.Build not found"); return; }
    if (is64) {
        SetStrArray(env, build, strcls, "SUPPORTED_ABIS", all64, 3);
        SetStrArray(env, build, strcls, "SUPPORTED_64_BIT_ABIS", only64, 1);
        SetStrArray(env, build, strcls, "SUPPORTED_32_BIT_ABIS", only32, 2);
        SetStr(env, build, "CPU_ABI", "arm64-v8a");
    } else {
        SetStrArray(env, build, strcls, "SUPPORTED_ABIS", only32, 2);
        SetStrArray(env, build, strcls, "SUPPORTED_64_BIT_ABIS", only64, 0);
        SetStrArray(env, build, strcls, "SUPPORTED_32_BIT_ABIS", only32, 2);
        SetStr(env, build, "CPU_ABI", "armeabi-v7a");
    }
    SetStr(env, build, "CPU_ABI2", "");
    LOGI("Build ABIs set to ARM-only (%s)", is64 ? "arm64" : "arm");
}

static int WrappedInitialize(const void* runtime_cbs, const char* code_cache, const char* isa) {
    int ok = g_real_initialize ? g_real_initialize(runtime_cbs, code_cache, isa) : 0;
    int is64 = isa && streq(isa, "arm64");
    int is32 = isa && streq(isa, "arm");
    if (ok && (is64 || is32)) {
        JavaVM* vm = FindVm();
        JNIEnv* env = 0;
        if (vm && (*vm)->GetEnv(vm, (void**)&env, JNI_VERSION_1_6) == JNI_OK && env) {
            SetOsArch(env, is64 ? "aarch64" : "armv7l");
            SetBuildAbis(env, is64);
        } else {
            LOGW("no JNIEnv on this thread");
        }
    }
    return ok;
}

__attribute__((constructor)) static void NbShimInit(void) {
    for (int i = 0; i < 2; i++) {
        void* h = dlopen(kTranslators[i], RTLD_NOW_);
        if (!h) continue;
        void* itf = dlsym(h, "NativeBridgeItf");
        if (!itf) { dlclose(h); continue; }
        for (size_t b = 0; b < kItfBytes; b++) NativeBridgeItf[b] = ((unsigned char*)itf)[b];
        void** slots = (void**)NativeBridgeItf;
        g_real_initialize = (InitializeFn)slots[1];  // word 0 = version, word 1 = initialize
        slots[1] = (void*)&WrappedInitialize;
        LOGI("forwarding to %s (itf version %u)", kTranslators[i], *(unsigned*)itf);
        return;
    }
    LOGW("no translator found; NativeBridgeItf left empty");
}
