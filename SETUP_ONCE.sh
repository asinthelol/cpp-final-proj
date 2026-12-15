#!/usr/bin/env bash
# Installs what's needed to build the program (g++ and make)
# Run once: bash SETUP_ONCE.sh

set -e

# Already installed? Nothing to do
if command -v g++ >/dev/null 2>&1 && command -v make >/dev/null 2>&1; then
    echo "g++ and make are already installed."
    echo "Next: make exe, then ./bin/main"
    exit 0
fi

# Use sudo only when not already root
SUDO=""
if [ "$(id -u)" -ne 0 ]; then
    SUDO="sudo"
fi

# Install with whichever package manager this system has
if command -v apt-get >/dev/null 2>&1; then
    $SUDO apt-get update
    $SUDO apt-get install -y g++ make
elif command -v dnf >/dev/null 2>&1; then
    $SUDO dnf install -y gcc-c++ make
elif command -v pacman >/dev/null 2>&1; then
    $SUDO pacman -S --needed --noconfirm gcc make
elif command -v brew >/dev/null 2>&1; then
    brew install gcc make
else
    echo "Couldn't find a package manager. Please install g++ and make yourself."
    exit 1
fi

echo "Setup done."
echo "Next: make exe, then ./bin/main"
