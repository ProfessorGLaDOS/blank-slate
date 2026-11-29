#include "Combat/GunWeapon.h"

AGunWeapon::AGunWeapon()
{
	WeaponType = EGoneWrongWeaponType::Gun;
	BaseDamage = 18.f;
	Range = 3500.f;
	FireInterval = 0.18f;
}
