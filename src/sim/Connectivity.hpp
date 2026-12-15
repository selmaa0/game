#pragma once
#include <queue>
#include <vector>
#include <utility>
#include "Grid.hpp"

inline bool isConnected(const Grid& grid, int startX, int startY) {
    if (!grid.inBounds(startX, startY) || grid.get(startX, startY) != Tile::Floor) {
        return false;
    }

    const int width = grid.getWidth();
    const int height = grid.getHeight();
    std::queue<std::pair<int, int>> q;
    std::vector<bool> visited(width * height, false);
    visited[startY * width + startX] = true;
    q.push({startX, startY});

    constexpr int dx[] = {1, -1, 0, 0};
    constexpr int dy[] = {0, 0, 1, -1};
    int reachable = 0;
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        ++reachable;

        for (int i = 0; i < 4; ++i) {
            const int nx = x + dx[i];
            const int ny = y + dy[i];
            if (grid.inBounds(nx, ny) && grid.get(nx, ny) == Tile::Floor &&
                !visited[ny * width + nx]) {
                visited[ny * width + nx] = true;
                q.push({nx, ny});
            }
        }
    }

    int totalFloor = 0;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (grid.get(x, y) == Tile::Floor) ++totalFloor;
        }
    }
    return reachable == totalFloor;
}
