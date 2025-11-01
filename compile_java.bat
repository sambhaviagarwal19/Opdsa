@echo off
echo ================================================================
echo           COMPILING JAVA VERSION OF ALGORITHM SUITE
echo ================================================================
if not exist bin mkdir bin
n
javac -d bin src\*.java
if %errorlevel% neq 0 (
    echo.
    echo   ERROR: Compilation failed!
    pause
    exit /b 1
)
echo.
echo   Build successful! Classes in bin\\
dir bin
echo.
pause
