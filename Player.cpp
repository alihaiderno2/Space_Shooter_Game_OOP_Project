#include "Player.h"

Player::Player(Texture &texture, int screenWidth, int screenHeight) {
    this->speed = 500.0f; 
    
    this->weaponLevel = 1; 
    this->powerUpTimer = 0.0f;
    this->maxDuration = 10.0f;
    sprite.setTexture(texture);
    sprite.setScale(0.2f, 0.2f);
    sprite.setColor(Color(200, 200, 255)); 

    FloatRect bounds = sprite.getGlobalBounds();
    sprite.setPosition(
        screenWidth - (screenWidth / 2) - bounds.width, 
        screenHeight - (screenHeight / 2) - 30
    );
}

void Player::update(float dt, int screenWidth, int screenHeight) {
    if (weaponLevel > 1) {
        powerUpTimer -= dt;
        if (powerUpTimer <= 0) {
            weaponLevel = 1; // Time's up! Downgrade.
            sprite.setColor(Color(200, 200, 255)); // Reset color
        }
    }
    if (Keyboard::isKeyPressed(Keyboard::Left)) {
        sprite.move(-speed * dt, 0);
    }
    if (Keyboard::isKeyPressed(Keyboard::Right)) {
        sprite.move(speed * dt, 0);
    }
    if (Keyboard::isKeyPressed(Keyboard::Up)) {
        sprite.move(0, -speed * dt);
    }
    if (Keyboard::isKeyPressed(Keyboard::Down)) {
        sprite.move(0, speed * dt);
    }

    // --- Boundary Checks ---
    Vector2f pos = sprite.getPosition();
    FloatRect bounds = sprite.getGlobalBounds();

    if (pos.x < 0) {
        sprite.setPosition(0, pos.y);
    }
    if (pos.y < 0) {
        sprite.setPosition(pos.x, 0);
    }
    if (pos.x + bounds.width >= screenWidth) {
        sprite.setPosition(screenWidth - bounds.width, pos.y);
    }
    if (pos.y + bounds.height >= screenHeight) {
        sprite.setPosition(pos.x, screenHeight - bounds.height);
    }
}

void Player::draw(RenderWindow &window) {
    window.draw(sprite);
}

Vector2f Player::getPosition() const {
    return sprite.getPosition();
}

FloatRect Player::getBounds() const {
    return sprite.getGlobalBounds();
}

void Player::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}
void Player::activatePowerUp() {
    weaponLevel = 2; 
    powerUpTimer = maxDuration;
    sprite.setColor(Color::Green); 
}

int Player::getWeaponLevel() const {
    return weaponLevel;
}