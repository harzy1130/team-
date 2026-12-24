#include "Pch.h"
#include "Enemy3.h"

Enemy1::SpriteSet Enemy3::s_aries = {
    L"Src/Enemy/Texture/Enemy3_Walk.png",
    L"Src/Enemy/Texture/Enemy3_Attack.png",
    L"Src/Enemy/Texture/Enemy3_Death.png",
    false, {} 
};

Enemy3::Enemy3() : Enemy1(s_aries) {}

bool Enemy3::PreloadSprites()
{
    return s_aries.Preload();
}
