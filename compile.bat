@echo off
echo ================================================================
echo           COMPILING ALGORITHM SIMULATOR SUITE
echo ================================================================
echo.

echo [1/3] Cleaning old build...
if exist scheduler.exe del scheduler.exe
echo >> Done

echo.
echo [2/3] Compiling source files...
g++ -static -std=c++11 -o scheduler.exe main.cpp Process.cpp Scheduler.cpp Threading.cpp Sorting.cpp Graph.cpp

if %errorlevel% neq 0 (
    echo.
    echo ================================================================
    echo   ERROR: Compilation failed!
    echo   Please check your code for errors.
    echo ================================================================
    pause
    exit /b 1
)

echo >> Done

echo.
echo [3/3] Build successful!
echo ================================================================
echo   Output: scheduler.exe
echo   Size: 
dir scheduler.exe | find "scheduler.exe"
echo ================================================================
echo.
echo >> You can now run the program by typing: scheduler.exe
echo >> Or double-click run.bat
echo.
pause