@echo off
C:/msys64/mingw64/bin/g++.exe -std=c++17 -g main.cpp Player.cpp Enemy.cpp HeavyEnemy.cpp RegularEnemy.cpp  Bullet.cpp PowerUp.cpp Explosion.cpp User.cpp UserManager.cpp InputBox.cpp Button.cpp ^
-I C:/msys64/mingw64/include ^
-L C:/msys64/mingw64/lib ^
-lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio ^
-o main.exe

pause
