#pragma once
#include <random>
#include "Grid.hpp"
#include "Room.hpp"
#include <algorithm>

class DungeonGenerator {
    std::mt19937 rng;

public:
    DungeonGenerator(unsigned int seed)
    : rng(seed) {}

    int randomInt(int min, int max) {
        std::uniform_int_distribution<int> dist(min, max);
        return dist(rng);
    }

    Room generateRoom(int gridWidth, int gridHeight) {
        int width = randomInt(5, 10);
        int height = randomInt(4, 8);

        int x = randomInt(1, gridWidth - width - 1);
        int y = randomInt(1, gridHeight - height - 1);

        return Room{x, y, width, height};
    }

    void carveRoom(Grid& grid, const Room& room) {
        for (int y = room.y; y < room.y + room.height; ++y) {
            for (int x = room.x; x < room.x + room.width; ++x) {
                grid.set(x, y, Tile::Floor);
            }
        }
    }
    std::vector<Room> generateRooms(Grid& grid,
        int gridWidth,
        int gridHeight) {
        std::vector<Room> rooms;

        for (int i = 0; i < 100; ++i) {
            Room candidate = generateRoom(gridWidth, gridHeight);
            constexpr int gap = 2;
            const Room padded{candidate.x - gap, candidate.y - gap,
                candidate.width + 2 * gap, candidate.height + 2 * gap};

            bool overlaps = false;

            for (const Room& existing : rooms) {
                if (padded.intersects(existing)) {
                    overlaps = true;
                    break;
                }
            }

            if (!overlaps) {
                carveRoom(grid, candidate);

                if (!rooms.empty()) {
                    connectRooms(grid, rooms.back(), candidate);
                }

                rooms.push_back(candidate);
            }

            if (rooms.size() == 8) {
                break;
            }
        }

        return rooms;
    }

    void carveHorizontal(Grid& grid, int x1, int x2, int y) {
        for (int x = std::min(x1, x2);
            x <= std::max(x1, x2); ++x) {
            grid.set(x, y, Tile::Floor);
        }
    }

    void carveVertical(Grid& grid, int y1, int y2, int x) {
        for (int y = std::min(y1, y2);
            y <= std::max(y1, y2); ++y) {
            grid.set(x, y, Tile::Floor);
        }
    }

    void connectRooms(Grid& grid,
        const Room& a,
        const Room& b) {

        if (randomInt(0, 1) == 0) {
            carveHorizontal(grid, a.centerX(),
                b.centerX(), a.centerY());

            carveVertical(grid, a.centerY(),
                b.centerY(), b.centerX());
        }
        else {
            carveVertical(grid, a.centerY(),
                b.centerY(), a.centerX());

            carveHorizontal(grid, a.centerX(),
                b.centerX(), b.centerY());
        }
    }
};
