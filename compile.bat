@echo off
C:/msys64/mingw64/bin/g++.exe -std=c++17 -g main.cpp SpaceShip.cpp Enemy.cpp Explosion.cpp User.cpp UserManager.cpp InputBox.cpp Button.cpp ^
-I C:/msys64/mingw64/include ^
-L C:/msys64/mingw64/lib ^
-lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio ^
-o main.exe

pause
