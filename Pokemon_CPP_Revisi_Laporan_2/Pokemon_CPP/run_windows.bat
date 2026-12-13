@echo off
cd /d "%~dp0"
where g++ >nul 2>nul
if errorlevel 1 (
  echo Install MinGW-w64 g++ and add it to PATH first.
  pause
  exit /b 1
)
g++ -std=c++17 -O2 main.cpp -o pokemon.exe -lws2_32
if errorlevel 1 (
  pause
  exit /b 1
)
echo Open http://127.0.0.1:8080 in your browser.
pokemon.exe
pause
