// Keep assertions enabled even in Release builds.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>
#include <stdexcept>
#include "sim/Grid.hpp"
#include "sim/Connectivity.hpp"
#include "sim/DungeonGenerator.hpp"

int main() {
    Grid dungeon(40, 30);

    for (int y = 0; y < 30; ++y) {
        for (int x = 0; x < 40; ++x) {
            assert(dungeon.get(x, y) == Tile::Wall);
        }
    }

    dungeon.set(3, 5, Tile::Floor);
    assert(dungeon.get(3, 5) == Tile::Floor);
    assert(dungeon.get(5, 3) == Tile::Wall);

    assert(dungeon.inBounds(0, 0));
    assert(dungeon.inBounds(39, 29));
    assert(!dungeon.inBounds(40, 0));
    assert(!dungeon.inBounds(0, 30));
    assert(!dungeon.inBounds(-1, 0));
    assert(!dungeon.inBounds(0, -1));

    try {
        dungeon.get(-1, 0);
        assert(false && "get should throw");
    } catch (const std::out_of_range&) {
        // Expected.
    }

    try {
        dungeon.set(40, 0, Tile::Floor);
        assert(false && "set should throw");
    } catch (const std::out_of_range&) {
        // Expected.
    }
    assert(dungeon.get(0, 1) == Tile::Wall);

    Grid islands(4, 3);
    assert(!isConnected(islands, 0, 0));
    islands.set(0, 0, Tile::Floor);
    assert(isConnected(islands, 0, 0));
    assert(!isConnected(islands, -1, 0));
    islands.set(1, 1, Tile::Floor);
    assert(!isConnected(islands, 0, 0)); // Diagonals do not connect.
    islands.set(1, 0, Tile::Floor);
    assert(isConnected(islands, 0, 0));
    islands.set(3, 2, Tile::Floor);
    assert(!isConnected(islands, 0, 0));

    for (unsigned seed = 0; seed < 100; ++seed) {
        Grid map(40, 30);
        DungeonGenerator generator(seed);
        const auto rooms = generator.generateRooms(map, 40, 30);
        assert(!rooms.empty() && rooms.size() <= 8);
        assert(isConnected(map, rooms.front().centerX(), rooms.front().centerY()));
        for (const Room& room : rooms) {
            for (int y = room.y; y < room.y + room.height; ++y) {
                for (int x = room.x; x < room.x + room.width; ++x) {
                    assert(map.get(x, y) == Tile::Floor);
                }
            }
            // Corridors can cross the gap, but room interiors must stay apart.
            for (const Room& other : rooms) {
                if (&room == &other) continue;
                assert(room.x + room.width + 2 <= other.x ||
                       other.x + other.width + 2 <= room.x ||
                       room.y + room.height + 2 <= other.y ||
                       other.y + other.height + 2 <= room.y);
            }
        }
    }
    std::cout << "All grid tests passed!\n";
}
