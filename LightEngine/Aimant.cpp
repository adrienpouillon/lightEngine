#include "Aimant.h"
#include "Garden.h"
#include "Zombie.h"
#include "Sun.h"

void Aimant::OnInitialize()
{
	Plant::OnInitialize();
	SetTag(TYPEPLANTPEAT);
}

void Aimant::OnCollision(Entity* other)
{
	if (other->GetTag() <= TYPEZOMBIE)
	{
		LifeLessLess();
	}
	SetIsCollide(true);
}

void Aimant::OnUpdate()
{
	Plant::OnUpdate();
}

void Aimant::IaAction()
{
	if (GetCanBoost() || GetCanReload())
	{
		std::vector<Entity*> allZombieRa = EUtils::AllEntityTag(TYPEZOMBIERA);
		if (allZombieRa.size() > 0)
		{
			if (GetCanBoost()) {/*on peut tirer*/Boost(TAGACTION3); }
			else if (GetCanReload()) {/*on peut super charger*/SuperReload(); }
		}
		else if (EUtils::IsAlongLine(this) == false)
		{
			/*il y a un enemie*/
			if (!EUtils::IsAreaEmpty(this, GetRadius() * 5))
			{
				/*il y a un enemie proche sur notre ligne mais pas de plante au dessus et au dessous*/
				if (GetCanBoost()) {/*on peut tirer*/Boost(TAGACTION3); }
				else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
			}
			else
			{
				//si pas d'enemie proche
				if (GetCanBoost()) {/*on peut tirer*/Boost(TAGACTION2); }
				else if (GetCanReload()) {/*si peut recharger*/Reload(); }
			}
		}
		else
		{
			//il y a personne sur notre ligne
			if (GetCanBoost()) {/*on peut tirer*/Boost(TAGACTION1); }
			else if (GetCanReload()) {/*si peut recharger*/Reload(); }
		}
	}
}

void Aimant::OnBoost(int tag)
{
	Garden* garden = GetScene<Garden>();
	sf::Vector2f pos = GetPosition();
	switch (tag)
	{
	case TAGACTION1:
		//Attirer un soleil
		garden->AttactSun(pos);
		break;
	case TAGACTION2:
		//Attire deux soleils
		garden->AttactSun(pos);
		garden->AttactSun(pos);
		break;
	case TAGACTION3:
		//Attire tout les soleils
		garden->AttactSunAll(pos);
		break;
	case TAGACTION4:

		break;
	case TAGACTION5:

		break;
	case TAGACTION6:

		break;
	case TAGACTION7:

		break;
	case TAGACTION8:

		break;
	}
}


