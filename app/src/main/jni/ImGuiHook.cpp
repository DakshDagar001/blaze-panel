#include "ImGuiHook.h"
#include "Aimbot.h"
#include "ESP.h"
#include "GameStructs.h"
#include "Includes/Logger.h"
#include "Includes/Macros.h"
#include "Menu/ImGuiMenu.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "imgui/imgui.h"
#include "stb_image.h"
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <GLES3/gl3.h>
#include <cstdio>
#include <cstring>
#include <dlfcn.h>

bool imgui_initialized = false;

static ImGuiContext *g_hook_context = nullptr;
static ImGuiContext *g_menu_surface_context = nullptr;
static bool g_menu_surface_initialized = false;
static int g_menu_surface_width = 0;
static int g_menu_surface_height = 0;

// Icon texture state
static GLuint g_icon_texture = 0;
static bool g_icon_load_attempted = false;
static char g_icon_path[512] = {0};
static float g_icon_btn_x = 20.0f;
static float g_icon_btn_y = 20.0f;

static void LoadIconTexture() {
  if (g_icon_load_attempted || g_icon_path[0] == '\0')
    return;
  g_icon_load_attempted = true;

  FILE *f = fopen(g_icon_path, "rb");
  if (!f) {
    LOGI("BlazeXiters: Failed to open icon file: %s", g_icon_path);
    return;
  }
  fseek(f, 0, SEEK_END);
  long fsize = ftell(f);
  fseek(f, 0, SEEK_SET);
  unsigned char *buf = (unsigned char *)malloc(fsize);
  fread(buf, 1, fsize, f);
  fclose(f);

  int w, h, channels;
  unsigned char *pixels =
      stbi_load_from_memory(buf, (int)fsize, &w, &h, &channels, 4);
  free(buf);

  if (!pixels) {
    LOGI("BlazeXiters: stbi_load_from_memory failed for icon");
    return;
  }

  glGenTextures(1, &g_icon_texture);
  glBindTexture(GL_TEXTURE_2D, g_icon_texture);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               pixels);

  stbi_image_free(pixels);
  LOGI("BlazeXiters: Icon loaded %dx%d as texture %u", w, h, g_icon_texture);
}

static void DrawFloatingToggle() {
  if (MenuState::menuOpen || !MenuState::showFloatingToggle)
    return;

  // Try to load icon texture if not yet done
  LoadIconTexture();

  float iconSize = 64.0f;

  ImGui::SetNextWindowPos(ImVec2(g_icon_btn_x, g_icon_btn_y), ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(iconSize + 16.0f, iconSize + 16.0f));

  ImGuiWindowFlags btnFlags =
      ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground |
      ImGuiWindowFlags_NoMove;

  ImGui::Begin("##toggle_btn", nullptr, btnFlags);

  if (g_icon_texture != 0) {
    // Render the icon as an image button
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1, 1, 1, 0.1f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(1, 1, 1, 0.2f));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));

    if (ImGui::ImageButton("##icon_btn", (ImTextureID)(intptr_t)g_icon_texture,
                           ImVec2(iconSize, iconSize))) {
      MenuState::menuOpen = true;
      MenuState::menuAlpha = 0.0f;
    }

    ImGui::PopStyleVar();
    ImGui::PopStyleColor(3);
  } else {
    // Fallback text button if icon failed to load
    ImGui::PushStyleColor(
        ImGuiCol_Button,
        ImGui::ColorConvertFloat4ToU32(ImVec4(0.85f, 0.05f, 0.05f, 0.85f)));
    ImGui::PushStyleColor(
        ImGuiCol_ButtonHovered,
        ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 0.15f, 0.15f, 0.95f)));
    ImGui::PushStyleColor(
        ImGuiCol_ButtonActive,
        ImGui::ColorConvertFloat4ToU32(ImVec4(0.7f, 0.05f, 0.05f, 1.0f)));
    ImGui::PushStyleColor(ImGuiCol_Text,
                          ImGui::ColorConvertFloat4ToU32(ImVec4(1, 1, 1, 1)));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 12.0f);

    if (ImGui::Button("BX", ImVec2(iconSize, iconSize))) {
      MenuState::menuOpen = true;
      MenuState::menuAlpha = 0.0f;
    }

    ImGui::PopStyleVar();
    ImGui::PopStyleColor(4);
  }

  // Dragging logic — drag the icon around the screen
  if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
    ImVec2 delta = ImGui::GetIO().MouseDelta;
    g_icon_btn_x += delta.x;
    g_icon_btn_y += delta.y;
  }

  ImGui::End();
}

static void ConfigureImGuiContext() {
  ImGuiIO &io = ImGui::GetIO();
  io.IniFilename = nullptr;

  SetupBlazeStyle();

  ImFontConfig fontCfg;
  fontCfg.SizePixels = 32.0f;
  fontCfg.OversampleH = 2;
  fontCfg.OversampleV = 2;
  io.Fonts->AddFontDefault(&fontCfg);

  ImGui_ImplOpenGL3_Init("#version 300 es");
}

