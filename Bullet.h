#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;
class Bullet {
    Sprite sprite;
    float speed;

public:
    Bullet(Texture &texture, float speedValue = 600.0f);

    void update(float dt);
    
    void draw(RenderWindow &window);
    
    void setPosition(float x, float y);
    bool isOffScreen(int screenHeight);
    FloatRect getBounds() const;
    Vector2f getPosition() const; 
    void setColor(Color color);
    void setRotation(float angle);
};