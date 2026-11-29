#include "Combat/KnifeWeapon.h"

AKnifeWeapon::AKnifeWeapon()
{
	WeaponType = EGoneWrongWeaponType::Knife;
	BaseDamage = 25.f;
	Range = 180.f;
	FireInterval = 0.45f;
}
