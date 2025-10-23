//
// Created by TEAMHMG on 03/09/2025.
//

#pragma once
#ifndef IL2CPP_SETUP_IMGUI_H
#define IL2CPP_SETUP_IMGUI_H
#include "imgui/Call_ImGui.h"

void ImGui_Init() {
    ImGui::CreateContext();
    ImGui_ImplOpenGL3_Init();
    ImGuiIO &io = ImGui::GetIO();
    io.DisplaySize = ImVec2((float) glWidth, (float) glHeight);

    ImGui::StyleColorsDark();
    io.Fonts->Clear();
    io.Fonts->AddFontFromMemoryTTF((void *) Lexend_Medium, Lexend_Medium_size, ImGui::CalculateFontSize(), nullptr, io.Fonts->GetGlyphRangesVietnamese());
    io.Fonts->Build();

    ImGuiStyle *style = &ImGui::GetStyle();
    style->WindowRounding = 2.5f;
    style->FrameRounding = 2.5f;
    style->ChildRounding = 2.5f;
    style->TabRounding = 2.5f;
    style->ScrollbarRounding = 1.0f;
    style->FrameBorderSize = 0.0f;
    style->WindowBorderSize = 0.00;
    style->ScrollbarSize = 20;

    style->WindowTitleAlign = ImVec2(0.5, 0.5);
    style->FramePadding = ImVec2(6, 4);
    style->ItemSpacing = ImVec2(6, 6);
    style->WindowPadding = ImVec2(6.0f, 6.0f);

    style->Colors[ImGuiCol_WindowBg] = ImColor(24, 24, 24, 204);
    style->Colors[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    style->Colors[ImGuiCol_PopupBg] = ImVec4(0.05f, 0.05f, 0.10f, 0.85f);
    style->Colors[ImGuiCol_Border] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    style->Colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

    style->Colors[ImGuiCol_FrameBg] = ImVec4(0.3f, 0.3f, 0.3f, 1.0f);
    style->Colors[ImGuiCol_FrameBgActive] = ImColor(40, 40, 40, 255);
    style->Colors[ImGuiCol_FrameBgHovered] = ImColor(40, 40, 40, 255);

    style->Colors[ImGuiCol_TitleBg] = ImColor(24, 24, 24, 229);
    style->Colors[ImGuiCol_TitleBgActive] = ImColor(24, 24, 24, 255);
    style->Colors[ImGuiCol_TitleBgCollapsed] = ImColor(24, 24, 24, 255);

    style->Colors[ImGuiCol_MenuBarBg] = ImVec4(0.15f, 0.18f, 0.22f, 1.00f);
    style->Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.20f, 0.25f, 0.30f, 0.60f);
    style->Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.55f, 0.53f, 0.55f, 0.51f);
    style->Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.56f, 0.56f, 0.56f, 1.00f);
    style->Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.56f, 0.56f, 0.56f, 0.91f);
    style->Colors[ImGuiCol_CheckMark] = ImGui::HexToImGuiColor("FF77BEF0");
    style->Colors[ImGuiCol_SliderGrab] = ImVec4(0.70f, 0.70f, 0.70f, 0.62f);
    style->Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.30f, 0.30f, 0.30f, 0.84f);

    style->Colors[ImGuiCol_Separator] = ImColor(70, 70, 70, 255);
    style->Colors[ImGuiCol_SeparatorActive] = ImColor(70, 70, 70, 255);
    style->Colors[ImGuiCol_SeparatorHovered] = ImColor(70, 70, 70, 255);

    style->Colors[ImGuiCol_Button] = ImColor(70, 70, 70, 255);
    style->Colors[ImGuiCol_ButtonActive] = ImColor(100, 100, 100, 190);
    style->Colors[ImGuiCol_ButtonHovered] = ImColor(100, 100, 100, 190);

    style->Colors[ImGuiCol_Header] = ImColor(40, 40, 40, 255);;
    style->Colors[ImGuiCol_HeaderActive] = ImColor(40, 40, 40, 255);
    style->Colors[ImGuiCol_HeaderHovered] = ImColor(40, 40, 40, 255);

    style->Colors[ImGuiCol_ResizeGrip] = ImVec4(1.00f, 1.00f, 1.00f, 0.85f);
    style->Colors[ImGuiCol_ResizeGripHovered] = ImVec4(1.00f, 1.00f, 1.00f, 0.60f);
    style->Colors[ImGuiCol_ResizeGripActive] = ImVec4(1.00f, 1.00f, 1.00f, 0.90f);
    style->Colors[ImGuiCol_PlotLines] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
    style->Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
    style->Colors[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
    style->Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
    style->Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.00f, 0.00f, 1.00f, 0.35f);


    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImGui::HexToImGuiColor("FF212421"));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImGui::HexToImGuiColor("FF292829"));

    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImGui::HexToImGuiColor("FF0075FF"));
    ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImGui::HexToImGuiColor("FF0075FF"));

    style->ScaleAllSizes(2.0f);
}

#endif //IL2CPP_SETUP_IMGUI_H
