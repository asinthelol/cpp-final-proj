@echo off
REM Build script for compiling C++ to WebAssembly using Emscripten

REM Run from the project root, no matter where the script is called from
cd /d "%~dp0.."

echo Checking for Emscripten...

REM Try to find emcc in PATH
where emcc >nul 2>nul
if %ERRORLEVEL% EQU 0 (
  echo Emscripten found in PATH
  goto :build
)

REM Try to activate from common locations
if exist ".\emsdk\emsdk_env.bat" (
  echo Activating Emscripten from .\emsdk...
  call .\emsdk\emsdk_env.bat
  goto :build
)

if exist "..\emsdk\emsdk_env.bat" (
  echo Activating Emscripten from ..\emsdk...
  call ..\emsdk\emsdk_env.bat
  goto :build
)

if exist "%USERPROFILE%\emsdk\emsdk_env.bat" (
  echo Activating Emscripten from %USERPROFILE%\emsdk...
  call "%USERPROFILE%\emsdk\emsdk_env.bat"
  goto :build
)

REM If still not found, show error
where emcc >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
  echo.
  echo ERROR: Emscripten not found!
  echo.
  echo Please install Emscripten and activate it:
  echo   1. Run: npm run setup:emscripten
  echo   2. Activate environment: .\emsdk\emsdk_env.bat
  echo.
  echo Or add emsdk to your PATH permanently.
  exit /b 1
)

:build

REM Output directory
set OUTPUT_DIR=.\public\wasm
if not exist %OUTPUT_DIR% mkdir %OUTPUT_DIR%

echo.
echo Compiling fluid simulation to WebAssembly...
echo.

REM Compile C++ to WebAssembly
REM em++ links the C++ standard library (emcc does not)
REM -fexceptions lets the bindings catch C++ errors instead of aborting
call em++ src\cpp\bindings\wasm_bindings.cpp ^
  src\cpp\core\field.cpp ^
  src\cpp\core\state.cpp ^
  src\cpp\utils\boundary.cpp ^
  src\cpp\physics\advection.cpp ^
  src\cpp\physics\diffusion.cpp ^
  src\cpp\physics\pressure.cpp ^
  src\cpp\physics\vorticity.cpp ^
  src\cpp\utils\injection.cpp ^
  src\cpp\simulation\simulation.cpp ^
  -I src\cpp ^
  -o %OUTPUT_DIR%\fluid_physics.js ^
  -O3 ^
  -flto ^
  -msimd128 ^
  -fexceptions ^
  -s WASM=1 ^
  -s MODULARIZE=1 ^
  -s EXPORT_NAME="createFluidModule" ^
  -s EXPORTED_RUNTIME_METHODS="[\"ccall\",\"cwrap\",\"getValue\",\"setValue\",\"HEAPF32\"]" ^
  -s ALLOW_MEMORY_GROWTH=1 ^
  -s EXPORTED_FUNCTIONS="[\"_malloc\",\"_free\"]" ^
  -s INITIAL_MEMORY=33554432 ^
  -s EXPORT_ES6=0 ^
  --bind

set BUILD_RESULT=%ERRORLEVEL%

if %BUILD_RESULT% EQU 0 (
  echo.
  echo ========================================
  echo Build complete! Files generated:
  echo   - %OUTPUT_DIR%\fluid_physics.js
  echo   - %OUTPUT_DIR%\fluid_physics.wasm
  echo ========================================
  echo.
  echo You can now run: npm run dev
  echo.
) else (
  echo.
  echo ========================================
  echo Build failed! Error code: %BUILD_RESULT%
  echo ========================================
  echo.
)

REM Pass the result back so npm knows if the build failed
exit /b %BUILD_RESULT%
