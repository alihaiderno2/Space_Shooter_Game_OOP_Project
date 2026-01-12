#include "Enemy.h"
Enemy::Enemy(Texture &texture, float speedValue, int hp, float scale, float explosionScale)
{
    this->speed = speedValue;
    this->health = hp;
    this->maxHealth = hp;
    this->deathExplosionScale = explosionScale;

    sprite.setTexture(texture);
    sprite.setScale(scale, scale);
    healthBarBack.setSize(Vector2f(60, 6));
    healthBarBack.setFillColor(Color(50, 50, 50, 200));
    healthBarFront.setSize(Vector2f(60, 6));
    healthBarFront.setFillColor(Color::Green);
}
void Enemy::setPosition(float x, float y)
{
    sprite.setPosition(x, y);
    updateHealthBarPosition();
}
void Enemy::updateHealthBarPosition()
{
    Vector2f pos = sprite.getPosition();
    float barX = pos.x + sprite.getGlobalBounds().width / 2 - healthBarBack.getSize().x / 2;
    float barY = pos.y - 10;
    healthBarBack.setPosition(barX, barY);
    healthBarFront.setPosition(barX, barY);
}
void Enemy::draw(RenderWindow &window)
{
    window.draw(sprite);
    if (health < maxHealth)
    {
        updateHealthBarPosition();
        window.draw(healthBarBack);
        window.draw(healthBarFront);
    }
}
void Enemy::takeDamage(int amount)
{
    health -= amount;
    if (health < 0)
        health = 0;

    float ratio = (float)health / maxHealth;
    healthBarFront.setSize(Vector2f(60 * ratio, 6));

    if (ratio < 0.25f)
        healthBarFront.setFillColor(Color::Red);
    else if (ratio < 0.5f)
        healthBarFront.setFillColor(Color::Yellow);
    else
        healthBarFront.setFillColor(Color::Green);
}
bool Enemy::isDead() const
{
    return health <= 0;
}

bool Enemy::isOffScreen(int screenHeight) const
{
    return (sprite.getPosition().y > screenHeight);
}

FloatRect Enemy::getBounds() const
{
    return sprite.getGlobalBounds();
}

Vector2f Enemy::getPosition() const
{
    return sprite.getPosition();
}
float Enemy::getExplosionScale() const {
    return deathExplosionScale;
}
bool Enemy::attemptFire(float dt) { 
    return false; 
}