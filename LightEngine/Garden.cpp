#include "Garden.h"
#include "Utils.h"
#include <iostream>

#include "Shot.h"
#include "Sun.h"
#include "Zombie.h"
#include "ZombieRa.h"
#include "ZombieShot.h"
#include "Peat.h"
#include "Torch.h"
#include "SunFlower.h"
#include "Mower.h"
#include "Saw.h"
#include "CristalLight.h"
#include "Aimant.h"
#include "Mushroom.h"
#include "MushroomSun.h"
#include "TriplePeat.h"

#include "Debug.h"

void Garden::OnInitialize()
{
	mAllEntity = GameManager::Get()->GetTabEntity();
	mEntitySelected = nullptr;

	mModeCreator = MODEZOMBIE;
	mIaZombie = false;
	mIaPlant = true;
	mIaPlantCreat = false;
	mCheat = false;

	mDifficulty = CREATEMICRO;
	mTimeZombieCreatProgress = 25.f + (float)mDifficulty * 5.f;
	mNbCreationZombie = 0;
	mWave = -1;
	mHaveZombieInGame = false;

	mPlantCoin = 200;
	mZombieCoin = 1000;
	mZombiePass = 0;
	mZombieDestroy = 0;

	mMouse = CreateEntity<Mouse>(5, sf::Color::Red);

	srand(NULL);

}

void Garden::OnEvent(const sf::Event& event)
{
	if (event.type == sf::Event::MouseMoved)
	{
		SetMousePosition(sf::Vector2f(event.mouseMove.x, event.mouseMove.y));
	}

	if (event.type == sf::Event::EventType::MouseButtonPressed)
	{
		OnEventMouse(event);
	}
	if (event.type == sf::Event::EventType::KeyPressed)
	{
		OnEventKeyboard(event);
		srand(GetDeltaTime() * 254862916);
	}
}

void Garden::OnEventMouse(const sf::Event& event)
{
	if (event.mouseButton.button == sf::Mouse::Button::Left)
	{
		bool execute = false;
		for (auto it = (*mAllEntity).begin(); it != (*mAllEntity).end(); )
		{
			bool isShot = TryShot(*it, (float)event.mouseButton.x, (float)event.mouseButton.y);
			execute = execute || isShot;

			if (!(*it)->IsTag(TYPENO))
			{
				if (TrySetSelectedEntity(*it, (float)event.mouseButton.x, (float)event.mouseButton.y))
				{
					execute = true;
				}
			}
			++it;
		}

		if (mEntitySelected != nullptr)
		{
			if (!execute)
			{
			
				if (Saw* saw = GetTypeConvert<Saw*, Entity*>(mEntitySelected))
				{
					saw->GoToPosition(saw->GetPosition().x, (float)event.mouseButton.y);
				}
			}

			if (CristalLight* cristalLight = GetTypeConvert<CristalLight*, Entity*>(mEntitySelected))
			{
				if (cristalLight->GetCoin() > 0)
				{
					ShotVariable shotVariable = { ENTITYRADIUS / 2, LIFESHOT, MYLINE, COSTSHOT };
					cristalLight->CustomShoot(shotVariable, TAGACTION1);
					mEntitySelected = nullptr;
				}
			}
		}
	}

	if (event.mouseButton.button == sf::Mouse::Button::Middle)
	{
		bool execute = false;
		for (auto it = (*mAllEntity).begin(); it != (*mAllEntity).end(); )
		{
			if (!(*it)->IsTag(TYPENO))
			{
				if (TrySetSelectedEntity(*it, (float)event.mouseButton.x, (float)event.mouseButton.y))
				{
					execute = true;
				}
			}
			++it;
		}

		if (mEntitySelected != nullptr)
		{
			if (CristalLight* cristalLight = GetTypeConvert<CristalLight*, Entity*>(mEntitySelected))
			{
				if (cristalLight->GetCoin() > 0)
				{
					ShotVariable shotVariable = { ENTITYRADIUS * 3 / 4, LIFESHOT * 2, MYLINE, COSTSHOT * 4 };
					cristalLight->CustomShoot(shotVariable, TAGACTION2);
				}
				mEntitySelected = nullptr;
			}
		}
		
		if (mEntitySelected != nullptr)
		{
			for (auto it = (*mAllEntity).begin(); it != (*mAllEntity).end(); )
			{
				TryToErase(*it, (float)event.mouseButton.x, (float)event.mouseButton.y);
				++it;
			}
		}
	}

	if (event.mouseButton.button == sf::Mouse::Button::Right)
	{
		bool execute = false;
		for (auto it = (*mAllEntity).begin(); it != (*mAllEntity).end(); )
		{
			bool isShot = TryShotRoc(*it, (float)event.mouseButton.x, (float)event.mouseButton.y);
			execute = execute || isShot;

			if (!(*it)->IsTag(TYPENO))
			{
				if (TrySetSelectedEntity(*it, (float)event.mouseButton.x, (float)event.mouseButton.y))
				{
					execute = true;
				}
			}
			++it;
		}

		if (mEntitySelected != nullptr)
		{
			if (CristalLight* cristalLight = GetTypeConvert<CristalLight*, Entity*>(mEntitySelected))
			{
				if (cristalLight->GetCoin() > 0)
				{
					ShotVariable shotVariable = { ENTITYRADIUS * 2, LIFESHOT * 8, MYLINE, COSTSHOT * 10 };
					cristalLight->CustomShoot(shotVariable, TAGACTION3);
					mEntitySelected = nullptr;
				}
			}
		}
	}
}

