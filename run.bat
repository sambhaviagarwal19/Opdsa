@echo off
cls
echo ================================================================
echo        ALGORITHM SIMULATOR SUITE - STARTING...
echo ================================================================
echo.

if not exist scheduler.exe (
    echo ERROR: scheduler.exe not found!
    echo Please compile first by running compile.bat
    echo.
    pause
    exit /b 1
)

scheduler.exe

echo.
echo ================================================================
echo        Program finished. Press any key to exit.
echo ================================================================
