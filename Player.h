#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;
class Player {
private:
    Sprite sprite;
    float speed;
    int weaponLevel;     
    float powerUpTimer;    
    float maxDuration;
    int health;
    int maxHealth;
    RectangleShape healthBarBack;
    RectangleShape healthBarFront;

public:
    Player(Texture &texture, int screenWidth, int screenHeight);

    void update(float dt, int screenWidth, int screenHeight);
    void draw(RenderWindow &window);
    Vector2f getPosition() const;
    FloatRect getBounds() const;
    void setPosition(float x, float y);
    void activatePowerUp();
    int getWeaponLevel() const;
    void takeDamage(int amount);
    void heal(int amount);
    int getHealth() const;
};