EGLBoolean (*old_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface);
EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
  if (!imgui_initialized) {
    IMGUI_CHECKVERSION();
    g_hook_context = ImGui::CreateContext();
    ImGui::SetCurrentContext(g_hook_context);
    ConfigureImGuiContext();
    imgui_initialized = true;

    LOGI(OBFUSCATE("BlazeXiters ImGui initialized"));
  }
  ImGui::SetCurrentContext(g_hook_context);

  EGLint width, height;
  eglQuerySurface(dpy, surface, EGL_WIDTH, &width);
  eglQuerySurface(dpy, surface, EGL_HEIGHT, &height);

  ImGuiIO &io = ImGui::GetIO();
  io.DisplaySize = ImVec2((float)width, (float)height);

  ImGui_ImplOpenGL3_NewFrame();
  io.DeltaTime = 1.0f / 60.0f;
  ImGui::NewFrame();

  GameState::screenWidth = (float)width;
  GameState::screenHeight = (float)height;

  ProcessAimbot();
  DrawESP();
  DrawBlazeMenuAmazing();
  DrawFloatingToggle();

  ImGui::Render();

  glEnable(GL_BLEND);
  glBlendEquation(GL_FUNC_ADD);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glDisable(GL_CULL_FACE);
  glDisable(GL_DEPTH_TEST);
  glEnable(GL_SCISSOR_TEST);

  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

  return old_eglSwapBuffers(dpy, surface);
}

void SetupImGuiHook() {
  DobbyHookWrapper("libEGL.so", "eglSwapBuffers", (void *)hook_eglSwapBuffers,
                   (void **)&old_eglSwapBuffers);
  LOGI(OBFUSCATE("BlazeXiters: Hooked eglSwapBuffers"));
}

extern "C" JNIEXPORT void JNICALL
Java_com_android_support_Menu_nativeTouchEvent(JNIEnv *env, jclass clazz,
                                               jint action, jfloat x,
                                               jfloat y) {
  ImGuiContext *targetContext =
      g_menu_surface_context ? g_menu_surface_context : g_hook_context;
  if (!targetContext)
    return;

  ImGui::SetCurrentContext(targetContext);
  ImGuiIO &io = ImGui::GetIO();
  io.AddMousePosEvent(x, y);

  if (action == 0) {
    io.AddMouseButtonEvent(0, true);
  } else if (action == 1) {
    io.AddMouseButtonEvent(0, false);
  }
}

extern "C" JNIEXPORT void JNICALL
Java_com_android_support_Menu_nativeSurfaceCreated(JNIEnv *env, jclass clazz) {
  if (g_menu_surface_initialized)
    return;

  IMGUI_CHECKVERSION();
  g_menu_surface_context = ImGui::CreateContext();
  ImGui::SetCurrentContext(g_menu_surface_context);
  ConfigureImGuiContext();

  MenuState::menuOpen = true;
  MenuState::showFloatingToggle = true;
  MenuState::menuAlpha = 0.0f;
  g_menu_surface_initialized = true;

  LOGI(OBFUSCATE("BlazeXiters menu SurfaceGL initialized"));
}

extern "C" JNIEXPORT void JNICALL
Java_com_android_support_Menu_nativeSurfaceChanged(JNIEnv *env, jclass clazz,
                                                   jint width, jint height) {
  g_menu_surface_width = width;
  g_menu_surface_height = height;
}

extern "C" JNIEXPORT void JNICALL
Java_com_android_support_Menu_nativeSurfaceDraw(JNIEnv *env, jclass clazz) {
  if (!g_menu_surface_initialized || !g_menu_surface_context)
    return;

  ImGui::SetCurrentContext(g_menu_surface_context);

  int width = g_menu_surface_width > 0 ? g_menu_surface_width : 1;
  int height = g_menu_surface_height > 0 ? g_menu_surface_height : 1;

  glViewport(0, 0, width, height);
  glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
  glClear(GL_COLOR_BUFFER_BIT);

  ImGuiIO &io = ImGui::GetIO();
  io.DisplaySize = ImVec2((float)width, (float)height);
  io.DeltaTime = 1.0f / 60.0f;

  ImGui_ImplOpenGL3_NewFrame();
  ImGui::NewFrame();

  DrawBlazeMenuAmazing();
  DrawFloatingToggle();

  ImGui::Render();

  glEnable(GL_BLEND);
  glBlendEquation(GL_FUNC_ADD);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glDisable(GL_CULL_FACE);
  glDisable(GL_DEPTH_TEST);
  glEnable(GL_SCISSOR_TEST);

  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

extern "C" JNIEXPORT void JNICALL
Java_com_android_support_Menu_nativeSurfaceDestroyed(JNIEnv *env,
                                                     jclass clazz) {
  if (!g_menu_surface_initialized || !g_menu_surface_context)
    return;

  ImGui::SetCurrentContext(g_menu_surface_context);
  ImGui_ImplOpenGL3_Shutdown();
  ImGui::DestroyContext(g_menu_surface_context);
  g_menu_surface_context = nullptr;
  g_menu_surface_initialized = false;
  g_menu_surface_width = 0;
  g_menu_surface_height = 0;

  LOGI(OBFUSCATE("BlazeXiters menu SurfaceGL destroyed"));
}

extern "C" JNIEXPORT void JNICALL
Java_com_android_support_Menu_nativeSetIconPath(JNIEnv *env, jclass clazz,
                                                jstring path) {
  if (!path)
    return;
  const char *c_path = env->GetStringUTFChars(path, nullptr);
  if (c_path) {
    strncpy(g_icon_path, c_path, sizeof(g_icon_path) - 1);
    g_icon_path[sizeof(g_icon_path) - 1] = '\0';
    env->ReleaseStringUTFChars(path, c_path);
    LOGI("BlazeXiters: Received icon path %s", g_icon_path);
  }
}
