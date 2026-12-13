#include <raylib.h>
#include "sim/Grid.hpp"
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

namespace {
constexpr int columns = 40;
constexpr int rows = 30;
constexpr int tileSize = 20;

Grid MakeRoom()
{
    Grid dungeon(columns, rows);
    for (int y = 8; y < 22; ++y) {
        for (int x = 10; x < 30; ++x) {
            dungeon.set(x, y, Tile::Floor);
        }
    }
    return dungeon;
}

const Grid dungeon = MakeRoom();

void DrawFrame()
{
    BeginDrawing();
    ClearBackground(Color{15, 19, 32, 255});
    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < columns; ++x) {
            const bool isFloor = dungeon.get(x, y) == Tile::Floor;
            const Color color = isFloor ? Color{174, 182, 198, 255}
                                        : Color{44, 49, 63, 255};
            DrawRectangle(x * tileSize, y * tileSize,
                          tileSize - 1, tileSize - 1, color);
        }
    }
    DrawText("Dev Build", 24, 24, 24, RAYWHITE);
    DrawFPS(680, 26);
    EndDrawing();
}
}

int main()
{
    InitWindow(columns * tileSize, rows * tileSize, "Dungeon - Dev Build");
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
