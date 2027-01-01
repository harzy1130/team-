#include "GearManager.h"
#include"Gear0.h"
#include"Gear1.h"
#include"Gear2.h"
#include"Gear3.h"
#include"Gear4.h"
#include"Gear5.h"
#include"Gear6.h"
#include"Gear7.h"
#include"Gear8.h"
#include"Gear9.h"
#include"Gear10.h"
#include"Gear11.h"
#include"Gear12.h"
#include"Gear13.h"
#include"Gear14.h"
#include"Gear15.h"
#include"Gear16.h"
#include"Gear17.h"
#include"Gear18.h"
#include"Gear19.h"
#include"Gear20.h"
#include"Gear21.h"
#include"Gear22.h"
#include"Gear23.h"
#include"Gear24.h"
#include"Gear25.h"
#include"Gear26.h"
#include"Gear27.h"
#include"Gear28.h"
#include"Gear29.h"
#include"Gear30.h"
#include"Gear32.h"
#include"Gear33.h"

std::unique_ptr<C_GearBase> C_GearManager::CreateGear(int a_gearNumber)
{
	switch (a_gearNumber)
	{
	case C_Gear0::Number:
		return std::make_unique<C_Gear0>();
	case C_Gear1::Number:
		return std::make_unique<C_Gear1>();
	case C_Gear2::Number:
		return std::make_unique<C_Gear2>();
	case C_Gear3::Number:
		return std::make_unique<C_Gear3>();
	case C_Gear4::Number:
		return std::make_unique<C_Gear4>();
	case C_Gear5::Number:
		return std::make_unique<C_Gear5>();
	case C_Gear6::Number:
		return std::make_unique<C_Gear6>();
	case C_Gear7::Number:
		return std::make_unique<C_Gear7>();
	case C_Gear8::Number:
		return std::make_unique<C_Gear8>();
	case C_Gear9::Number:
		return std::make_unique<C_Gear9>();
	case C_Gear10::Number:
		return std::make_unique<C_Gear10>();
	case C_Gear11::Number:
		return std::make_unique<C_Gear11>();
	case C_Gear12::Number:
		return std::make_unique<C_Gear12>();
	case C_Gear13::Number:
		return std::make_unique<C_Gear13>();
	case C_Gear14::Number:
		return std::make_unique<C_Gear14>();
	case C_Gear15::Number:
		return std::make_unique<C_Gear15>();
	case C_Gear16::Number:
		return std::make_unique<C_Gear16>();
	case C_Gear17::Number:
		return std::make_unique<C_Gear17>();
	case C_Gear18::Number:
		return std::make_unique<C_Gear18>();
	case C_Gear19::Number:
		return std::make_unique<C_Gear19>();
	case C_Gear20::Number:
		return std::make_unique<C_Gear20>();
	case C_Gear21::Number:
		return std::make_unique<C_Gear21>();
	case C_Gear22::Number:
		return std::make_unique<C_Gear22>();
	case C_Gear23::Number:
		return std::make_unique<C_Gear23>();
	case C_Gear24::Number:
		return std::make_unique<C_Gear24>();
	case C_Gear25::Number:
		return std::make_unique<C_Gear25>();
	case C_Gear26::Number:
		return std::make_unique<C_Gear26>();
	case C_Gear27::Number:
		return std::make_unique<C_Gear27>();
	case C_Gear28::Number:
		return std::make_unique<C_Gear28>();
	case C_Gear29::Number:
		return std::make_unique<C_Gear29>();
	case C_Gear30::Number:
		return std::make_unique<C_Gear30>();
	case C_Gear32::Number:
		return std::make_unique<C_Gear32>();
	case C_Gear33::Number:
		return std::make_unique<C_Gear33>();
	default:
		break;
	}
	return std::unique_ptr<C_Gear0>();
}
