#include <raylib.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

namespace {
void DrawFrame()
{
    BeginDrawing();
    ClearBackground(Color{15, 19, 32, 255});
    DrawRectangle(360, 260, 80, 80, Color{76, 226, 191, 255});
    DrawText("Dev Build", 24, 24, 24, RAYWHITE);
    DrawFPS(680, 26);
    EndDrawing();
}
}

int main()
{
    InitWindow(800, 600, "Dungeon - Dev Build");
#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(DrawFrame, 0, true);
#else
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        DrawFrame();
    }
    CloseWindow();
#endif
    return 0;
}
