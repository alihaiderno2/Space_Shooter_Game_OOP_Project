#pragma once
#include "Enemy.h"

class RegularEnemy : public Enemy {
public:
    RegularEnemy(Texture &texture, Vector2f pos);
    void update(float dt) override;
};