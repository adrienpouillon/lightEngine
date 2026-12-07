#pragma once

class GameManager;

#include <SFML/Window/Event.hpp>
#include <SFML/Graphics/Color.hpp>

#define WHITE 0
#define YELLOW WHITE + 1
#define ORANGE YELLOW + 1
#define RED ORANGE + 1
#define DARK_RED RED + 1
#define GREEN DARK_RED + 1
#define DARK_GREEN GREEN + 1
#define CYAN DARK_GREEN + 1
#define BLUE CYAN + 1
#define MAGENTA BLUE + 1
#define PURPLE MAGENTA + 1
#define PINK PURPLE + 1
#define BRUN PINK + 1
#define GREY BRUN + 1
#define DARK_GREY GREY + 1
#define BLACK DARK_GREY + 1 // 15


class Scene
{
private:
	GameManager* mpGameManager;

private:
	void SetGameManager(GameManager* pGameManager) { mpGameManager = pGameManager; }
	
protected:
	Scene() = default;

	virtual void OnInitialize() = 0;
	virtual void OnEvent(const sf::Event& event) = 0;
	virtual void OnUpdate() = 0;

public:
	template<typename T>
	T* CreateEntity(float radius, const sf::Color& color);

	float GetDeltaTime() const;

	static int GenerateRandomNumber(int min, int max);

	static sf::Vector2f MoreLess(sf::Vector2f min, sf::Vector2f max);

	sf::Color ChooseColor(int index);

	int GetWindowWidth() const;
	int GetWindowHeight() const;

	friend GameManager;
};

#include "Scene.inl"