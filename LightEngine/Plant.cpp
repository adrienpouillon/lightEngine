#include "Plant.h"
#include "Garden.h"
#include "Zombie.h"
#include "Shot.h"


void Plant::OnInitialize()
{
	Alive::OnInitialize(5000);
	StateManager::InitBase(this);
	SetTag(TYPEPLANT);
}

void Plant::OnCollision(Entity* other)
{
	
}

void Plant::OnUpdate()
{
	Alive::OnUpdate();
	StateManager::OnUpdate(GetDeltaTime());

	if(GetScene<Garden>()->GetIaPlant())
	{
		IaAction();
	}
}

void Plant::IaAction()
{

}

void Plant::ActionDead()
{
	Garden* garden = GetScene<Garden>();
	garden->IncreasePlantEated();
	garden->IncreaseZombieCoin(1000);
	Entity::Destroy();
}

void Plant::IsAreaEmptyShoot(int tagEmpty, int tagNoEmpty)
{
	if (!EUtils::IsAreaEmpty(this, GetRadius() * 5))
	{
		if (GetCanShoot()) {/*on peut booster*/Shoot(tagNoEmpty); }
		else if (GetCanReload()) {/*on peut recharger*/Reload(); }
	}
	else
	{
		if (GetCanShoot()) {/*on peut booster*/Shoot(tagEmpty); }
		else if (GetCanReload()) {/*on peut recharger*/Reload(); }
	}
}

void Plant::IsAreaEmptyBoost(int tagEmpty, int tagNoEmpty)
{
	if (!EUtils::IsAreaEmpty(this, GetRadius() * 5))
	{
		if (GetCanBoost()) {/*on peut booster*/Boost(tagNoEmpty); }
		else if (GetCanReload()) {/*on peut recharger*/Reload(); }
	}
	else
	{
		if (GetCanBoost()) {/*on peut booster*/Boost(tagEmpty); }
		else if (GetCanReload()) {/*on peut recharger*/Reload(); }
	}
}


