@echo off
if not exist build (
    cmake -S . -B build -G "MinGW Makefiles" || exit /b 1
)
cmake --build build || exit /b 1
.\build\webserver_app.exe