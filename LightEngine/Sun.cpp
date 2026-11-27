#include "Sun.h"
#include "Garden.h"
#include "Zombie.h"
#include "CristalLight.h"
#include "Aimant.h"

void Sun::OnInitialize()
{
	SetTag(TYPEPLANT);
	SetDestroyTime(5.f);
}

void Sun::OnCollision(Entity* other)
{
	if (other == nullptr)
	{
		ActionDead();
	}
	else
	{
		if (CristalLight* cristalLight = dynamic_cast<CristalLight*>(other))
		{
			cristalLight->IncreaseCoin(GetCoefSun()*10);
			ActionDead();
		}
		else if (Aimant* aimant = dynamic_cast<Aimant*>(other))
		{
			Garden* garden = GetScene<Garden>();
			garden->IncreasePlantCoin(GetCoefSun());
			ActionDead();
		}
	}
}

void Sun::OnUpdate()
{
	Garden* garden = GetScene<Garden>();
	sf::Vector2f posMouse = garden->GetMousePosition();
	if (IsInside(posMouse.x, posMouse.y))
	{
		ActionDeadPlant();
	}

	if (garden->GetIaPlantCreat())
	{
		float time = GetDestroyTime();
		SetDestroyTime(time - GetDeltaTime());
		if (time < 0)
		{
			ActionDeadPlant();
		}
	}

	if (mTarget.isSet)
	{
		float SunWidth = mShape.getRadius() * 2.f;
		sf::Vector2i size = GameManager::Get()->GetWindowSize();
		Entity::OutWindow(size.y*3, SunWidth);
	}
}

void Sun::ActionDead()
{
	Destroy();
}

void Sun::ActionDeadPlant()
{
	Garden* garden = GetScene<Garden>();
	garden->IncreasePlantCoin(GetCoefSun());
	ActionDead();
}

void Sun::ActionDeadZombie()
{
	Garden* garden = GetScene<Garden>();
	float coef = (float)GetRadius() / (float)SUNRADIUS;
	garden->IncreaseZombieCoin((int)(100.f * coef * coef) + 1);
	ActionDead();
}


void Sun::SetDestroyTime(float destroyTime)
{
	mDestroyProgress = destroyTime;
}

float Sun::GetDestroyTime()
{
	return mDestroyProgress;
}

void Sun::SetFallSun()
{
	sf::Vector2f pos = GetPosition();
	sf::Vector2i size = GameManager::Get()->GetWindowSize();
	if (pos.y < 0.f)
	{
		int ran = Garden::GenerateRandomNumber(0, 20);
		GoToPosition(pos.x, pos.y + (float)(size.y * 2), 100.f + (float)ran, false);
	}
}

int Sun::GetCoefSun()
{
	float coef = (float)GetRadius() / (float)SUNRADIUS;
	if (coef == 1)
	{
		return (int)(3.562f) + 1;
	}
	else
	{
		return (int)(3.562f * coef * coef * coef * coef) + 1;
	}
}
