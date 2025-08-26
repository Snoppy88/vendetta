#include <defines.h>
#include <Natives.h>

namespace Self
{
	bool semiInvincible = 0;
	void SemiInvincible()
	{
		if (semiInvincible)
		{
			ENTITY::SET_ENTITY_HEALTH(playerPED, ENTITY::GET_ENTITY_MAX_HEALTH(playerPED));
			PED::SET_PED_ARMOUR(playerPED, 200);
		}
	}

	bool breathUnderwater = 0;
	void BreathUnderwater()
	{
		if (breathUnderwater)
			PED::SET_PED_MAX_TIME_UNDERWATER(playerID, 100);
	}

	bool wipeBlood = 0;
	void WipeBlood()
	{
		if (wipeBlood)
			PED::CLEAR_PED_BLOOD_DAMAGE(playerPED);
	}

	void MaxHealth()
	{
		ENTITY::SET_ENTITY_HEALTH(playerPED, PED::GET_PED_MAX_HEALTH(playerPED));
	}

	void MaxArmour()
	{
		//PED::SET_PED_ARMOUR(playerPED, PLAYER::GET_PLAYER_MAX_ARMOUR(playerPED));
		PED::SET_PED_ARMOUR(playerPED, 200);
	}

	void Suicide()
	{
		ENTITY::SET_ENTITY_HEALTH(playerPED, 0);
	}

	void PenetrateArmour()
	{
		PED::SET_PED_ARMOUR(playerPED, -PED::GET_PED_ARMOUR(playerPED));
	}

	void FunctionLoop()
	{
		//Invincible();
		SemiInvincible();
		BreathUnderwater();
		WipeBlood();
	}
}