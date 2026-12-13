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
Texture2D terrain{};

bool IsFloor(int x, int y)
{
    return dungeon.inBounds(x, y) && dungeon.get(x, y) == Tile::Floor;
}

void DrawFloor(int x, int y)
{
    // Repeat the stone center of the island sprite. Include its rocky
    // border only on exposed sides, including the cliff below the room.
    const int left = IsFloor(x - 1, y) ? 0 : 20;
    const int right = IsFloor(x + 1, y) ? 0 : 20;
    const int top = IsFloor(x, y - 1) ? 0 : 22;
    const int bottom = IsFloor(x, y + 1) ? 0 : 54;
    Rectangle source{30.0f - left, 140.0f - top,
                     20.0f + left + right, 20.0f + top + bottom};
    Vector2 position{float(x * tileSize - left), float(y * tileSize - top)};
    DrawTextureRec(terrain, source, position, WHITE);
}

void DrawFrame()
{
    BeginDrawing();
    ClearBackground(Color{15, 19, 32, 255});
    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < columns; ++x) {
            const bool isFloor = IsFloor(x, y);
            if (terrain.id != 0) {
                if (isFloor) DrawFloor(x, y);
                continue;
            }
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
#ifdef HAS_TERRAIN
#ifdef __EMSCRIPTEN__
    terrain = LoadTexture("/terrain.png");
#else
    terrain = LoadTexture(TextFormat("%s/terrain.png", GetApplicationDirectory()));
#endif
    if (terrain.id != 0) SetTextureFilter(terrain, TEXTURE_FILTER_POINT);
#endif
#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(DrawFrame, 0, true);
#else
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        DrawFrame();
    }
    if (terrain.id != 0) UnloadTexture(terrain);
    CloseWindow();
#endif
    return 0;
}
