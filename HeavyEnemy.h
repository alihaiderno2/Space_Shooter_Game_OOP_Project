#pragma once
#include "Enemy.h"

class HeavyEnemy : public Enemy {
public:
    HeavyEnemy(Texture &texture, Vector2f pos);
    
    void update(float dt) override;
};