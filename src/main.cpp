#include "project_meta.hpp"

int main()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(300, 600, "tetris");
    SetTargetFPS(240);

    rlImGuiSetup(true);

    Color background_color = SKYBLUE;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        BeginDrawing();
        ClearBackground(background_color);

        rlImGuiBegin();
        rlImGuiEnd();

        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();

    return 0;
}
