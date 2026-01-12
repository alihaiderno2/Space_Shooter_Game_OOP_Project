#pragma once
#include "Enemy.h"

class HeavyEnemy : public Enemy {
    float fireTimer;
public:
    HeavyEnemy(Texture &texture, Vector2f pos);
    void update(float dt) override;
    bool attemptFire(float dt) override;
};