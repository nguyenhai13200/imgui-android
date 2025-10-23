//
// Created by TEAMHMG on 03/09/2025.
//

#pragma once
#ifndef IL2CPP_RENDER_IMGUI_H
#define IL2CPP_RENDER_IMGUI_H
#include "imgui/Call_ImGui.h"
#include "Config.h"

void RenderImGui() {
    ImGui::Begin("HOAN ĐẸP TRAI", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::Checkbox("###Click", &isSpam);
    ImGui::SliderInt("Speed", &tocDoSpam, 1, 5000);
    ImGui::End();
}

#endif //IL2CPP_RENDER_IMGUI_H
