#pragma once

struct Room {
    int x;
    int y;
    int width;
    int height;

    int centerX() const {
        return x + width / 2;
    }

    int centerY() const {
        return y + height / 2;
    }

    bool intersects(const Room& other) const {
        if (x + width <= other.x) {
            return false;
        }

        if (other.x + other.width <= x) {
            return false;
        }

        if (y + height <= other.y ) {
            return false;
        }

        if (other.y + other.height <= y) {
            return false;
        }

        return true;
    }
};
