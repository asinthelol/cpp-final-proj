#ifndef FIELD_H
#define FIELD_H

#include <memory>
#include <utility>
#include "core/config.h"

// Stores a grid of float values (velocity, pressure, dye, etc.)
class Field {
public:
    // Creates a grid and sets all cells to the given value
    explicit Field(int size = NX * NY, float value = 0.0f);
    ~Field();

    // Copies the values from another Field
    Field(const Field& other);
    Field& operator=(const Field& other);

    // Transfers the data from another Field
    Field(Field&& other) noexcept;
    Field& operator=(Field&& other) noexcept;

    // Accesses a cell using its index
    float& operator[](int k) { return values_[k]; }
    const float& operator[](int k) const { return values_[k]; }

    // Accesses a cell using its grid coordinates
    float& operator()(int i, int j) { return values_[idx(i, j)]; }
    const float& operator()(int i, int j) const { return values_[idx(i, j)]; }

    // Multiply every cell by a number
    Field& operator*=(float scale);

    // Sets all cells to the given value
    void fill(float value);

    // Trades memory with another Field (fast, nothing is copied)
    void swap(Field& other) noexcept {
        std::swap(size_, other.size_);
        values_.swap(other.values_);
    }

    // Returns the number of cells
    int size() const { return size_; }

    // Returns a pointer to the stored data
    float* data() { return values_.get(); }
    const float* data() const { return values_.get(); }

private:
    int size_;
    std::unique_ptr<float[]> values_;
};

#endif // FIELD_H
