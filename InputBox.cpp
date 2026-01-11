#include "InputBox.h"

InputBox::InputBox(Font &font, Vector2f size, Vector2f position, bool passwordMode) {
    this->isPassword = passwordMode;
    this->isSelected = false;
    this->limit = 20; 
    this->inputString = "";

    shape.setSize(size);
    shape.setFillColor(Color(50, 50, 50));
    shape.setOutlineThickness(2);
    shape.setOutlineColor(Color::White); 
    shape.setPosition(position);

    text.setFont(font);
    text.setCharacterSize(24);
    text.setFillColor(Color::White);
    text.setPosition(position.x + 10, position.y + 10); 
    
    updateText(); 
}

void InputBox::setSelected(bool selected) {
    this->isSelected = selected;
    if (isSelected) 
        shape.setOutlineColor(Color::Red); 
    else 
        shape.setOutlineColor(Color::White);
}

void InputBox::handleInput(Event event) {
    if (!isSelected) return;

    if (event.type == Event::TextEntered) {
        if (event.text.unicode == 8) {
            if (!inputString.empty()) {
                inputString.pop_back();
            }
        }
        else if (event.text.unicode < 128 && event.text.unicode > 30) {
            if (inputString.length() < limit) {
                inputString += static_cast<char>(event.text.unicode);
            }
        }
        updateText();
    }
}

void InputBox::updateText() {
    if (isPassword) {
        string masked(inputString.length(), '*');
        text.setString(masked);
    } else {
        text.setString(inputString);
    }
}

bool InputBox::isHovered(Vector2f mousePos) {
    return shape.getGlobalBounds().contains(mousePos);
}

void InputBox::render(RenderWindow &window) {
    window.draw(shape);
    window.draw(text);
}

string InputBox::getString() const {
    return inputString;
}