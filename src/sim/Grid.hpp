#pragma once
#include <vector>
#include <stdexcept>

enum class Tile {
    Wall,
    Floor
};

class Grid {
private:
    int width;
    int height;
    std::vector<Tile> tiles;

public:
    Grid (int w, int h)
        : width(w),height(h),tiles(w*h,Tile::Wall) {}

    bool inBounds(int x, int y) const {
        return x>=0 && x<width && y>=0 && y<height;
    }

    Tile get(int x, int y) const {
        if (!inBounds(x,y)){
            throw std::out_of_range("Invalid coordinates");
        }
        return tiles[y*width+x];
    }

    void set(int x,int y, Tile tile){
        if (!inBounds(x,y)) {
            throw std::out_of_range("Invalid coordinates");
        }
        tiles[y * width + x] = tile;
    }

    int getWidth() const { return width; }
    int getHeight() const { return height; }
};
