#include "HeavyEnemy.h"

HeavyEnemy::HeavyEnemy(Texture &texture, Vector2f pos) 
    : Enemy(texture, 50.0f, 60, 0.4f,0.3f)
{
    setPosition(pos.x, pos.y);
    this->fireTimer = 0.0f;
}

void HeavyEnemy::update(float dt) {
    sprite.move(0, speed * dt);
    updateHealthBarPosition();
}
bool HeavyEnemy::attemptFire(float dt) {
    fireTimer += dt;
    if (fireTimer >= 2.5f) {
        fireTimer = 0.0f; 
        return true;      
    }
    return false;
}