@echo off
echo Building Rush Hour Game...
g++ -std=c++11 -Wall -Wextra -Iinclude ^
    src\util.cpp src\game.cpp src\helpers.cpp src\MyGame.cpp ^
    src\Leaderboard.cpp src\Player.cpp src\Timer.cpp src\Board.cpp ^
    src\Car.cpp src\Driver.cpp src\DeliveryDriver.cpp src\TaxiDriver.cpp ^
    src\SoundManager.cpp src\win32_glut.cpp ^
    -o rush_hour.exe -lopengl32 -lglu32 -lgdi32 -lwinmm

if %ERRORLEVEL% NEQ 0 (
    echo Build failed!
    exit /b %ERRORLEVEL%
)
echo Build succeeded! Run rush_hour.exe to play.
