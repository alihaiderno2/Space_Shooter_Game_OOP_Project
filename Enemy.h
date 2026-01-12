#pragma once
#include <SFML/Graphics.hpp>

using namespace sf;

class Enemy {
protected:
    Sprite sprite;
    float speed;
    int health;
    int maxHealth;
    RectangleShape healthBarBack;
    RectangleShape healthBarFront;
    float deathExplosionScale;
    void updateHealthBarPosition();

public:
    Enemy(Texture &texture, float speedValue, int hp, float scale, float explosionScale);
    virtual ~Enemy() {}

    virtual void update(float dt) = 0;
    virtual void draw(RenderWindow &window);
    void takeDamage(int amount);
    
    bool isDead() const;
    bool isOffScreen(int screenHeight) const;
    FloatRect getBounds() const;
    Vector2f getPosition() const;
    void setPosition(float x, float y);
    float getExplosionScale() const;
    virtual bool attemptFire(float dt);
};