#include <raylib.h>
#include <algorithm>
#include "sim/Grid.hpp"
#include "sim/Connectivity.hpp"
#include "sim/DungeonGenerator.hpp"
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

namespace {
constexpr int columns = 40;
constexpr int rows = 30;
constexpr int tileSize = 20;
// Extra space for the HUD and the 54-pixel cliff below the last floor.
constexpr int viewWidth = columns * tileSize + 16;
constexpr int viewHeight = rows * tileSize + 88;
RenderTexture2D scene{};

Grid MakeDungeon()
{
    Grid dungeon(columns, rows);
    DungeonGenerator generator(42);

    const auto rooms = generator.generateRooms(dungeon, columns, rows);
    if (rooms.empty() || !isConnected(dungeon, rooms.front().centerX(), rooms.front().centerY())) {
        TraceLog(LOG_ERROR, "Dungeon generation failed connectivity check for seed 42");
    }

    return dungeon;
}

const Grid dungeon = MakeDungeon();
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
#ifndef __EMSCRIPTEN__
    if (IsKeyPressed(KEY_F)) ToggleBorderlessWindowed();
#endif
    BeginTextureMode(scene);
    ClearBackground(Color{15, 19, 32, 255});
    Camera2D camera{};
    camera.offset = {8, 48};
    camera.zoom = 1;
    BeginMode2D(camera);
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
    EndMode2D();
    DrawText("Dev Build", 20, 12, 22, RAYWHITE);
    DrawFPS(viewWidth - 116, 12);
    EndTextureMode();

    BeginDrawing();
    ClearBackground(Color{15, 19, 32, 255});
    const float w = float(GetScreenWidth()), h = float(GetScreenHeight());
    const float scale = std::min(w / viewWidth, h / viewHeight);
    const float sw = viewWidth * scale, sh = viewHeight * scale;
    DrawTexturePro(scene.texture, {0, 0, viewWidth, -viewHeight},
                   {(w - sw) / 2, (h - sh) / 2, sw, sh}, {0, 0}, 0, WHITE);
    EndDrawing();
}
}

int main()
{
    InitWindow(viewWidth, viewHeight, "Dungeon - Dev Build");
#ifndef __EMSCRIPTEN__
    ToggleBorderlessWindowed();
#endif
    scene = LoadRenderTexture(viewWidth, viewHeight);
    SetTextureFilter(scene.texture, TEXTURE_FILTER_POINT);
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
    UnloadRenderTexture(scene);
    CloseWindow();
#endif
    return 0;
}
