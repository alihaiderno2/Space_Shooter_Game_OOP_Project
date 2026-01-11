#include "Enemy.h"
using namespace std;
using namespace sf;
Enemy::Enemy(Texture &texture, float scale , float sp, int maxhealth )
{
    sprite.setTexture(texture);
    sprite.setScale(scale, scale);
    speed = sp;
    maxHealth = maxhealth;
    health = maxHealth;
}
float Enemy::getSpeed() const
{
    return speed;
}
bool Enemy::getCollision() const
{
    return collision;
}
int Enemy::getHealth() const
{
    return health;
}
void Enemy::setSpeed(float sp)
{
    speed = sp;
}
void Enemy::setCollision()
{
    collision = true;
}
void Enemy::setHealth(int h){
    health = h;
}
bool Enemy::isOffScreen()
{
    return ((sprite.getPosition().y + sprite.getGlobalBounds().height < 0) || collision);
}
bool Enemy::isDead()
{
    return health <= 0;
}
void Enemy::setPosition(float x, float y)
{
    sprite.setPosition(x, y);
}
void Enemy::update(float dt)
{
    sprite.move(0, speed * dt);
}
void Enemy::draw(RenderWindow &window)
{
    window.draw(sprite);
}
void Enemy::takeDamage(int amount )
{
    health -= amount;
    if (health < 0)
    {
        health = 0;
    }
}
Vector2f Enemy::getPosition() const{
    return sprite.getPosition();
}
FloatRect Enemy::getBounds() const
{
    return sprite.getGlobalBounds();
}