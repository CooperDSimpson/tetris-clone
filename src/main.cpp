#include "project_meta.hpp"
#include "grid.hpp"

int main(){

    const Color I_PIECE_CYAN    = { 0, 255, 255, 255 };
    const Color J_PIECE_BLUE    = { 0, 0, 255, 255 };
    const Color L_PIECE_ORANGE  = { 255, 165, 0, 255 };
    const Color O_PIECE_YELLOW  = { 255, 255, 0, 255 };
    const Color S_PIECE_GREEN   = { 0, 255, 0, 255 };
    const Color T_PIECE_PURPLE  = { 128, 0, 128, 255 };
    const Color Z_PIECE_RED     = { 255, 0, 0, 255 };
    const Color BACKGROUND_BLACK = { 0, 0, 0, 255 };

    Grid grid;
    grid.Print();

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(300, 600, "tetris");
    SetTargetFPS(240);

    rlImGuiSetup(true);

    while (!WindowShouldClose()){
        float dt = GetFrameTime();
        BeginDrawing();
        ClearBackground(BACKGROUND_BLACK);

        grid.Draw();

        rlImGuiBegin();
        rlImGuiEnd();

        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();

    return 0;
}
