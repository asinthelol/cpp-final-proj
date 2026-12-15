# Builds the C++ physics as a normal program (no browser needed)
# Usage:
#   make exe     build bin/main
#   make clean   delete the build files

CXX      ?= g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -I src/cpp

# All the C++ source files
SRCS := src/cpp/bindings/wasm_bindings.cpp \
        src/cpp/core/field.cpp \
        src/cpp/core/state.cpp \
        src/cpp/utils/boundary.cpp \
        src/cpp/utils/injection.cpp \
        src/cpp/physics/advection.cpp \
        src/cpp/physics/diffusion.cpp \
        src/cpp/physics/pressure.cpp \
        src/cpp/physics/vorticity.cpp \
        src/cpp/simulation/simulation.cpp

# One .o file per source, kept in build/
OBJS := $(patsubst src/cpp/%.cpp,build/%.o,$(SRCS))

.PHONY: exe clean

exe: bin/main

# Link everything into the program
bin/main: $(OBJS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $^ -o $@

# Compile one source file (-MMD also tracks which headers it uses)
build/%.o: src/cpp/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf build bin

# Rebuild a file when a header it uses changes
-include $(OBJS:.o=.d)
