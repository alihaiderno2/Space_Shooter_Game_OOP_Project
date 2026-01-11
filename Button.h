#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

using namespace sf;
using namespace std;

class Button {
private:
    RectangleShape shape;
    Text text;
    Color idleColor;
    Color hoverColor;

public:
    Button(Font &font, string label, Vector2f size, Vector2f position, Color color = Color::Black);

    void render(RenderWindow &window);
    void update(Vector2f mousePos); 
    bool isPressed(Vector2f mousePos, Mouse::Button button, Event event); 
    bool isHovered(Vector2f mousePos); 
};