#include "PowerUp.h"

PowerUp::PowerUp(Texture &texture, Vector2f position) {
    this->speed = 100.0f; 
    sprite.setTexture(texture);
    sprite.setPosition(position);
    
    sprite.setColor(Color::Green); 
    sprite.setScale(0.16f, 0.16f); 
}

void PowerUp::update(float dt) {
    sprite.move(0, speed * dt);
}

void PowerUp::draw(RenderWindow &window) {
    window.draw(sprite);
}

FloatRect PowerUp::getBounds() const {
    return sprite.getGlobalBounds();
}

bool PowerUp::isOffScreen(int screenHeight) const {
    return (sprite.getPosition().y > screenHeight);
}