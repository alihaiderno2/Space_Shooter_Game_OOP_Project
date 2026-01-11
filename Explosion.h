#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;
class Explosion {
    Sprite sprite;
    float lifetime;

public:
    Explosion(Texture &texture, Vector2f position, float scale = 0.08f);
    bool isExpired(float dt);
    void draw(RenderWindow &window);
    float getScaleX() const;
};