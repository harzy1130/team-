#pragma once
#include "Enemy1.h"

// ‰²—rÀ‚ª¢Š«‚·‚é¬Œ^‚Ì—rBŠJ–‹“Ëi‚Íg‚í‚È‚¢B
class Enemy3 : public Enemy1
{
public:
    Enemy3();
	Enemy3(C_UIManager* a_pUIManager) : Enemy1(s_aries) {SetUIManager(a_pUIManager);}
    static bool PreloadSprites();

private:
    static SpriteSet s_aries;


};
