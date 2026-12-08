#include "core/field.h"
#include "core/errors.h"
#include <algorithm>
#include <string>

Field::Field(int size, float value)
    : size_(size), values_(std::make_unique<float[]>(size)) {
    fill(value);
}

Field::~Field() {
    // Memory is freed automatically by unique_ptr
}

Field::Field(const Field& other)
    : size_(other.size_), values_(std::make_unique<float[]>(other.size_)) {
    std::copy(other.data(), other.data() + size_, data());
}

Field& Field::operator=(const Field& other) {
    if (this == &other) return *this;

    // Checks that both grids have the same size
    if (size_ != other.size_) {
        throw GridMismatchError("Cannot copy a grid of size " + std::to_string(other.size_) +
                                " into a grid of size " + std::to_string(size_));
    }
    std::copy(other.data(), other.data() + size_, data());
    return *this;
}

Field::Field(Field&& other) noexcept
    : size_(other.size_), values_(std::move(other.values_)) {
    // Resets the old grid after moving its data
    other.size_ = 0;
}

Field& Field::operator=(Field&& other) noexcept {
    if (this == &other) return *this;
    size_ = other.size_;
    values_ = std::move(other.values_);
    other.size_ = 0;
    return *this;
}

Field& Field::operator*=(float scale) {
    for (int k = 0; k < size_; k++) values_[k] *= scale;
    return *this;
}

void Field::fill(float value) {
    std::fill(data(), data() + size_, value);
}
