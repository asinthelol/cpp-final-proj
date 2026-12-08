#ifndef ERRORS_H
#define ERRORS_H

#include <stdexcept>

// Base class for all simulation errors.
class SimulationError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;  // Use the parent constructor
};

// Error for invalid configuration settings.
class ConfigError : public SimulationError {
public:
    using SimulationError::SimulationError;
};

// Error when two grids have different sizes.
class GridMismatchError : public SimulationError {
public:
    using SimulationError::SimulationError;
};

#endif // ERRORS_H
