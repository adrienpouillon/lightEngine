#include "Scene.h"

#include "GameManager.h"

int Scene::GetWindowWidth() const
{
	return mpGameManager->mWindowWidth;
}

int Scene::GetWindowHeight() const
{
	return mpGameManager->mWindowHeight;
}

float Scene::GetDeltaTime() const
{
	return mpGameManager->mDeltaTime;
}

int Scene::GenerateRandomNumber(int min, int max)
{
	int range = max - min + 1;
	int value = rand() % range + min;
	return value;
}

sf::Vector2f Scene::MoreLess(sf::Vector2f min, sf::Vector2f max)
{
	return sf::Vector2f(GenerateRandomNumber(min.x, max.x), GenerateRandomNumber(min.y, max.y));
}

sf::Color Scene::ChooseColor(int index)
{
	switch (index)
	{
	case WHITE:
		return sf::Color(255, 255, 255);
		break;
	case YELLOW:
		return sf::Color(255, 255, 0);
		break;
	case ORANGE:
		return sf::Color(255, 192, 0);
		break;
	case RED:
		return sf::Color(255, 0, 0);
		break;
	case DARK_RED:
		return sf::Color(160, 0, 0);
		break;
	case GREEN:
		return sf::Color(0, 255, 0);
		break;
	case DARK_GREEN:
		return sf::Color(0, 128, 0);
		break;
	case CYAN:
		return sf::Color(0, 255, 255);
		break;
	case BLUE:
		return sf::Color(0, 0, 255);
		break;
	case MAGENTA:
		return sf::Color(255, 0, 255);
		break;
	case PURPLE:
		return sf::Color(192, 0, 255);
		break;
	case PINK:
		return sf::Color(255, 128, 255);
		break;
	case BRUN:
		return sf::Color(128, 64, 0);
		break;
	case GREY:
		return sf::Color(160, 160, 160);
		break;
	case DARK_GREY:
		return sf::Color(96, 96, 96);
		break;
	case BLACK:
		return sf::Color(0, 0, 0);
		break;
	}
	return sf::Color::White;
}
