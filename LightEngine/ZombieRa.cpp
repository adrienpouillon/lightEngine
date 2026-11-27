#include "ZombieRa.h"
#include "Garden.h"
#include "Shot.h"
#include "Plant.h"
#include "Sun.h"

void ZombieRa::OnInitialize()
{
	Zombie::OnInitialize();
	SetTag(TYPEZOMBIERA);
}

void ZombieRa::OnCollision(Entity* other)
{
	Zombie::OnCollision(other);
}

void ZombieRa::Collide(Entity* other)
{
	if (other->GetTag() == TYPESUN)
	{
		if (Sun* sun = Garden::GetTypeConvert<Sun*>(other))
		{
			sun->ActionDeadZombie();
		}
	}
	else
	{
		Zombie::Collide(other);
	}
}

void ZombieRa::OnUpdate()
{
	Zombie::OnUpdate();

	Garden* garden = GetScene<Garden>();
	sf::Vector2f pos = GetPosition();
	garden->AttactSun(pos);
}

void ZombieRa::ActionDead()
{
	Zombie::ActionDead();
	Garden* garden = GetScene<Garden>();
	garden->IncreasePlantCoin(9);
}