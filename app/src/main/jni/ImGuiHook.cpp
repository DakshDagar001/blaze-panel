#include "ImGuiHook.h"
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <GLES3/gl3.h>
#include <dlfcn.h>
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "Includes/Macros.h"
#include "Includes/Logger.h"
#include "Menu/ImGuiMenu.h"

bool imgui_initialized = false;

EGLBoolean (*old_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface);
EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
    if (!imgui_initialized) {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = NULL;

        // Apply the BlazeXiters custom dark theme
        SetupBlazeStyle();

        // Scale fonts for mobile — use a larger default size
        ImFontConfig fontCfg;
        fontCfg.SizePixels = 32.0f;  // Larger for mobile readability
        fontCfg.OversampleH = 2;
        fontCfg.OversampleV = 2;
        io.Fonts->AddFontDefault(&fontCfg);

        ImGui_ImplOpenGL3_Init("#version 300 es");
        imgui_initialized = true;

        LOGI(OBFUSCATE("BlazeXiters ImGui initialized"));
    }

    EGLint width, height;
    eglQuerySurface(dpy, surface, EGL_WIDTH, &width);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &height);

    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2((float)width, (float)height);

    ImGui_ImplOpenGL3_NewFrame();
    io.DeltaTime = 1.0f / 60.0f;
    ImGui::NewFrame();

    // ── Draw the BlazeXiters Menu ──
    DrawBlazeMenu();

    // ── Draw floating toggle button when menu is closed ──
    if (!MenuState::menuOpen && MenuState::showFloatingToggle) {
        ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiCond_Once);
        ImGui::SetNextWindowSize(ImVec2(120, 50));

        ImGuiWindowFlags btnFlags = ImGuiWindowFlags_NoTitleBar
                                  | ImGuiWindowFlags_NoResize
                                  | ImGuiWindowFlags_NoScrollbar
                                  | ImGuiWindowFlags_NoBackground;

        ImGui::Begin("##toggle_btn", nullptr, btnFlags);

        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::ColorConvertFloat4ToU32(ImVec4(0.00f, 0.45f, 0.65f, 0.85f)));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImGui::ColorConvertFloat4ToU32(ImVec4(0.00f, 0.75f, 1.00f, 0.95f)));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImGui::ColorConvertFloat4ToU32(ImVec4(0.00f, 0.55f, 0.80f, 1.00f)));
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 1.0f, 1.0f, 1.0f)));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 12.0f);

        if (ImGui::Button("BLAZE", ImVec2(100, 36))) {
            MenuState::menuOpen = true;
            MenuState::menuAlpha = 0.0f; // Reset fade-in
        }

        ImGui::PopStyleVar();
        ImGui::PopStyleColor(4);

        ImGui::End();
    }

    ImGui::Render();

    // Render ImGui draw data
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
    DobbyHookWrapper("libEGL.so", "eglSwapBuffers", (void*)hook_eglSwapBuffers, (void**)&old_eglSwapBuffers);
    LOGI(OBFUSCATE("BlazeXiters: Hooked eglSwapBuffers"));
}

extern "C" JNIEXPORT void JNICALL
Java_com_android_support_Menu_nativeTouchEvent(JNIEnv* env, jclass clazz, jint action, jfloat x, jfloat y) {
    if (!imgui_initialized) return;

    ImGuiIO& io = ImGui::GetIO();
    io.AddMousePosEvent(x, y);

    // Android MotionEvent actions:
    // ACTION_DOWN = 0, ACTION_UP = 1, ACTION_MOVE = 2
    if (action == 0) {
        io.AddMouseButtonEvent(0, true);
    } else if (action == 1) {
        io.AddMouseButtonEvent(0, false);
    }
}
