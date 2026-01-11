#include "RegularEnemy.h"

RegularEnemy::RegularEnemy(Texture &texture, Vector2f pos) 
    : Enemy(texture, 100.0f, 30, 0.3f,0.15f)
{
    setPosition(pos.x, pos.y);
}
void RegularEnemy::update(float dt) {
    sprite.move(0, speed * dt);
    updateHealthBarPosition(); 
}