#ifndef IMGUI_HOOK_H
#define IMGUI_HOOK_H

#include <jni.h>

void SetupImGuiHook();

// Exported for Java to call when touching screen
extern "C" JNIEXPORT void JNICALL
Java_com_android_support_Menu_nativeTouchEvent(JNIEnv* env, jclass clazz, jint action, jfloat x, jfloat y);

#endif // IMGUI_HOOK_H
