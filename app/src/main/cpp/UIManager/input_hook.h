//
// Created by TEAMHMG on 03/09/2025.
//

#pragma once
#ifndef IL2CPP_INPUT_HOOK_H
#define IL2CPP_INPUT_HOOK_H

#include "imgui/Call_ImGui.h"
#include "Tools/Tools.h"
#include "API/Il2CppApi.h"
#include "mutex"

enum TouchPhase {
    Began = 0,
    Moved = 1,
    Stationary = 2,
    Ended = 3,
    Canceled = 4
};

enum TouchType {
    Direct = 0,
    Indirect = 1,
    Stylus = 2
};

struct Touch {
    int m_FingerId; // 0x10
    Vector2 m_Position; // 0x14
    Vector2 m_RawPosition; // 0x1c
    Vector2 m_PositionDelta; // 0x24
    float m_TimeDelta; // 0x2c
    int m_TapCount; // 0x30
    TouchPhase m_Phase; // 0x34
    TouchType m_Type; // 0x38
    float m_Pressure; // 0x3c
    float m_maximumPossiblePressure; // 0x40
    float m_Radius; // 0x44
    float m_RadiusVariance; // 0x48
    float m_AltitudeAngle; // 0x4c
    float m_AzimuthAngle;
};

std::vector<TouchPhase> touch_phases;
static ImVec2 touch_pos;
static bool should_clear_mouse_pos = false;
static std::mutex g_input_hook_mutex;


//Game Liên Quân
//Touch (*old_GetTouch)(...);
//Touch GetTouch(void* instance, int index) {
//    std::lock_guard<std::mutex> lock(g_input_hook_mutex);
//    Touch touch = old_GetTouch(instance, index);
//    if (index == 0) {
//        if (ImGui::GetCurrentContext() == nullptr) {
//            return touch;
//        }
//        ImGuiIO* io = &ImGui::GetIO();
//        touch_pos = ImVec2(touch.m_Position.x, io->DisplaySize.y - touch.m_Position.y);
//        TouchPhase currentPhase = touch.m_Phase;
//        io->MousePos = touch_pos;
//        switch (currentPhase) {
//            case TouchPhase::Began:
//            case TouchPhase::Ended:
//            case TouchPhase::Canceled: {
//                touch_phases.push_back(currentPhase);
//                break;
//            }
//            default:
//                break;
//        }
//    }
//    return touch;
//}

// Game Play Together
void (*old_GetTouch)(...);
void GetTouch(int index, int *id, Vector2 *pos, TouchPhase *phase) {
    std::lock_guard<std::mutex> lock(g_input_hook_mutex);
    old_GetTouch(index, id, pos, phase);
    if (pos == nullptr || phase == nullptr) {
        return;
    }
    if (index == 0) {
        if (ImGui::GetCurrentContext() == nullptr) {
            return;
        }
        ImGuiIO *io = &ImGui::GetIO();
        TouchPhase currentPhase = *phase;
        io->MousePos = ImVec2(pos->x, io->DisplaySize.y - pos->y);
        switch (currentPhase) {
            case TouchPhase::Began:
            case TouchPhase::Ended:
            case TouchPhase::Canceled: {
                if (touch_phases.size() > 100) {
                    touch_phases.erase(touch_phases.begin());
                }
                touch_phases.push_back(currentPhase);
                break;
            }
            default:
                break;
        }
    }
}




void Input_Add() {
    std::lock_guard<std::mutex> lock(g_input_hook_mutex);
    ImGuiIO* io = &ImGui::GetIO();
    static bool is_touch_in_window = false;
    static bool isShowInfoLoading = false;

    if (!touch_phases.empty()) {
        auto phase = touch_phases.front();
        switch (phase) {
            case TouchPhase::Began:
                io->MouseDown[0] = true;
                break;
            case TouchPhase::Ended:
            case TouchPhase::Canceled:
                io->MouseDown[0] = false;
                should_clear_mouse_pos = true;
                break;
            default:
                break;
        }
        touch_phases.erase(touch_phases.begin());
    }
}

void Input_Remove() {
    std::lock_guard<std::mutex> lock(g_input_hook_mutex);
    ImGuiIO* io = &ImGui::GetIO();
    if (should_clear_mouse_pos) {
        io->MousePos = ImVec2(-1, -1);
        should_clear_mouse_pos = false;
    }
}

void InitInputHook() {
//    Class* BaseInput = FindClass("UnityEngine.EventSystems.BaseInput");
//    if (BaseInput) {
//        Method* GetTouchMethod = BaseInput->get_method("GetTouch", 1);
//        if (GetTouchMethod) {
//            LOGI("Found BaseInput::GetTouch method");
//            Tools::Hook(GetTouchMethod->methodPointer, (void *) GetTouch1, (void **) &old_GetTouch1);
//        }
//    }
    Class* CwInput = FindClass("CW.Common.CwInput");
    if (CwInput) {
        Method* GetTouchMethod = CwInput->get_method("GetTouch", 4);
        if (GetTouchMethod) {
            LOGI("Found CwInput::GetTouch method");
            Tools::Hook(GetTouchMethod->methodPointer, (void *) GetTouch, (void **) &old_GetTouch);
        }
    }

}


#endif //IL2CPP_INPUT_HOOK_H
