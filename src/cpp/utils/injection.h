#ifndef INJECTION_H
#define INJECTION_H

#include "core/field.h"
#include "core/config.h"

using namespace std;

// Base class for a round brush used to add dye or velocity
class Brush {
public:
    // Creates a brush; throws ConfigError if the radius is not positive
    explicit Brush(int radius);
    virtual ~Brush();

    // Returns the brush radius in cells
    int radius() const { return radius_; }

    // Returns how strong the brush is at a distance from its center
    virtual float falloff(float dist) const = 0;

protected:
    int radius_;
};

// Brush that fades out in a straight line toward its edge (used for dye)
class LinearBrush : public Brush {
public:
    using Brush::Brush;
    float falloff(float dist) const override;
};

// Brush that fades out smoothly like a bell curve (used for velocity)
class GaussianBrush : public Brush {
public:
    using Brush::Brush;
    float falloff(float dist) const override;
};

// Adds colored dye around (i, j), capped at 1
void inject_dye(Field& dye_r, Field& dye_g, Field& dye_b,
                int i, int j, float r, float g, float b, float amount, const Brush& brush);

// Adds a velocity push around (i, j)
void inject_velocity(Field& u, Field& v,
                     int i, int j, float vel_u, float vel_v, const Brush& brush);

// Fades dye and removes very small values
void dissipate_dye(Field& dye, float rate);

#endif // INJECTION_H
