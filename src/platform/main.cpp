#include <iostream>
#include <raylib.h>
#include <imgui.h>
#include <rlImGui.h>

#include "gameMain.h"

using namespace gameMain;

int main()
{

#if PRODUCTION_BUILD == 1
    SetTraceLogLevel(LOG_NONE); //no log output for raylib for production build
#endif // PRODUCTION_BUILD ==


    // 1. Raylib Window Configuration
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1280, 720, "Raylib + ImGui Docking Base");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

#pragma region imgui
    // Initialize rlImGui
    rlImGuiSetup(true);

    //ImGui IO Flags
    ImGuiIO& io = ImGui::GetIO();
    io.FontGlobalScale = 1.5f;

    // Enable the docking system
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
#pragma endregion


    if (!gameMain::InitGame())
    {

        return 0;
    }

    // Main Loop
    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(DARKGRAY);

#pragma region imgui
        rlImGuiBegin();

        // This creates an invisible layout layer stretched over your Raylib window viewport.
        // It uses ImGuiDockNodeFlags_PassthruCentralNode the Raylib graphics show through the background.
        ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);

        if (!gameMain::UpdateGame())
        {
            CloseWindow();
        }


        rlImGuiEnd();
#pragma endregion

        EndDrawing();
    }

    // Cleanup & Shutdown
    CloseWindow();
    gameMain::CloseGame();
    rlImGuiShutdown();

    return 0;
}