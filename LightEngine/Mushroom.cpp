#include "Mushroom.h"
#include "Garden.h"
#include "Zombie.h"
#include "Sun.h"

void Mushroom::OnInitialize()
{
	Plant::OnInitialize();
	SetTag(TYPEPLANTPEAT);
}

void Mushroom::OnCollision(Entity* other)
{
	if (other->GetTag() <= TYPEZOMBIE)
	{
		LifeLessLess();
	}
	SetIsCollide(true);
}

void Mushroom::OnUpdate()
{
	Plant::OnUpdate();
}

void Mushroom::ActionDead()
{
	Plant::ActionDead();
	GetScene<Garden>()->InstanceShotRoc(this, MYLINE);
}

void Mushroom::IaAction()
{
	if (GetCanShoot() || GetCanReload())
	{
		if (EUtils::IsAlongLine(this) == false)
		{
			/*il y a un enemie*/
			if (!EUtils::IsAreaEmpty(this, GetRadius() * 5))
			{
				/*il y a un enemie proche sur notre ligne mais pas de plante au dessus et au dessous*/
				if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION2); }
				else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
			}
			else
			{
				//si pas d'enemie proche
				if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION1); }
				else if (GetCanReload()) {/*si peut recharger*/Reload(); }
			}
		}
		else
		{
			if (GetCanReload()) {/*si peut recharger*/Reload(); }
		}
	}
}

void Mushroom::OnShoot(int tag)
{
	Garden* garden = GetScene<Garden>();
	sf::Vector2f pos = GetPosition();
	switch (tag)
	{
	case TAGACTION1:
		//tirer sur notre ligne
		garden->InstanceShot(this, MYLINE);
		break;
	case TAGACTION2:
		//super tirer sur notre ligne
		garden->InstanceShotRoc(this, MYLINE);
		AmmoLessLess();
		AmmoLessLess();
		break;
	case TAGACTION3:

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
