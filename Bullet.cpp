#include "Bullet.h"

Bullet::Bullet(Texture &texture, float speedValue) {
    speed = speedValue;
    sprite.setTexture(texture);
    sprite.setScale(0.055f, 0.055f);
}

void Bullet::update(float dt) {
    sprite.move(0, -speed * dt);
}

void Bullet::draw(RenderWindow &window) {
    window.draw(sprite);
}

void Bullet::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

bool Bullet::isOffScreen(int screenHeight) {
    return (sprite.getPosition().y + sprite.getGlobalBounds().height < 0);
}

FloatRect Bullet::getBounds() const {
    return sprite.getGlobalBounds();
}

Vector2f Bullet::getPosition() const {
    return sprite.getPosition();
}
void Bullet::setColor(Color color) {
    sprite.setColor(color);
}
void Bullet::setRotation(float angle) {
    sprite.setRotation(angle);
}