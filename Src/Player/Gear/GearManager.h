#pragma once
#include"GearBase.h"
class C_GearManager
{
public:
	C_GearManager() {};
	~C_GearManager() {};

	std::unique_ptr<C_GearBase> CreateGear(int a_gearNumber);

private:

};