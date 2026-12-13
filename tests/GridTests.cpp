// Keep assertions enabled even in Release builds.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>
#include <stdexcept>
#include "sim/Grid.hpp"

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
    std::cout << "All grid tests passed!\n";
}
