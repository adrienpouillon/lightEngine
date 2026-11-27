#include "MushroomSun.h"
#include "Garden.h"
#include "Zombie.h"
#include "Sun.h"

void MushroomSun::OnInitialize()
{
	Plant::OnInitialize();
	SetTag(TYPEPLANTPEAT);
}

void MushroomSun::OnCollision(Entity* other)
{
	if (other->GetTag() <= TYPEZOMBIE)
	{
		LifeLessLess();
	}
	SetIsCollide(true);
}

void MushroomSun::OnUpdate()
{
	Plant::OnUpdate();

	Garden* garden = GetScene<Garden>();
	if (garden->GenerateRandomNumber(0, 5) == 2)
	{
		LifeLessLess();
	}
}

void MushroomSun::ActionDead()
{
	Plant::ActionDead();

	Garden* garden = GetScene<Garden>();

	sf::Vector2f pos = GetPosition();
	sf::Vector2f ran;
	ran = garden->SunMoreLessWithRadius(GetRadius());
	garden->InstanceSunDouble(sf::Vector2f(pos.x, pos.y), sf::Vector2f(pos.x + ran.x, pos.y + ran.y));
	ran = garden->SunMoreLessWithRadius(GetRadius());
	garden->InstanceSunDouble(sf::Vector2f(pos.x, pos.y), sf::Vector2f(pos.x + ran.x, pos.y + ran.y));
	ran = garden->SunMoreLessWithRadius(GetRadius());
	garden->InstanceSunDouble(sf::Vector2f(pos.x, pos.y), sf::Vector2f(pos.x + ran.x, pos.y + ran.y));
	ran = garden->SunMoreLessWithRadius(GetRadius());
	garden->InstanceSunDouble(sf::Vector2f(pos.x, pos.y), sf::Vector2f(pos.x + ran.x, pos.y + ran.y));
}

void MushroomSun::IaAction()
{
	if (GetCanBoost() || GetCanReload())
	{
		IsAreaEmptyBoost(TAGACTION1, TAGACTION2);
	}
}

void MushroomSun::OnBoost(int tag)
{
	Garden* garden = GetScene<Garden>();
	switch (tag)
	{
	case TAGACTION1:
	{
		//creer un sun
		sf::Vector2f pos = GetPosition();
		sf::Vector2f ran = garden->SunMoreLessWithRadius(GetRadius());
		garden->InstanceSun(sf::Vector2f(pos.x, pos.y), sf::Vector2f(pos.x + ran.x, pos.y + ran.y));
		break;
	}
	case TAGACTION2:
	{
		//creer un double sun
		sf::Vector2f pos = GetPosition();
		sf::Vector2f ran = garden->SunMoreLessWithRadius(GetRadius());
		garden->InstanceSunDouble(sf::Vector2f(pos.x, pos.y), sf::Vector2f(pos.x + ran.x, pos.y + ran.y));
		AmmoLessLess();
		break;
	}
	case TAGACTION3:
	{

		break;
	}
	case TAGACTION4:
	{

		break;
	}
	case TAGACTION5:
	{

		break;
	}
	case TAGACTION6:
	{

		break;
	}
	case TAGACTION7:
	{

		break;
	}
	case TAGACTION8:
	{

		break;
	}
	}
}