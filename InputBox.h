#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

using namespace sf;
using namespace std;

class InputBox {
private:
    RectangleShape shape;
    Text text;
    string inputString;
    bool isSelected;
    bool isPassword;
    int limit;

    void updateText();

public:
    InputBox(Font &font, Vector2f size, Vector2f position, bool passwordMode = false);

    void handleInput(Event event);
    void setSelected(bool selected);
    
    bool isHovered(Vector2f mousePos);

    void render(RenderWindow &window);

    string getString() const;
};