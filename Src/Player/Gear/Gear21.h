#pragma once
#include"GearBase.h"

//UŒ‚—Í•ªUŒ‚‘¬“x‚ªã‚ª‚èA‚»‚Ì•ªUŒ‚—Í‚Í—‚¿‚é
//Œ»İ50%•ª‚ÌUŒ‚—Í‚ğUŒ‚‘¬“x‚É•ÏŠ·‚·‚é‚æ‚¤‚É‚µ‚Ä‚¢‚é

class C_Gear21 : public C_GearBase
{
public:
	C_Gear21() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear21.png") {};
	~C_Gear21() {};

	static const int Number = 21;

	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;

	void OpeningActiveGear()override;
	void OnceActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;
private:
	float m_atkBonus = 5;

	float decreaseAtk = 0;
	float increaseAtkSpeed = 0;
	
	const float atkDownRatio = 0.5f;
	const float atkLowerLimit = 1;
	const float conversionFactor = 1; // UŒ‚—Í‚Ì‘‰Á—Ê‚ğUŒ‚‘¬“x‚Ì‘‰Á—Ê‚É•ÏŠ·‚·‚éŒW”
};