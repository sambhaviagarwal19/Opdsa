@echo off
cls
echo ================================================================
echo        ALGORITHM SIMULATOR SUITE (JAVA) - STARTING...
echo ================================================================
echo.
if not exist bin (
    echo ERROR: bin\ not found! Please compile first by running compile_java.bat
    pause
    exit /b 1
)
java -cp bin Main
echo.
echo ================================================================
echo        Program finished. Press any key to exit.
echo ================================================================
pause