void Garden::OnEventKeyboard(const sf::Event& event)
{
	if (event.key.code == sf::Keyboard::Space)
	{
		SetModeCreator(mModeCreator + 1);
		if (mModeCreator < MAXMODECREATOR)
		{
			return;
		}
		SetModeCreator(0);
	}

	if (event.key.code == sf::Keyboard::Z)
	{
		//Activer l'IA zombie = Z
		mIaZombie = !mIaZombie;
	}

	if (event.key.code == sf::Keyboard::P)
	{
		//Activer l'IA plante = P
		mIaPlant = !mIaPlant;
	}

	if (event.key.code == sf::Keyboard::M)
	{
		//Activer l'IA plante create = M
		mIaPlantCreat = !mIaPlantCreat;
	}

	if (event.key.code == sf::Keyboard::C)
	{
		//Activer cheat = C
		mCheat = !mCheat;
	}

	if (event.key.code == sf::Keyboard::D)
	{
		//Augmenter la difficulter = D
		mDifficulty++;
	}

	if (event.key.code == sf::Keyboard::S)
	{
		//Augmenter l'argent = S
		if (mModeCreator == MODEZOMBIE)
		{
			mZombieCoin += 50;
		}
		else if(mModeCreator == MODEPLANT)
		{
			mPlantCoin += 50;
		}
	}

	if (event.key.code == sf::Keyboard::Multiply)
	{
		GameManager::Get()->SetDeltaTimeScale(4);
	}

	if (event.key.code == sf::Keyboard::Add)
	{
		GameManager::Get()->SetDeltaTimeScale(2);
	}
	
	if (event.key.code == sf::Keyboard::Equal)
	{
		GameManager::Get()->SetDeltaTimeScale(1);
	}

	if (event.key.code == sf::Keyboard::Subtract)
	{
		GameManager::Get()->SetDeltaTimeScale(0.5);
	}

	if (event.key.code == sf::Keyboard::Divide)
	{
		GameManager::Get()->SetDeltaTimeScale(0.1);
	}

	

	if (event.key.code == sf::Keyboard::Numpad0)
	{
		//Creer Zombie ou Peat
		int line = LineUtils::SeachLine(mMousePos.y);
		switch(CreatPlantOrZombie(COSTZOMBIENORMAL, COSTPLANTPEAT))
		{
		case 1:
			//zombie creat + cost
			CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			IncreaseZombieCoin(-(COSTZOMBIENORMAL + 1));
			break;
		case 2:
			//zombie creat
			CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			break;
		case 3:
			//Plant creat + cost
			if (CreatNewPeat(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				IncreasePlantCoin(-(COSTPLANTPEAT + 1));
			}
			break;
		case 4:
			//Plant creat
			CreatNewPeat(ENTITYRADIUS, false, LIFEPLANT, line);
			break;
		}
	}

	if (event.key.code == sf::Keyboard::Numpad1)
	{
		//Creer Zombie Cone ou Torch
		int line = LineUtils::SeachLine(mMousePos.y);
		switch (CreatPlantOrZombie(COSTZOMBIECONE, COSTPLANTTORCH))
		{
		case 1:
			//zombie creat + cost
			CreatZombieCone(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIECONE, SPEEDZOMBIE);
			IncreaseZombieCoin(-(COSTZOMBIECONE + 1));
			break;
		case 2:
			//zombie creat
			CreatZombieCone(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIECONE, SPEEDZOMBIE);
			break;
		case 3:
			//Plant creat + cost
			if (CreatNewTorch(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				IncreasePlantCoin(-(COSTPLANTTORCH + 1));
			}
			break;
		case 4:
			//Plant creat
			CreatNewTorch(ENTITYRADIUS, false, LIFEPLANT, line);
			break;
		}
	}

	if (event.key.code == sf::Keyboard::Numpad2)
	{
		//Creer Zombie Sport ou Sun Flower
		int line = LineUtils::SeachLine(mMousePos.y);
		switch (CreatPlantOrZombie(COSTZOMBIESPORT, COSTPLANTSUNFLOWER))
		{
		case 1:
			//zombie creat + cost
			CreatZombieSport(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIESPORT, SPEEDZOMBIE);
			IncreaseZombieCoin(-(COSTZOMBIESPORT + 1));
			break;
		case 2:
			//zombie creat
			CreatZombieSport(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIESPORT, SPEEDZOMBIE);
			break;
		case 3:
			//Plant creat + cost
			if (CreatNewSunFlower(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				IncreasePlantCoin(-(COSTPLANTSUNFLOWER + 1));
			}
			break;
		case 4:
			//Plant creat
			CreatNewSunFlower(ENTITYRADIUS, false, LIFEPLANT, line);
			break;
		}
	}

	if (event.key.code == sf::Keyboard::Numpad3)
	{
		//Creer Zombie Râ ou Saw
		int line = LineUtils::SeachLine(mMousePos.y);
		switch (CreatPlantOrZombie(COSTZOMBIERA, COSTPLANTSAW))
		{
		case 1:
			//zombie creat + cost
			CreatZombieRa(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIERA, SPEEDZOMBIE);
			IncreaseZombieCoin(-(COSTZOMBIERA + 1));
			break;
		case 2:
			//zombie creat
			CreatZombieRa(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIERA, SPEEDZOMBIE);
			break;
		case 3:
			//Plant creat + cost
			if (CreatNewSaw(ENTITYRADIUS, false, LIFESAW, mMousePos.x))
			{
				IncreasePlantCoin(-(COSTPLANTSAW + 1));
			}
			break;
		case 4:
			//Plant creat
			CreatNewSaw(ENTITYRADIUS, false, LIFESAW, mMousePos.x);
			break;
		}
	}

	if (event.key.code == sf::Keyboard::Numpad4)
	{
		//Creer Zombie Shot ou Mower
		int line = LineUtils::SeachLine(mMousePos.y);
		switch (CreatPlantOrZombie(COSTZOMBIESHOT, COSTPLANTMOWER))
		{
		case 1:
			//zombie creat + cost
			CreatZombieShot(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIESHOT, SPEEDZOMBIE);
			IncreaseZombieCoin(-(COSTZOMBIESHOT + 1));
			break;
		case 2:
			//zombie creat
			CreatZombieShot(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIESHOT, SPEEDZOMBIE);
			break;
		case 3:
			//Plant creat + cost
			if (CreatNewMower(ENTITYRADIUS, false, line))
			{
				IncreasePlantCoin(-(COSTPLANTMOWER + 1));
			}
			break;
		case 4:
			//Plant creat
			CreatNewMower(ENTITYRADIUS, false, line);
			break;
		}
	}

	if (event.key.code == sf::Keyboard::Numpad5)
	{
		//Creer Zombie Giant ou Cristal Light
		int line = LineUtils::SeachLine(mMousePos.y);
		switch (CreatPlantOrZombie(COSTZOMBIEBIG, COSTPLANTCRISTALLIGHT))
		{
		case 1:
			//zombie creat + cost
			CreatZombie(ENTITYRADIUS * 1.5f, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIE * 20, SPEEDZOMBIE);
			IncreaseZombieCoin(-(COSTZOMBIEBIG + 1));
			break;
		case 2:
			//zombie creat
			CreatZombie(ENTITYRADIUS * 1.5f, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIE * 20, SPEEDZOMBIE);
			break;
		case 3:
			//Plant creat + cost
			if (CreatNewCristalLight(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				IncreasePlantCoin(-(COSTPLANTCRISTALLIGHT + 1));
			}
			break;
		case 4:
			//Plant creat
			CreatNewCristalLight(ENTITYRADIUS, false, LIFEPLANT, line);
			break;
		}
	}

	if (event.key.code == sf::Keyboard::Numpad6)
	{
		//Creer Zombie Cone Giant ou ...
		int line = LineUtils::SeachLine(mMousePos.y);
		switch (CreatPlantOrZombie(COSTZOMBIECONEBIG, 0))
		{
		case 1:
			//zombie creat + cost
			CreatZombieCone(ENTITYRADIUS * 1.5f, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIE * 10, SPEEDZOMBIE / 2);
			IncreaseZombieCoin(-(COSTZOMBIECONEBIG + 1));
			break;
		case 2:
			//zombie creat
			CreatZombieCone(ENTITYRADIUS * 1.5f, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIE * 10, SPEEDZOMBIE / 2);
			break;
		case 3:
			//Plant creat + cost
			if (CreatNewAimant(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				  IncreasePlantCoin(-(COSTPLANTPEAT + 1));
			}
			break;
		case 4:
			//Plant creat
			CreatNewAimant(ENTITYRADIUS, false, LIFEPLANT, line);
			break;
		}
	}

	if (event.key.code == sf::Keyboard::Numpad7)
	{
		//Creer Zombie ou Peat
		int line = LineUtils::SeachLine(mMousePos.y);
		switch (CreatPlantOrZombie(COSTZOMBIENORMAL, COSTPLANTPEAT))
		{
		case 1:
			//zombie creat + cost
			//CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			//IncreaseZombieCoin(-(COSTZOMBIENORMAL + 1));
			break;
		case 2:
			//zombie creat
			//CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			break;
		case 3:
			//Plant creat + cost
			if (CreatNewMushroom(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				IncreasePlantCoin(-(COSTPLANTMUSHROOM + 1));
			}
			break;
		case 4:
			//Plant creat
			CreatNewMushroom(ENTITYRADIUS, false, LIFEPLANT, line);
			break;
		}
	}

	if (event.key.code == sf::Keyboard::Numpad8)
	{
		//Creer Zombie ou Peat
		int line = LineUtils::SeachLine(mMousePos.y);
		switch (CreatPlantOrZombie(COSTZOMBIENORMAL, COSTPLANTPEAT))
		{
		case 1:
			//zombie creat + cost
			//CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			//IncreaseZombieCoin(-(COSTZOMBIENORMAL + 1));
			break;
		case 2:
			//zombie creat
			//CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			break;
		case 3:
			//Plant creat + cost
			if (CreatNewMushroomSun(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				IncreasePlantCoin(-(COSTPLANTMUSHROOMSUN + 1));
			}
			break;
		case 4:
			//Plant creat
			CreatNewMushroomSun(ENTITYRADIUS, false, LIFEPLANT, line);
			break;
		}
	}

	if (event.key.code == sf::Keyboard::Numpad9)
	{
		//Creer Zombie ou Peat
		int line = LineUtils::SeachLine(mMousePos.y);
		switch (CreatPlantOrZombie(COSTZOMBIENORMAL, COSTPLANTPEAT))
		{
		case 1:
			//zombie creat + cost
			//CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			//IncreaseZombieCoin(-(COSTZOMBIENORMAL + 1));
			break;
		case 2:
			//zombie creat
			//CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			break;
		case 3:
			//Plant creat + cost
			if (CreatNewTriplePeat(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				IncreasePlantCoin(-(COSTPLANTTRIPLEPEAT + 1));
			}
			break;
		case 4:
			//Plant creat
			CreatNewTriplePeat(ENTITYRADIUS, false, LIFEPLANT, line);
			break;
		}
	}
}

int Garden::CreatPlantOrZombie(int costZombie, int costPlant)
{
	if (!mCheat)
	{
		if (mModeCreator == MODEZOMBIE)
		{
			if (mZombieCoin > costZombie)
			{
				return 1;
			}
		}
		else if (mModeCreator == MODEPLANT)
		{
			if (mPlantCoin > costPlant)
			{
				return 3;
			}
		}
	}
	else
	{
		if (mModeCreator == MODEZOMBIE)
		{
			return 2;
		}
		else if (mModeCreator == MODEPLANT)
		{
			return 4;
		}
	}
	return 0;
}

void Garden::OnUpdate()
{
	if(mIaZombie)
	{
		IaActionZombie();
		FallSun(300);
	}
	if (mIaPlantCreat)
	{
		IaActionPlantCreat();
	}

	if (mModeCreator == MODEZOMBIE)
	{
		DrawZombie();
	}
	else
	{
		DrawPlant();
	}

	CountWave();
}

void Garden::DrawPlant()
{
	sf::Vector2i sizeWindow = GameManager::Get()->GetWindowSize();
	sf::Color colorCoin;
	if (!mCheat)
	{
		if (mIaPlantCreat)
		{
			colorCoin = sf::Color::Blue;
		}
		else
		{
			colorCoin = sf::Color::Green;
		}
	}
	else
	{
		colorCoin = sf::Color::White;
	}

	std::string stringCoin = std::to_string(mPlantCoin) + " Soleil";
	Debug::DrawText(((float)sizeWindow.x / 16.f), 0.f, stringCoin, colorCoin);

	std::string stringDestroy = std::to_string(mZombieDestroy) + " Zombie tue'";
	Debug::DrawText((float)(sizeWindow.x * 5.f) / 8.f, 0.f, stringDestroy, sf::Color::Green);

	std::string stringZombieCreat;
	if (mIaZombie)
	{
		if (CREATEMICRO > mDifficulty) { stringZombieCreat = "Mode: Dormant"; }
		else if (CREATELOW > mDifficulty) { stringZombieCreat = "Mode: Tres Lent"; }
		else if (CREATENORMAL > mDifficulty) { stringZombieCreat = "Mode: Lent"; }
		else if (CREATEFAST > mDifficulty) { stringZombieCreat = "Mode: Normal"; }
		else if (CREATEAPPOCALYPSE > mDifficulty) { stringZombieCreat = "Mode: Rapide"; }
		else if (CREATEINFINITY > mDifficulty) { stringZombieCreat = "Mode: Appocalypse"; }
		else if (CREATENOSTOP > mDifficulty) { stringZombieCreat = "Mode: Infinity"; }
		else if (mDifficulty > CREATENOSTOP) { stringZombieCreat = "Mode: Non Stop"; }
		else { stringZombieCreat = "Mode: Aucun"; }
	}
	else
	{
		stringZombieCreat = "Mode: Aucun";
	}
	Debug::DrawText((float)(sizeWindow.x * 5) / 6.f, 0.f, stringZombieCreat, sf::Color::Red);
}

void Garden::DrawZombie()
{
	sf::Vector2i sizeWindow = GameManager::Get()->GetWindowSize();
	sf::Color colorCoin;
	if (!mCheat)
	{
		colorCoin = sf::Color::Red;
	}
	else
	{
		colorCoin = sf::Color::White;
	}

	std::string stringCoin = std::to_string(mZombieCoin) + " Cerveaux ";
	Debug::DrawText(((float)sizeWindow.x / 16.f), 0.f, stringCoin, colorCoin);

	std::string stringPass = std::to_string(mZombiePass) + " Zombie qui a passe' vos defenses";
	Debug::DrawText(((float)sizeWindow.x / 4.f), 0.f, stringPass, sf::Color::Red);

	std::string stringEat = std::to_string(mPlantEated) + " Plante manger";
	Debug::DrawText((float)(sizeWindow.x * 5) / 8.f, 0.f, stringEat, sf::Color::Red);

	std::string stringWave = std::to_string(mWave) + " Wave Lose";
	Debug::DrawText((float)(sizeWindow.x * 5) / 6.f, 0.f, stringWave, sf::Color::Green);
}

void Garden::FallSun(int probability)
{
	sf::Vector2i size = GameManager::Get()->GetWindowSize();
	sf::Vector2f min = sf::Vector2f(ENTITYRADIUS, (float)-size.y + ENTITYRADIUS);
	sf::Vector2f max = sf::Vector2f((float)size.x - ENTITYRADIUS, -ENTITYRADIUS);
	if (Garden::GenerateRandomNumber(0, probability) == 0)
	{
		sf::Vector2f ran = MoreLess(min, max);
		InstanceSun(sf::Vector2f(ran.x, ran.y));
	}
}

void Garden::AttactSun(sf::Vector2f posTo)
{
	std::vector<Sun*> allSun = GetAllEntity<Sun>();
	int lenght = allSun.size() - 1;
	if (lenght < 0)
		return;

	int ran = Garden::GenerateRandomNumber(0, lenght);
	if (allSun[ran]->GetTargetIsSet() == false)
	{
		allSun[ran]->GoToPosition(posTo.x, posTo.y, 100.f);
		allSun[ran]->GetShape()->setFillColor(sf::Color::Blue);
	}
}

void Garden::AttactSunAll(sf::Vector2f posTo)
{
	std::vector<Sun*> allSun = GetAllEntity<Sun>();
	int lenght = allSun.size() - 1;
	for (int i = 0; i < lenght; i++)
	{
		if (allSun[i]->GetTargetIsSet() == false)
		{
			allSun[i]->GoToPosition(posTo.x, posTo.y, 100.f);
			allSun[i]->GetShape()->setFillColor(sf::Color::Blue);
		}
	}
}

sf::Vector2f Garden::SunMoreLessWithRadius(float radius)
{
	float diametre = radius * 2;
	return Garden::MoreLess(sf::Vector2f(-diametre, -diametre), sf::Vector2f(diametre, diametre));
}


bool Garden::TrySetSelectedEntity(Entity* pEntity, int x, int y)
{
	if (pEntity->IsInside(x, y) == false)
		return false;

	mEntitySelected = pEntity;
	return true;
}

bool Garden::TryToErase(Entity* pEntity, float x, float y)
{
	if (pEntity == mMouse)
		return false;
	if (pEntity->IsInside(x, y) == false)
		return false;

	if (Plant* plant = GetTypeConvert<Plant*>(pEntity))
	{
		plant->Destroy();
		IncreasePlantCoin(50);
		return true;
	}
	return false;
}

bool Garden::TryCollect(Entity* pEntity, float x, float y)
{
	if (pEntity == mMouse)
		return false;
	if (pEntity->IsInside(x, y) == false)
		return false;

	if (Sun* sun = GetTypeConvert<Sun*>(pEntity))
	{
		sun->ActionDead();
		return true;
	}
	return false;
}

bool Garden::TryShot(Entity* pEntity, float x, float y)
{
	if (pEntity == mMouse)
		return false;
	if (!pEntity->IsInside(x, y))
		return false;

	if(!mIaPlant)
	{
		if (Plant* plant = GetTypeConvert<Plant*>(pEntity))
		{
			if (plant->GetCanShoot()) {/*on peut tirer*/plant->Shoot(TAGACTION2); }
			else if (plant->GetCanBoost()) {/*on peut tirer*/plant->Shoot(TAGACTION1); }
			else if (plant->GetCanReload()) {/*si peut super charger*/plant->Reload(); }
			return true;
		}
	}

	if(mIaPlantCreat)
	{
		InstanceShot(pEntity, 0.f);
		return true;
	}
	return false;
}

bool Garden::TryShotRoc(Entity* pEntity, float x, float y)
{
	if (pEntity == mMouse)
		return false;
	if (!pEntity->IsInside(x, y))
		return false;

	if (!mIaPlant)
	{
		if (Plant* plant = GetTypeConvert<Plant*>(pEntity))
		{
			if (plant->GetCanShoot()) {/*on peut tirer*/plant->Shoot(TAGACTION2); }
			else if (plant->GetCanReload()) {/*si peut super charger*/plant->Reload(); }
			return true;
		}
	}

	if (mIaPlantCreat)
	{
		InstanceShotRoc(pEntity, 0.f);
		return true;
	}
	return false;
}

void Garden::InstanceShot(Entity* itsCreator, float verticalDirection, sf::Vector2f pos, float radiusShot)
{
	float sizeEntity = itsCreator->GetRadius();
	int type = itsCreator->GetTag();
	if (type <= TYPEZOMBIE)
	{
		sizeEntity = -(sizeEntity + radiusShot);
	}
	CreatShot(radiusShot, sf::Color::Yellow, sf::Vector2f(pos.x + sizeEntity, pos.y), false, 1, type, verticalDirection);
}

void Garden::InstanceShotRoc(Entity* itsCreator, float verticalDirection, sf::Vector2f pos, float radiusShot)
{
	float sizeEntity = itsCreator->GetRadius();
	int type = itsCreator->GetTag();
	if (type <= TYPEZOMBIE)
	{
		sizeEntity = -(sizeEntity + radiusShot);
	}
	CreatShot(radiusShot, sf::Color::Magenta, sf::Vector2f(pos.x + sizeEntity, pos.y), false, 1 * 20, type, verticalDirection);
}

void Garden::CountWave()
{
	if (mHaveZombieInGame == true)
	{
		if (EUtils::NbEntityInLine<Zombie>(LINEONE))
			return;
		if (EUtils::NbEntityInLine<Zombie>(LINETWO))
			return;
		if (EUtils::NbEntityInLine<Zombie>(LINETHREE))
			return;
		mHaveZombieInGame = false;
	}
	else
	{
		if (EUtils::NbEntityInLine<Zombie>(LINEONE) || EUtils::NbEntityInLine<Zombie>(LINETWO) || EUtils::NbEntityInLine<Zombie>(LINETHREE) && mDifficulty != mFormerDifficulty)
		{
			mHaveZombieInGame = true;
			mWave++;
			mFormerDifficulty = mDifficulty;
		}
	}
}

bool Garden::CreatNewPeat(float radius, bool rigidBody, int life, int line)
{
	sf::Vector2i sizeWindow = GameManager::Get()->GetWindowSize();
	for (int i = STARTAREACREATPLANT;  i < ENDAREACREATPLANT; i += BETEWEENPLANT)
	{
		if (EUtils::IsZoneEmptyEntity<Plant>(sf::Vector2f((float)i,(float)line), 100.f))
		{
			CreatPeat(radius, sf::Vector2f((float)i, (float)line), rigidBody, life);
			return true;
		}
	}
	std::cout << "Peat not create" << std::endl;
	return false;
}

bool Garden::CreatNewTorch(float radius, bool rigidBody, int life, int line)
{
	sf::Vector2i sizeWindow = GameManager::Get()->GetWindowSize();
	for (int i = STARTAREACREATPLANT; i < ENDAREACREATPLANT; i += BETEWEENPLANT)
	{
		if (EUtils::IsZoneEmptyEntity<Plant>(sf::Vector2f((float)i, (float)line), 100.f))
		{
			CreatTorch(radius, sf::Vector2f((float)i, (float)line), rigidBody, life);
			return true;
		}
	}
	std::cout << "Torch not create" << std::endl;
	return false;
}

bool Garden::CreatNewSunFlower(float radius, bool rigidBody, int life, int line)
{
	sf::Vector2i sizeWindow = GameManager::Get()->GetWindowSize();
	for (int i = STARTAREACREATPLANT; i < ENDAREACREATSAW; i += BETEWEENPLANT)
	{
		if (EUtils::IsZoneEmptyEntity<Plant>(sf::Vector2f((float)i, (float)line), 100.f))
		{
			CreatSunFlower(radius, sf::Vector2f((float)i, (float)line), rigidBody, life);
			return true;
		}
	}
	std::cout << "Sun Flower not create" << std::endl;
	return false;
}

bool Garden::CreatNewMower(float radius, bool rigidBody, int line)
{
	sf::Vector2i sizeWindow = GameManager::Get()->GetWindowSize();
	std::vector<Mower*> allMower = MUtils::AllMowerInline(line);
	for (int i = STARTAREACREATMOWER; i < STARTAREACREATPLANT; i += BETEWEENPLANT)
	{
		if ((int)allMower.size() < 1)
		{
			CreatMower(radius, sf::Vector2f((float)i, (float)line), rigidBody);
			return true;
		}
	}
	std::cout << "Mower not create" << std::endl;
	return false;
}

bool Garden::CreatNewSaw(float radius, bool rigidBody, int life, int posX)
{
	for (int i = STARTAREACREATSAW; i < ENDAREACREATSAW; i += BETEWEENPLANT)
	{
		if (i - (BETEWEENPLANT/2) < posX && posX < i + (BETEWEENPLANT / 2))
		{ 
			if (EUtils::IsCollumEmptyEntity<Saw>((float)i))
			{
				CreatSaw(radius, sf::Vector2f((float)i, (float)LINETWO), rigidBody, life);
				return true;
			}
		}
	}
	std::cout << "Saw not create" << std::endl;
	return false;
}

bool Garden::CreatNewCristalLight(float radius, bool rigidBody, int life, int line)
{
	sf::Vector2i sizeWindow = GameManager::Get()->GetWindowSize();
	for (int i = STARTAREACREATPLANT; i < ENDAREACREATSAW; i += BETEWEENPLANT)
	{
		if (EUtils::IsZoneEmptyEntity<Plant>(sf::Vector2f((float)i, (float)line), 100.f))
		{
			CreatCristalLight(radius, sf::Vector2f((float)i, (float)line), rigidBody, life);
			return true;
		}
	}
	std::cout << "Cristal Light not create" << std::endl;
	return false;
}

bool Garden::CreatNewAimant(float radius, bool rigidBody, int life, int line)
{
	sf::Vector2i sizeWindow = GameManager::Get()->GetWindowSize();
	for (int i = STARTAREACREATPLANT; i < ENDAREACREATSAW; i += BETEWEENPLANT)
	{
		if (EUtils::IsZoneEmptyEntity<Plant>(sf::Vector2f((float)i, (float)line), 100.f))
		{
			CreatAimant(radius, sf::Vector2f((float)i, (float)line), rigidBody, life);
			return true;
		}
	}
	std::cout << "Aimant not create" << std::endl;
	return false;
}

bool Garden::CreatNewMushroom(float radius, bool rigidBody, int life, int line)
{
	sf::Vector2i sizeWindow = GameManager::Get()->GetWindowSize();
	for (int i = STARTAREACREATPLANT; i < ENDAREACREATSAW; i += BETEWEENPLANT)
	{
		if (EUtils::IsZoneEmptyEntity<Plant>(sf::Vector2f((float)i, (float)line), 100.f))
		{
			CreatMushroom(radius, sf::Vector2f((float)i, (float)line), rigidBody, life);
			return true;
		}
	}
	std::cout << "Mushroom not create" << std::endl;
	return false;
}

bool Garden::CreatNewMushroomSun(float radius, bool rigidBody, int life, int line)
{
	sf::Vector2i sizeWindow = GameManager::Get()->GetWindowSize();
	for (int i = STARTAREACREATPLANT; i < ENDAREACREATSAW; i += BETEWEENPLANT)
	{
		if (EUtils::IsZoneEmptyEntity<Plant>(sf::Vector2f((float)i, (float)line), 100.f))
		{
			CreatMushroomSun(radius, sf::Vector2f((float)i, (float)line), rigidBody, life);
			return true;
		}
	}
	std::cout << "MushroomSun not create" << std::endl;
	return false;
}

bool Garden::CreatNewTriplePeat(float radius, bool rigidBody, int life, int line)
{
	sf::Vector2i sizeWindow = GameManager::Get()->GetWindowSize();
	for (int i = STARTAREACREATPLANT; i < ENDAREACREATSAW; i += BETEWEENPLANT)
	{
		if (EUtils::IsZoneEmptyEntity<Plant>(sf::Vector2f((float)i, (float)line), 100.f))
		{
			CreatTriplePeat(radius, sf::Vector2f((float)i, (float)line), rigidBody, life);
			return true;
		}
	}
	std::cout << "TriplePeat not create" << std::endl;
	return false;
}

void Garden::IaActionPlantCreat()
{
	if (mPlantCoin < COSTPLANTMINI)
		return;

	//on peut crée la plante qui cout la moins cher 
	int line = LineUtils::LineLessEntityAndMoreEmpty(EUtils::NbEntityInLine<Plant>(LINEONE), EUtils::NbEntityInLine<Plant>(LINETWO), EUtils::NbEntityInLine<Plant>(LINETHREE), EUtils::NbEntityInLine<Zombie>(LINEONE), EUtils::NbEntityInLine<Zombie>(LINETWO), EUtils::NbEntityInLine<Zombie>(LINETHREE));
	if (line == -1)
	{/*line invalide*/line = LineUtils::RandomLine(NBLINE, LINEONE, HEIGHTLINE);}
	/*int lineEntity = LineUtils::LineLessEntity(EUtils::NbEntityInLine<Plant>(LINEONE), EUtils::NbEntityInLine<Plant>(LINETWO), EUtils::NbEntityInLine<Plant>(LINETHREE));
	int lineEmpty = LineUtils::LineMoreEmpty(EUtils::NbEntityInLine<Zombie>(LINEONE), EUtils::NbEntityInLine<Zombie>(LINETWO), EUtils::NbEntityInLine<Zombie>(LINETHREE));
	if (lineEntity == -1)
	{
		//line Entity invalide
		if (lineEmpty == -1)
		{
			//line Entity et Empty invalide
			line = LineUtils::RandomLine(NBLINE, LINEONE, HEIGHTLINE);
		}
		else
		{
			//line Empty valide
			line = lineEmpty;
		}
	}
	else if (lineEmpty == -1)
	{
		//line Entity valide
		line = lineEntity;
	}
	else
	{
		//line Entity et Empty valide
		line = lineEntity;
	}*/

	int nbPlant = EUtils::NbEntityInLine<Plant>(line);
	int nbSpecialPlant = EUtils::NbEntityInLine<Saw>(line) + (int)MUtils::AllMowerInline(line).size();
	int nbTotalPlant = nbPlant + nbSpecialPlant;
	if (nbTotalPlant >= NBTOTALPLANT)
		return;
	//la line a moins du maximun de plante


	
	if (mPlantCoin > COSTPLANTSUNFLOWER)
	{
		if (nbPlant == 0)
		{
			//si pas de plante et il y a des ennemies cree une mower
			if (!EUtils::IsLineEmptyEnemy(TYPEPLANT, line))
			{
				if(VectorIsEmpty(MUtils::AllMowerInline(line)))
				{
					IACreatMower(line);
					return;
				}
			}
		}

		std::vector<SunFlower*> allSunFlower = EUtils::AllEntityInline<SunFlower>(line);
		if (allSunFlower.size() < 3)
		{
			bool IsPlantPlace0 = false;
			bool IsPlantPlace1 = false;
			std::vector<Plant*> allPlant = EUtils::AllEntityInline<Plant>(line);
			int lenght = allPlant.size();
			for (int i = 0; i < lenght; ++i)
			{
				sf::Vector2f pos = allPlant[i]->GetPosition();
				if (pos.x == AREAPLANTX0)
				{
					IsPlantPlace0 = true;
				}
				if(pos.x == AREAPLANTX1)
				{
					IsPlantPlace1 = true;
				}
			}

			if(!IsPlantPlace0 || !IsPlantPlace1)
			{
				if (CreatNewSunFlower(ENTITYRADIUS, false, LIFEPLANT, line))
				{
					IncreasePlantCoin(-(COSTPLANTSUNFLOWER + 1));
				}
				return;
			}
		}

		//sinon creer une plante en fonction du nombre
		if (nbPlant < GenerateRandomNumber(1, 3))
		{
			if (CreatNewSunFlower(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				IncreasePlantCoin(-(COSTPLANTSUNFLOWER + 1));
			}
			return;
		}
		else if (nbPlant < GenerateRandomNumber(4, 5))
		{
			if (CreatNewPeat(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				IncreasePlantCoin(-(COSTPLANTPEAT + 1));
			}
			return;
		}
		else if (nbSpecialPlant < 5)
		{
			if (VectorIsEmpty(MUtils::AllMowerInline(line)))
			{
				if (IACreatMower(line))
				{
					return;
				}
			}
			
			if (IACreatSaw())
			{
				return;
			}
		}
		else if (nbPlant < NBPLANT)
		{
			if (CreatNewTorch(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				IncreasePlantCoin(-(COSTPLANTTORCH + 1));
			}
		}
		else if (nbSpecialPlant < NBSAW + NBMOWER)
		{
			if (VectorIsEmpty(MUtils::AllMowerInline(line)))
			{
				if (IACreatMower(line))
				{
					return;
				}
			}

			if (IACreatSaw())
			{
				return;
			}
		}
		return;
	}
	else if(nbPlant > 3)
	{
		if (nbPlant > 5)
		{
			std::vector<SunFlower*> allSunFlower = EUtils::AllEntityInline<SunFlower>(line);
			if (allSunFlower.size() > 2)
			{
				if (IACreatPeatTorch(nbPlant, line))
				{
					return;
				}
			}
			else
			{
				//si beaucoup plante et pas beaucoup de sunflower déraciner une plante
				std::vector<Plant*> allPlant = EUtils::AllEntityInline<Plant>(line);
				int lenght = allPlant.size();
				for (int i = 0; i < lenght; ++i)
				{
					sf::Vector2f pos = allPlant[i]->GetPosition();
					if (pos.x == AREAPLANTX0 || pos.x == AREAPLANTX1 || pos.x == AREAPLANTX2)
					{
						if (GetTypeConvert<SunFlower*>(allPlant[i]) == nullptr)
						{
							TryToErase(allPlant[i], STARTAREACREATPLANT, line);
							return;
						}
					}
				}
			}
		}
		
		if (IACreatPeatTorch(nbPlant, line))
		{
			return;
		}
	}
 	else if (nbPlant == 0)
	{
		if (!EUtils::IsLineEmptyEnemy(TYPEPLANT, line))
		{
			if (IACreatMower(line))
			{
				return;
			}
		}
	}
	else if (nbPlant == 1 || nbPlant == 2)
	{
		if (!EUtils::IsLineEmptyEnemy(TYPEPLANT, line))
		{
			if (CreatNewPeat(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				IncreasePlantCoin(-(COSTPLANTPEAT + 1));
				return;
			}
		}
	}
}

bool Garden::IACreatPeatTorch(int nbPlant, int line)
{
	if (mPlantCoin > COSTPLANTPEAT)
	{
		if (mPlantCoin > COSTPLANTTORCH)
		{
			if (nbPlant < GenerateRandomNumber(4, 5))
			{
				if (CreatNewPeat(ENTITYRADIUS, false, LIFEPLANT, line))
				{
					IncreasePlantCoin(-(COSTPLANTPEAT + 1));
					return true;
				}
			}
			else if (CreatNewTorch(ENTITYRADIUS, false, LIFEPLANT, line))
			{
				IncreasePlantCoin(-(COSTPLANTTORCH + 1));
				return true;
			}
		}
	}
	return false;
}

bool Garden::IACreatMower(int line)
{
	if (mPlantCoin > COSTPLANTMOWER)
	{
		std::vector<Mower*> allMower = EUtils::AllEntityInline<Mower>(line);
		int lenght = allMower.size();
		for (int i = 0; i < lenght; ++i)
		{
			if (allMower[i]->GetPosition().x == STARTAREACREATMOWER)
			{
				//si existe déja une mower
				return false;
			}
		}

		if (CreatNewMower(ENTITYRADIUS, false, line))
		{
			IncreasePlantCoin(-(COSTPLANTMOWER + 1));
			return true;
		}
	}
	return false;
}

bool Garden::IACreatSaw()
{
	if (mPlantCoin > COSTPLANTSAW)
	{
		const int lenght_saw = NBSAW + 1;
		std::vector<Saw*> allSaw = GetAllEntity<Saw>();
		int lenghtI = lenght_saw;//NBPLANT+1-1 car interval entre 2 plantes
		int lenghtJ = allSaw.size();
		float pos[lenght_saw] = //NBPLANT+1-1 car interval entre 2 plantes
		{
			7,
			5,
			3,
			4,
			1,
			0,
			6,
			8,
			2,
			9
		};
		for (int i = 0; i < lenghtI; ++i)
		{
			float posX = ((float)pos[i] * HEIGHTLINE) + STARTAREACREATSAW;
			if (EUtils::IsCollumEmptyEntity<Saw>(posX))
			{
				if (CreatNewSaw(ENTITYRADIUS, false, LIFESAW, posX))
				{
					IncreasePlantCoin(-(COSTPLANTSAW + 1));
					return true;
				}
			}
		}
		return false;
	}
	return false;
}

void Garden::IaActionZombie()
{
	mTimeZombieCreatProgress -= GetDeltaTime();
	if (mTimeZombieCreatProgress < 0.f)
	{
		mNbCreationZombie++;
		if (mNbCreationZombie > mDifficulty * 50)
		{
			mDifficulty++;
			mNbCreationZombie = 0;
			mTimeZombieCreatProgress = 40.f + (float)mDifficulty * 5.f;
			return;
		}

		int nbLine = NBLINE;
		int nbLineEmpty = 0;
		for (int i = LINEONE; i < LINETHREE + 1; i+=HEIGHTLINE)
		{
			if (EUtils::IsLineEmptyEntity<Plant>(i))
			{
				nbLineEmpty++;
			}
		}

		switch (nbLineEmpty)
		{
		case 0:
			CreatZombieInLineWithNbZombie(nbLine, LINEONE, HEIGHTLINE);
			SetTimeCreatWithDifficulty(mDifficulty);
			break;
		case 1:
			CreatZombieInLineWithNbZombie(nbLine, LINEONE, HEIGHTLINE);
			SetTimeCreatWithDifficulty(mDifficulty);
			break;
		case 2:
			//if(EUtils::IsLineEmptyEntity<Plant>(LINETWO))
			//{
			if (GenerateRandomNumber(0, 1) == 0)
			{
				CreatZombieInLineWithNbZombie(nbLine - 2, LINETHREE, 0);
				SetTimeCreatWithDifficulty(mDifficulty - 1);
			}
			else
			{
				CreatZombieInLineWithNbZombie(nbLine - 2, LINEONE, HEIGHTLINE);
				SetTimeCreatWithDifficulty(mDifficulty - 1);
			}
			//}
			//else
			//{
				//CreatZombieInLineWithNbZombie(nbLine, LINEONE, HEIGHTLINE);
				//SetTimeCreatWithDifficulty(mDifficulty + 2);
			//}
			break;
		case 3:
			CreatZombieInLineWithNbZombie(nbLine, LINEONE, HEIGHTLINE);
			SetTimeCreatWithDifficulty(mDifficulty - 1);
		}
		mTimeZombieCreatProgress += mTimeZombieCreat;
	}
}

void Garden::CreatZombieInLineWithNbZombie(int nbLine, int firstLine, int betweenLine)
{
	int line = LineUtils::RandomLine(nbLine, firstLine, betweenLine);
	std::vector<Mower*> allMowerActivateByZombie = MUtils::AllMowerStart(line, 100.f);
	if (allMowerActivateByZombie.size() > 0)
	{
		return;
	}
	
	if (EUtils::IsLineEmptyEnemy(TYPEZOMBIE, line))
	{
		if (EUtils::IsLineEmptyEntity<Shot>(line))
		{
			//line vide de shot
			CreatZombieInLineWithNbPlant(line, 0.f);
			CreatZombieInLineWithNbPlant(line, 3.f);
		}
		else
		{
			//line avec des shots
			//donc attendre
			int linenew = line;
			while (line == linenew)
			{
				linenew = LineUtils::RandomLine(nbLine, firstLine, betweenLine);
			}
			CreatZombieInLineWithNbPlant(line, 0.f);
		}
	}
	else
	{
		CreatZombieInLineWithNbPlant(line, 0.f);
	}
}

void Garden::CreatZombieInLineWithNbPlant(int line, float decalX)
{
	int nbPlant = EUtils::NbEntityInLine<Plant>(line);
	int nbSpecialPlant = EUtils::NbEntityInLine<Saw>(line) + (int)MUtils::AllMowerInline(line).size();
	int nbTotalPlant = nbPlant + nbSpecialPlant;
	if (nbTotalPlant > 14)
	{
		//10 plante
		CreatZombieCone(ENTITYRADIUS * 1.5f, sf::Vector2f(COLLUMZOMBIE + decalX, line), true, LIFEZOMBIE * 10, SPEEDZOMBIE / 2);
		if (EUtils::AllEntityTag(TYPESUN).size() > 6)
		{
			CreatZombieRa(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX + 5, line), true, LIFEZOMBIE, SPEEDZOMBIE);
		}
	}
	if (nbTotalPlant > 9)
	{
		//9 plante
		if (nbTotalPlant > 11)
		{
			CreatZombie(ENTITYRADIUS * 1.5f, sf::Vector2f(COLLUMZOMBIE + decalX, line), true, LIFEZOMBIE * 20, SPEEDZOMBIE);
			CreatZombieSport(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 5 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			int ran = GenerateRandomNumber(0, 5);
			if (ran == 0 || ran == 1)
			{
				CreatZombieCone(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 10 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
			else
			{
				CreatZombieShot(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 20 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
				CreatZombieSport(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 15 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}

			if (EUtils::AllEntityTag(TYPESUN).size() > 6)
			{
				CreatZombieRa(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX + 20, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
		}
		else
		{
			CreatZombie(ENTITYRADIUS * 1.5f, sf::Vector2f(COLLUMZOMBIE + decalX, line), true, LIFEZOMBIE * 20, SPEEDZOMBIE);
		}
	}
	else if (nbTotalPlant > 6)
	{
		//entre 7 plante et 8 plante
		if (EUtils::NbEntityInLine<Zombie>(line) > 15)
		{
			CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			CreatZombieCone(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 5 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			int ran = GenerateRandomNumber(0, 5);
			if (ran == 0 || ran == 1)
			{
				CreatZombieCone(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 10 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
			else
			{
				CreatZombieShot(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 10 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
			int ran1 = GenerateRandomNumber(0, 5);
			if (ran1 == 0 || ran1 == 1)
			{
				CreatZombieSport(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 15 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
				CreatZombieSport(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 20 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
			else
			{
				CreatZombieCone(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 15 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
				CreatZombieCone(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 20 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
			if (EUtils::AllEntityTag(TYPESUN).size() > 6)
			{
				CreatZombieRa(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX + 25, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
		}
		else
		{
			CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 5 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 10 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			int ran = GenerateRandomNumber(0, 5);
			if (ran == 0 || ran == 1)
			{
				CreatZombieCone(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 15 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
			else if(ran == 2)
			{
				CreatZombieShot(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 15 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}

			if (EUtils::AllEntityTag(TYPESUN).size() > 6)
			{
				CreatZombieRa(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX + 20, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
		}
	}
	else if (nbTotalPlant > 3)
	{
		//entre 4 plante et 6 plante
		if (EUtils::NbEntityInLine<Zombie>(line) > 20)
		{
			CreatZombieSport(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			if (GenerateRandomNumber(0, 5) == 0)
			{
				CreatZombieCone(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 5 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
			else if (EUtils::AllEntityTag(TYPESUN).size() > 6)
			{
				CreatZombieRa(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX + 10, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
			if (mDifficulty > CREATEFAST)
			{
				CreatZombieCone(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 15 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
		}
		else
		{
			CreatZombieCone(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			if (GenerateRandomNumber(0, 5) == 0)
			{
				CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 5 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
		}
	}
	else if (nbTotalPlant > 0)
	{
		//entre 1 plante et 3 plante
		if (EUtils::NbEntityInLine<Zombie>(line) > 25)
		{
			CreatZombieSport(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			if (GenerateRandomNumber(0, 5) == 0)
			{
				CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + 5 + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
			else if (EUtils::AllEntityTag(TYPESUN).size() > 6)
			{
				CreatZombieRa(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX + 10, line), true, LIFEZOMBIE, SPEEDZOMBIE);
			}
		}
		else
		{
			CreatZombie(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
		}
	}
	else
	{
		// 0 plante
		if (EUtils::NbEntityInLine<Zombie>(line) > 20)
		{
			CreatZombieSport(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE * 2);
			CreatZombieSport(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE * 2);
		}
		else 
		{
			CreatZombieSport(ENTITYRADIUS, sf::Vector2f(COLLUMZOMBIE + decalX, line), true, LIFEZOMBIE, SPEEDZOMBIE);
		}
	}
}

void Garden::CreatShot(float radius, sf::Color color, sf::Vector2f pos, bool rigidBody, int life, int type, float verticalDirection)
{
	Shot* shot = CreateEntity<Shot>(radius, color);
	shot->SetPosition(pos.x, pos.y + verticalDirection);
	shot->SetRigidBody(rigidBody);
	shot->SetLife(life);
	shot->SetTag(type);
	shot->SetDirectionShot(sf::Vector2f(pos.x, pos.y + verticalDirection * 2));
}

void Garden::CreatSun(float radius, sf::Color color, sf::Vector2f pos, bool rigidBody, int type)
{
	Sun* sun = CreateEntity<Sun>(radius, color);
	sun->SetPosition(pos.x, pos.y);
	sun->SetRigidBody(rigidBody);
	sun->SetTag(type);
	sun->SetFallSun();
}

void Garden::CreatSun(float radius, sf::Color color, sf::Vector2f pos, bool rigidBody, int type, sf::Vector2f nextPos, float speed)
{
	Sun* sun = CreateEntity<Sun>(radius, color);
	sun->SetPosition(pos.x, pos.y);
	sun->SetRigidBody(rigidBody);
	sun->SetTag(type);
	sun->GoToPosition(nextPos.x, nextPos.y, speed);
}

void Garden::CreatZombie(float radius, sf::Vector2f pos, bool rigidBody, int life, float speed)
{
	Zombie* zombie = CreateEntity<Zombie>(radius, ChooseColor(RED));
	zombie->SetPosition(pos.x, pos.y);
	zombie->SetRigidBody(rigidBody);
	zombie->SetLife(life);
	zombie->Init(0, speed, 0.f, 0.f, 0.f, 0.f, WALKINGUSE, StateManager::State::Walking);
	zombie->SetAllColor(ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(RED), ChooseColor(YELLOW));
}

void Garden::CreatZombieCone(float radius, sf::Vector2f pos, bool rigidBody, int life, float speed)
{
	Zombie* zombie = CreateEntity<Zombie>(radius, ChooseColor(MAGENTA));
	zombie->SetPosition(pos.x, pos.y);
	zombie->SetRigidBody(rigidBody);
	zombie->SetLife(life * 5);
	zombie->Init(0, speed / 2, 0.f, 0.f, 0.f, 0.f, WALKINGUSE, StateManager::State::Walking);
	zombie->SetAllColor(ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(MAGENTA), ChooseColor(YELLOW));
}

void Garden::CreatZombieSport(float radius, sf::Vector2f pos, bool rigidBody, int life, float speed)
{
	Zombie* zombie = CreateEntity<Zombie>(radius, ChooseColor(WHITE));
	zombie->SetPosition(pos.x, pos.y);
	zombie->SetRigidBody(rigidBody);
	zombie->SetLife(life / 4.f);
	zombie->Init(0, speed * 4.f, 0.f, 0.f, 0.f, 0.f, WALKINGUSE, StateManager::State::Walking);
	zombie->SetAllColor(ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(YELLOW));
}

void Garden::CreatZombieRa(float radius, sf::Vector2f pos, bool rigidBody, int life, float speed)
{
	ZombieRa* zombieRa = CreateEntity<ZombieRa>(radius, ChooseColor(BLUE));
	zombieRa->SetPosition(pos.x, pos.y);
	zombieRa->SetRigidBody(rigidBody);
	zombieRa->SetLife(life);
	zombieRa->Init(0, speed, 0.f, 0.f, 0.f, 0.f, WALKINGUSE, StateManager::State::Walking);
	zombieRa->SetAllColor(ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(WHITE), ChooseColor(BLUE), ChooseColor(YELLOW));
}

void Garden::CreatZombieShot(float radius, sf::Vector2f pos, bool rigidBody, int life, float speed)
{
	ZombieShot* zombieShot = CreateEntity<ZombieShot>(radius, ChooseColor(GREEN));
	zombieShot->SetPosition(pos.x, pos.y);
	zombieShot->SetRigidBody(rigidBody);
	zombieShot->SetLife(life);
	zombieShot->Init(1, speed / 2.f, 2.f, 1.f, 1.f, 1.f, SHOOTINGWALKINGUSE, StateManager::State::Walking);
	zombieShot->SetAllColor(ChooseColor(GREEN), ChooseColor(GREEN), ChooseColor(RED), ChooseColor(YELLOW), ChooseColor(CYAN), ChooseColor(GREEN), ChooseColor(YELLOW));
}

void Garden::CreatPeat(float radius, sf::Vector2f pos, bool rigidBody, int life)
{
	Peat* peat = CreateEntity<Peat>(radius, ChooseColor(DARK_GREEN));
	peat->SetPosition(pos.x, pos.y);
	peat->SetRigidBody(rigidBody);
	peat->SetLife(life * 100);
	peat->Init(3, 0.f, 3.f, 1.f, 1.f, 0.f, SHOOTINGUSE, StateManager::State::Full);
	peat->SetAllColor(ChooseColor(DARK_GREEN), ChooseColor(DARK_GREEN), ChooseColor(RED), ChooseColor(YELLOW), ChooseColor(CYAN), ChooseColor(WHITE), ChooseColor(WHITE));
}

void Garden::CreatTorch(float radius, sf::Vector2f pos, bool rigidBody, int life)
{
	Torch* torch = CreateEntity<Torch>(radius, ChooseColor(RED));
	torch->SetPosition(pos.x, pos.y);
	torch->SetRigidBody(rigidBody);
	torch->SetLife(life * 50);
	torch->Init(1, 0.f, 0.75f, 0.25f, 0.12f, 0.f, SHOOTINGUSE, StateManager::State::Full);
	torch->SetAllColor(ChooseColor(RED), ChooseColor(RED), ChooseColor(WHITE), ChooseColor(YELLOW), ChooseColor(CYAN), ChooseColor(WHITE), ChooseColor(WHITE));
}

void Garden::CreatSunFlower(float radius, sf::Vector2f pos, bool rigidBody, int life)
{
	SunFlower* sunFlower = CreateEntity<SunFlower>(radius, ChooseColor(YELLOW));
	sunFlower->SetPosition(pos.x, pos.y);
	sunFlower->SetRigidBody(rigidBody);
	sunFlower->SetLife(life * 50);
	sunFlower->Init(2, 0.f, 5.f, 1.f, 2.f, 0.f, SHOOTINGUSE, StateManager::State::Empty);
	sunFlower->SetAllColor(ChooseColor(YELLOW), ChooseColor(YELLOW), ChooseColor(RED), ChooseColor(WHITE), ChooseColor(CYAN), ChooseColor(WHITE), ChooseColor(WHITE));
}

void Garden::CreatMower(float radius, sf::Vector2f pos, bool rigidBody)
{
	Mower* mower = CreateEntity<Mower>(radius, ChooseColor(MAGENTA));
	mower->SetPosition(pos.x, pos.y);
	mower->SetRigidBody(rigidBody);
}

void Garden::CreatSaw(float radius, sf::Vector2f pos, bool rigidBody, int life)
{
	Saw* saw = CreateEntity<Saw>(radius, ChooseColor(WHITE));
	saw->SetPosition(pos.x, pos.y);
	saw->SetRigidBody(rigidBody);
	saw->SetLife(life * 50);
}

void Garden::CreatCristalLight(float radius, sf::Vector2f pos, bool rigidBody, int life)
{
	CristalLight* cristalLight = CreateEntity<CristalLight>(radius, ChooseColor(YELLOW));
	cristalLight->SetPosition(pos.x, pos.y);
	cristalLight->SetRigidBody(rigidBody);
	cristalLight->SetLife(life * 50);
	cristalLight->Init(1, 0.f, 1.f, 1.f, 1.f, 0.f, SHOOTINGUSE, StateManager::State::Full);
	cristalLight->SetAllColor(ChooseColor(YELLOW), ChooseColor(YELLOW), ChooseColor(RED), ChooseColor(YELLOW), ChooseColor(CYAN), ChooseColor(WHITE), ChooseColor(WHITE));
}

void Garden::CreatAimant(float radius, sf::Vector2f pos, bool rigidBody, int life)
{
	Aimant* aimant = CreateEntity<Aimant>(radius, ChooseColor(GREY));
	aimant->SetPosition(pos.x, pos.y);
	aimant->SetRigidBody(rigidBody);
	aimant->SetLife(life * 50);
	aimant->Init(10, 0.f, 0.5f, 0.5f, 0.5f, 0.f, SHOOTINGUSE, StateManager::State::Full);
	aimant->SetAllColor(ChooseColor(GREY), ChooseColor(GREY), ChooseColor(RED), ChooseColor(YELLOW), ChooseColor(CYAN), ChooseColor(WHITE), ChooseColor(WHITE));
}

void Garden::CreatMushroom(float radius, sf::Vector2f pos, bool rigidBody, int life)
{
	Mushroom* mushroom = CreateEntity<Mushroom>(radius, ChooseColor(GREY));
	mushroom->SetPosition(pos.x, pos.y);
	mushroom->SetRigidBody(rigidBody);
	mushroom->SetLife(life * 5);
	mushroom->Init(1, 0.f, 0.5f, 1.f, 1.f, 0.f, SHOOTINGUSE, StateManager::State::Full);
	mushroom->SetAllColor(ChooseColor(PURPLE), ChooseColor(YELLOW), ChooseColor(RED), ChooseColor(YELLOW), ChooseColor(CYAN), ChooseColor(WHITE), ChooseColor(WHITE));
}

void Garden::CreatMushroomSun(float radius, sf::Vector2f pos, bool rigidBody, int life)
{
	MushroomSun* mushroomSun = CreateEntity<MushroomSun>(radius, ChooseColor(ORANGE));
	mushroomSun->SetPosition(pos.x, pos.y);
	mushroomSun->SetRigidBody(rigidBody);
	mushroomSun->SetLife(life * 100);
	mushroomSun->Init(1, 0.f, 0.5f, 1.f, 1.f, 0.f, SHOOTINGUSE, StateManager::State::Full);
	mushroomSun->SetAllColor(ChooseColor(ORANGE), ChooseColor(ORANGE), ChooseColor(RED), ChooseColor(YELLOW), ChooseColor(CYAN), ChooseColor(WHITE), ChooseColor(WHITE));
}

void Garden::CreatTriplePeat(float radius, sf::Vector2f pos, bool rigidBody, int life)
{
	TriplePeat* triplePeat = CreateEntity<TriplePeat>(radius, ChooseColor(ORANGE));
	triplePeat->SetPosition(pos.x, pos.y);
	triplePeat->SetRigidBody(rigidBody);
	triplePeat->SetLife(life * 100);
	triplePeat->Init(1, 0.f, 0.5f, 1.f, 1.f, 0.f, SHOOTINGUSE, StateManager::State::Full);
	triplePeat->SetAllColor(ChooseColor(DARK_GREEN), ChooseColor(YELLOW), ChooseColor(RED), ChooseColor(YELLOW), ChooseColor(CYAN), ChooseColor(WHITE), ChooseColor(WHITE));
}

void Garden::SetTimeCreat(float time)
{
	mTimeZombieCreat = time;
}

void Garden::SetTimeCreatWithDifficulty(int difficulty)
{
	if (difficulty < CREATELOW)
	{
		mTimeZombieCreat = TIMECREATEMICRO;
	}
	else if (CREATEMICRO > difficulty && difficulty < CREATENORMAL)
	{
		mTimeZombieCreat = TIMECREATELOW;
	}
	else if (CREATELOW > difficulty && difficulty < CREATEFAST)
	{
		mTimeZombieCreat = TIMECREATENORMAL;
	}
	else if (CREATENORMAL > difficulty && difficulty < CREATEAPPOCALYPSE)
	{
		mTimeZombieCreat = TIMECREATEFAST;
	}
	else if (CREATEFAST > difficulty && difficulty < CREATEINFINITY)
	{
		mTimeZombieCreat = TIMECREATEAPPOCALYPSE;
	}
	else if (CREATEAPPOCALYPSE > difficulty && difficulty < CREATENOSTOP)
	{
		mTimeZombieCreat = TIMECREATEINFINITY;
	}
	else if (CREATEINFINITY > difficulty)
	{
		mTimeZombieCreat = TIMECREATENOSTOP;
	}
}

float Garden::GetTimeCreat()
{
	return mTimeZombieCreat;
}

bool Garden::GetIaZombie()
{
	return mIaZombie;
}

bool Garden::GetIaPlant()
{
	return mIaPlant;
}

bool Garden::GetIaPlantCreat()
{
	return mIaPlantCreat;
}

void Garden::SetMousePosition(sf::Vector2f mousePos)
{
	mMousePos = mousePos;
}

sf::Vector2f Garden::GetMousePosition()
{
	return mMousePos;
}

void Garden::SetModeCreator(int modeCreator)
{
	mModeCreator = modeCreator;
}

int Garden::GetModeCreator()
{
	return mModeCreator;
}

void Garden::SetCheat(bool cheat)
{
	mCheat = cheat;
}

bool Garden::GetCheat()
{
	return mCheat;
}

void Garden::IncreaseZombiePass()
{
	mZombiePass++;
}

int Garden::GetZombiePass()
{
	return mZombiePass;
}

void Garden::IncreaseZombieDestroy()
{
	mZombieDestroy++;
}

int Garden::GetZombieDestroy()
{
	return mZombieDestroy;
}

void Garden::IncreasePlantEated()
{
	mPlantEated++;
}

int Garden::GetPlantEated()
{
	return mPlantEated;
}

void Garden::IncreasePlantCoin(int more)
{
	mPlantCoin += more;
}

int Garden::GetPlantCoin()
{
	return mPlantCoin;
}

void Garden::IncreaseZombieCoin(int more)
{
	mZombieCoin += more;
}

int Garden::GetZombieCoin()
{
	return mZombieCoin;
}
