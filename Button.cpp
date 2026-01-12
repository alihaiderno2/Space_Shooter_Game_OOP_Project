#include "Button.h"

Button::Button(Font &font, string label, Vector2f size, Vector2f position, Color color)
{
    this->idleColor = color;
    this->hoverColor = Color(70, 0, 0);

    shape.setSize(size);
    shape.setFillColor(idleColor);
    shape.setOutlineThickness(3);
    shape.setOutlineColor(Color::White);
    shape.setPosition(position);

    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(28);
    text.setFillColor(Color::White);

    FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width / 2.0f,
                   textRect.top + textRect.height / 2.0f);
    text.setPosition(position.x + size.x / 2.0f, position.y + size.y / 2.0f);
}
void Button::render(RenderWindow &window)
{
    window.draw(shape);
    window.draw(text);
}
void Button::update(Vector2f mousePos)
{
    if (shape.getGlobalBounds().contains(mousePos))
    {
        shape.setFillColor(hoverColor);
    }
    else
    {
        shape.setFillColor(idleColor);
    }
}
bool Button::isHovered(Vector2f mousePos)
{
    return shape.getGlobalBounds().contains(mousePos);
}

bool Button::isPressed(Vector2f mousePos, Mouse::Button button, Event event)
{
    if (event.type == Event::MouseButtonPressed && event.mouseButton.button == button)
    {
        if (shape.getGlobalBounds().contains(mousePos))
        {
            return true;
        }
    }
    return false;
}
