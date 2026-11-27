#pragma once
#include "Entity.h"
#include "Utils.h"
#include "Alive.h"
#include "StateManager.h"
#include "defineShot.h"

class Plant :public Entity, public Alive, public StateManager
{
protected:
	
public:

	void OnInitialize();

	virtual void OnCollision(Entity* other);

	virtual void OnUpdate();

	virtual void IaAction();

	virtual void ActionDead();

	void IsAreaEmptyShoot(int tagEmpty, int tagNoEmpty);
	void IsAreaEmptyBoost(int tagEmpty, int tagNoEmpty);

};

