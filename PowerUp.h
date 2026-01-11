#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class PowerUp {
private:
    Sprite sprite;
    float speed;

public:
    PowerUp(Texture &texture, Vector2f position);

    void update(float dt);
    void draw(RenderWindow &window);
    FloatRect getBounds() const;
    bool isOffScreen(int screenHeight) const;
};