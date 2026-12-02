#ifndef VEC2_H
#define VEC2_H

// Stores a 2D vector with x and y values.
struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    // Add two vectors
    Vec2 operator+(const Vec2& other) const {
        return { x + other.x, y + other.y };
    }

    // Subtract two vectors
    Vec2 operator-(const Vec2& other) const {
        return { x - other.x, y - other.y };
    }

    // Scale a vector by a number
    Vec2 operator*(float scalar) const {
        return { x * scalar, y * scalar };
    }
};

#endif // VEC2_H
