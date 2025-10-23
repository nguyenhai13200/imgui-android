//
// Created by TEAMHMG on 03/09/2025.
//

#pragma once
#ifndef IL2CPP_EGL_HOOK_H
#define IL2CPP_EGL_HOOK_H

#include "Logger.h"
#include "EGL/egl.h"
#include "setup_imgui.h"
#include "render_imgui.h"
#include "input_hook.h"
#include "esp_hack.h"

EGLBoolean (*old_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface);
EGLBoolean eglSwapBuffers_hook(EGLDisplay dpy, EGLSurface surface) {
    eglQuerySurface(dpy, surface, EGL_WIDTH, &glWidth);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &glHeight);

    static bool isImguiInitialized = false;
    if (!isImguiInitialized) {
        ImGui_Init();
        isImguiInitialized = true;
    }

    ImGuiIO *io = &ImGui::GetIO();
    io->DisplaySize = ImVec2((float) glWidth, (float) glHeight);

    Input_Add();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();

    RenderImGui();
    DrawESP();

    ImGui::EndFrame();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    Input_Remove();

    return old_eglSwapBuffers(dpy, surface);
}

#endif //IL2CPP_EGL_HOOK_H
