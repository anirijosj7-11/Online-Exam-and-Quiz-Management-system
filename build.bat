@echo off
setlocal EnableExtensions

cd /d "%~dp0"

echo =============================================================
echo   Building Online Examination and Quiz Management System
echo =============================================================

where gcc >nul 2>&1
if errorlevel 1 (
    if exist "C:\msys64\ucrt64\bin\gcc.exe" (
        set "PATH=C:\msys64\ucrt64\bin;%PATH%"
    ) else if exist "C:\msys64\mingw64\bin\gcc.exe" (
        set "PATH=C:\msys64\mingw64\bin;%PATH%"
    ) else if exist "C:\MinGW\bin\gcc.exe" (
        set "PATH=C:\MinGW\bin;%PATH%"
    )
)

where gcc >nul 2>&1
if errorlevel 1 (
    echo [ERROR] GCC compiler not found in PATH.
    echo Please install MSYS2/MinGW-w64 and ensure gcc.exe is in PATH.
    if /I not "%~1"=="--build-only" pause
    exit /b 1
)

if not exist "data" mkdir "data"

echo Compiling modules...
gcc -std=c11 -Wall -Wextra -Iinclude ^
    src/main.c ^
    src/question_bank.c ^
    src/exam.c ^
    src/evaluation.c ^
    src/storage.c ^
    -o quiz.exe

if errorlevel 1 (
    echo.
    echo [FAILED] Compilation failed. See errors above.
    if /I not "%~1"=="--build-only" pause
    exit /b 1
)

echo.
echo [SUCCESS] Build complete: %CD%\quiz.exe

if /I "%~1"=="--build-only" (
    exit /b 0
)

echo.
choice /C YN /N /M "Run quiz.exe now? [Y/N]: "
if errorlevel 2 goto :done
if errorlevel 1 (
    echo.
    "%CD%\quiz.exe"
    echo.
    pause
)

:done
exit /b 0
