@echo off
setlocal enabledelayedexpansion
where g++ >nul 2>&1
if %errorlevel% neq 0 (
    for /d %%D in ("C:\Program Files\JetBrains\CLion*") do (
        if exist "%%D\bin\mingw\bin\g++.exe" set "PATH=%%D\bin\mingw\bin;!PATH!"
    )
    if exist "C:\msys64\ucrt64\bin\g++.exe" set "PATH=C:\msys64\ucrt64\bin;!PATH!"
    if exist "C:\msys64\mingw64\bin\g++.exe" set "PATH=C:\msys64\mingw64\bin;!PATH!"
    if exist "C:\mingw64\bin\g++.exe" set "PATH=C:\mingw64\bin;!PATH!"
    if exist "C:\MinGW\bin\g++.exe" set "PATH=C:\MinGW\bin;!PATH!"
)

echo Compiling CS213 Board Games GUI...
g++ -std=c++17 "Games GUI.cpp" "SUS.cpp" "Four-in-a-row.cpp" "5x5 Tic-Tac-Toe.cpp" "Word Tic-Tac-Toe.cpp" "Misere Tic-Tac-Toe.cpp" "Diamond Tic-Tac-Toe.cpp" "4x4 Tic-Tac-Toe.cpp" "Pyramid Tic-Tac-Toe.cpp" "Numerical Tic-Tac-Toe.cpp" "Infinity Tic-Tac-Toe.cpp" "Memory Tic-Tac-Toe.cpp" -o Board_Games_GUI.exe -mwindows -lgdi32 -luser32

if %errorlevel% neq 0 (
    echo.
    echo [ERROR] Compilation failed! Make sure g++ is installed.
    pause
    exit /b
)

start "" Board_Games_GUI.exe