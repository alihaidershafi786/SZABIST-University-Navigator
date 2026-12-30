@echo off
cd /d "%~dp0"
set "PATH=C:\Program Files (x86)\Embarcadero\Dev-Cpp\TDM-GCC-64\bin;C:\Program Files (x86)\Embarcadero\Dev-Cpp\TDM-GCC-64\x86_64-w64-mingw32\bin;%PATH%"
echo Building SZABIST University Navigator...
g++ -std=c++17 main.cpp -lws2_32 -o chatbot_server.exe
if errorlevel 1 (
  echo.
  echo Build failed. Check the compiler errors above.
  pause
  exit /b 1
)
echo.
echo Build successful. Starting server...
echo Open http://localhost:8080 in your browser.
echo Keep this window open while using the website.
chatbot_server.exe
pause
