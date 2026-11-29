#include "Combat/GrenadeWeapon.h"

AGrenadeWeapon::AGrenadeWeapon()
{
	WeaponType = EGoneWrongWeaponType::Grenade;
	BaseDamage = 80.f;
	Range = 0.f;
	FireInterval = 1.0f;
}
