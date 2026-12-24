#pragma once
#include "Enemy1.h"

// 牡羊座が召喚する小型の羊。開幕突進は使わない。
class Enemy3 : public Enemy1
{
public:
    Enemy3();
    static bool PreloadSprites();

private:
    static SpriteSet s_aries;


};
