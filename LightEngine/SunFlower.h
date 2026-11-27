#pragma once
#include "Plant.h"
class SunFlower : public Plant
{
protected:
	
public:

	void OnInitialize();

	virtual void OnCollision(Entity* other);

	virtual void OnUpdate();

	virtual void ActionDead();

	virtual void IaAction();

	void OnBoost(int tag);

};

