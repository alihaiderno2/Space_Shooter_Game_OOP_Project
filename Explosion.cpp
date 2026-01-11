#include "Explosion.h"

Explosion::Explosion(Texture &texture, Vector2f position, float scale)
{
    this->lifetime = 0.3f;
    sprite.setTexture(texture);
    sprite.setScale(scale, scale);
    sprite.setPosition(position);
    FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
}

bool Explosion::isExpired(float dt)
{
    lifetime -= dt;
    return (lifetime <= 0);
}

void Explosion::draw(RenderWindow &window)
{
    window.draw(sprite);
}

float Explosion::getScaleX() const
{
    return sprite.getScale().x;
}