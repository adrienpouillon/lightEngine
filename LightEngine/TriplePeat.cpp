#include "TriplePeat.h"
#include "Garden.h"
#include "Zombie.h"
#include "Shot.h"

void TriplePeat::OnInitialize()
{
	Plant::OnInitialize();
	SetTag(TYPEPLANTPEAT);
}

void TriplePeat::OnCollision(Entity* other)
{
	if (other->GetTag() <= TYPEZOMBIE)
	{
		LifeLessLess();
	}
	SetIsCollide(true);
}

void TriplePeat::OnUpdate()
{
	Plant::OnUpdate();
}

void TriplePeat::IaAction()
{
	if (GetCanShoot() || GetCanReload())
	{
		bool noPlantUp = EUtils::IsEmptyEntityInLineUp<Plant>(this);
		bool noPlantDown = EUtils::IsEmptyEntityInLineDown<Plant>(this);
		if (EUtils::IsAlongLine(this) == false) {/*il y a un enemie*/
			if (noPlantUp) {/*il y a un enemie sur notre ligne mais pas de plante au dessus*/
				if (noPlantDown) {/*il y a un enemie sur notre ligne mais pas de plante au dessus et au dessous*/
					if (!EUtils::IsAreaEmpty(this, GetRadius() * 5)) {/*il y a un enemie proche sur notre ligne mais pas de plante au dessus et au dessous*/
						if (!EUtils::IsAreaEmptyUp(this, GetRadius() * 5)) {/*il y a un enemie proche sur la ligne du dessus mais pas de plante au dessus*/
							if (!EUtils::IsAreaEmptyDown(this, GetRadius() * 5))
							{
								/*il y a un enemie proche notre ligne et sur la ligne du dessus et dessous mais pas de plante au dessus et dessous*/
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION14); }
								else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
							}
							else
							{
								/*il y a un enemie proche notre ligne et sur la ligne du dessus mais pas de plante au dessus et dessous*/
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION5); }
								else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
							}
						} else {
							/*il y a un enemie proche sur notre ligne*/
							if (!EUtils::IsAreaEmptyDown(this, GetRadius() * 5))
							{
								/*il y a un enemie proche notre ligne et sur la ligne du dessous mais pas de plante au dessus et dessous*/
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION7); }
								else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
							}
							else
							{
								/*il y a un enemie proche sur notre ligne mais pas de plante au dessus et au dessous*/
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION12); }
								else if (GetCanReload()) {/*si peut super charger*/Reload(); }
							}
						}
					} else if (!EUtils::IsAreaEmptyUp(this, GetRadius() * 5)) {/*il y a un enemie proche sur la ligne du dessus mais pas de plante au dessus*/
						if (!EUtils::IsAreaEmptyDown(this, GetRadius() * 5))
						{
							/*il y a un enemie proche sur la ligne du dessus et dessous mais pas de plante au dessus et au dessous*/
							if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION6); }
							else if (GetCanReload()) {/*on peut recharger*/SuperReload(); }
						}
						else
						{
							/*il y a un enemie proche sur la ligne du dessus mais pas de plante au dessus*/
							if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION11); }
							else if (GetCanReload()) {/*si peut super charger*/Reload(); }
						}
					} else if (!EUtils::IsAreaEmptyDown(this, GetRadius() * 5)) {
						/*il y a un enemie proche sur la ligne du dessous mais pas de plante au dessous*/
						if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION13); }
						else if (GetCanReload()) {/*si peut super charger*/Reload(); }
					} else {
						/*il y a un enemie pas proche sur notre ligne et celle du dessus et celle du dessous mais pas de plante au dessus ou au dessous*/
						if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION1); }
						else if (GetCanReload()) {/*si peut super charger*/Reload(); }
					}
				} else {/*il y a un enemie sur notre ligne mais pas de plante au dessus*/
					if (!EUtils::IsAreaEmpty(this, GetRadius() * 5)) { /*si enemie proche sur notre ligne*/
						if (!EUtils::IsAreaEmptyUp(this, GetRadius() * 5))
						{
							/*si enemie proche sur notre ligne et celle du dessus*/
							if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION5); }
							else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
						}
						else
						{
							/*si enemie proche sur notre ligne*/
							if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION9); }
							else if (GetCanReload()) {/*si peut super charger*/Reload(); }
						}
					}
					else
					{
						/*si enemie pas proche sur notre ligne*/
						if (!EUtils::IsAreaEmptyUp(this, GetRadius() * 5))
						{
							/*si enemie proche sur la ligne du dessus*/
							if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION11); }
							else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
						}
						else
						{
							/*si enemie pas proche sur notre ligne*/
							if (!EUtils::IsAreaEmptyDown(this, GetRadius() * 5))
							{
								/*si enemie proche sur la ligne du dessus*/
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION10); }
								else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
							}
							else
							{
								/*si enemie pas proche sur la ligne du dessus*/
								if (!EUtils::IsAlongLineUp(this))
								{
									if (!EUtils::IsAlongLineDown(this))
									{
										/*si enemie sur la ligne du dessus et dessous*/
										if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION1); }
										else if (GetCanReload()) {/*on peut recharger*/SuperReload(); }
									}
									else
									{
										/*si enemie sur la ligne du dessus*/
										if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION2); }
										else if (GetCanReload()) {/*on peut recharger*/SuperReload(); }
									}
								}
								else
								{
									if (!EUtils::IsAlongLineDown(this))
									{
										/*si enemie sur la ligne du dessous*/
										if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION4); }
										else if (GetCanReload()) {/*on peut recharger*/Reload(); }
									}
									else
									{
										/*si pas enemie sur la ligne du dessus et dessous*/
										if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION9); }
										else if (GetCanReload()) {/*si peut super charger*/Reload(); }
									}
								}
							}
						}
					}
				}
			} else {/*il y a un enemie sur notre ligne*/
				if (noPlantDown) {/*il y a un enemie sur notre ligne mais pas de plante au dessous*/
					if (!EUtils::IsAreaEmpty(this, GetRadius() * 5)) {/*si enemie proche sur notre ligne*/
						if (!EUtils::IsAreaEmptyDown(this, GetRadius() * 5))
						{
							/*si enemie proche sur notre ligne et celle du dessous*/
							if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION7); }
							else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
						}
						else
						{
							/*si enemie proche sur notre ligne*/
							if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION9); }
							else if (GetCanReload()) {/*si peut super charger*/Reload(); }
						}
					} else {
						/*si enemie pas proche sur notre ligne*/
						if (!EUtils::IsAreaEmptyDown(this, GetRadius() * 5))
						{
							/*si enemie proche sur la ligne du dessous*/
							if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION13); }
							else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
						}
						else
						{
							if (!EUtils::IsAreaEmptyUp(this, GetRadius() * 5))
							{
								/*si enemie proche sur la ligne du dessus*/
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION8); }
								else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
							}
							else
							{
								/*si enemie pas proche sur la ligne du dessus et dessous*/
								if (!EUtils::IsAlongLineDown(this))
								{
									if (!EUtils::IsAlongLineUp(this))
									{
										/*si pas enemie sur la ligne du dessus et dessous*/
										if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION1); }
										else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
									}
									else
									{
										/*si enemie sur la ligne du dessous*/
										if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION4); }
										else if (GetCanReload()) {/*on peut recharger*/SuperReload(); }
									}
								}
								else
								{
									if (!EUtils::IsAlongLineUp(this))
									{
										/*si enemie sur la ligne du dessus*/
										if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION2); }
										else if (GetCanReload()) {/*on peut recharger*/Reload(); }
									}
									else
									{
										/*si pas enemie sur la ligne du dessus et dessous*/
										if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION9); }
										else if (GetCanReload()) {/*si peut super charger*/Reload(); }
									}
								}
							}
						}
					}
				} else {
					/*il y a un enemie sur notre ligne*/
					if (!EUtils::IsAreaEmpty(this, GetRadius() * 5)) 
					{
						/*si enemie proche*/
						if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION9); }
						else if (GetCanReload()) {/*si peut super charger*/SuperReload(); }
					}
					else
					{
						if (!EUtils::IsAlongLineUp(this))
						{
							if (!EUtils::IsAlongLineDown(this))
							{
								//si enemie sur la ligne du dessus et dessous
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION1); }
								else if (GetCanReload()) {/*si peut recharger*/Reload(); }
							}
							else
							{
								//si enemie sur la ligne du dessus
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION2); }
								else if (GetCanReload()) {/*si peut recharger*/Reload(); }
							}
						}
						else
						{
							if (!EUtils::IsAlongLineDown(this))
							{
								//si enemie sur la ligne du dessous
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION4); }
								else if (GetCanReload()) {/*si peut recharger*/Reload(); }
							}
							else
							{
								//si pas d'enemie proche
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION9); }
								else if (GetCanReload()) {/*si peut recharger*/Reload(); }
							}
						}
					}
				}
			}
		} else {//il y a personne sur notre ligne
			bool enemieUp = !EUtils::IsAlongLineUp(this);
			bool enemieDown = !EUtils::IsAlongLineDown(this);
			if (enemieUp && enemieDown) {/*il y a un enemie sur la ligne du dessus et du dessous*/
				if (noPlantUp) { /*il y a un enemie sur la ligne du dessus et du dessous mais pas de plante au dessus*/
					if (noPlantDown) { /*il y a un enemie sur la ligne du dessous mais pas de plante*/
						if (!EUtils::IsAreaEmptyUp(this, GetRadius() * 5)) { /*il y a un enemie sur la ligne du dessus proche*/
							if (!EUtils::IsAreaEmptyDown(this, GetRadius() * 5))
							{
								/*il y a un enemie proche sur la ligne du dessus et dessous*/
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION6); }
								else if (GetCanReload()) {/*on peut recharger*/SuperReload(); }
							}
							else
							{
								/*il y a un enemie proche sur la ligne du dessus*/
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION11); }
								else if (GetCanReload()) {/*on peut recharger*/Reload(); }
							}
						} else {
							/*il y a un enemie sur la ligne du dessus mais pas proche*/
							if (!EUtils::IsAreaEmptyDown(this, GetRadius() * 5))
							{
								/*il y a un enemie proche sur la ligne du dessous*/
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION13); }
								else if (GetCanReload()) {/*on peut recharger*/Reload(); }
							}
							else
							{
								/*il y a un enemie sur la ligne du dessus et dessous mais pas proche*/
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION3); }
								else if (GetCanReload()) {/*on peut recharger*/SuperReload(); }
							}
						}
					} else {/*il y a un enemie sur la ligne du dessus mais pas de plante au dessus*/
						if (!EUtils::IsAreaEmptyUp(this, GetRadius() * 5))
						{
							/*il y a un enemie sur la ligne du dessus proche*/
							if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION11); }
							else if (GetCanReload()) {/*on peut recharger*/Reload(); }
						}
						else
						{
							/*il y a un enemie sur la ligne du dessus mais pas de plante*/
							if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION8); }
							else if (GetCanReload()) {/*on peut recharger*/Reload(); }
						}
					}
				} else {/*il y a un enemie sur la ligne du dessus avec une plante*/
					if (noPlantDown) {/*il y a un enemie sur la ligne du dessous mais pas de plante*/
						if (!EUtils::IsAreaEmptyDown(this, GetRadius() * 5))
						{
							/*il y a un enemie sur la ligne du dessous proche*/
							if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION13); }
							else if (GetCanReload()) {/*on peut recharger*/Reload(); }
						}
						else
						{
							/*il y a un enemie sur la ligne du dessous mais pas proche*/
							if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION10); }
							else if (GetCanReload()) {/*on peut recharger*/Reload(); }
						}
					} else {/*il y a un enemie sur la ligne du dessous avec une plante*/
						if (!EUtils::IsAreaEmptyUp(this, GetRadius() * 5)) {/*il y a un enemie sur la ligne du dessus proche*/
							if (!EUtils::IsAreaEmptyDown(this, GetRadius() * 5))
							{
								/*il y a un enemie proche sur la ligne du dessus et du dessous */
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION6); }
								else if (GetCanReload()) {/*on peut recharger*/Reload(); }
							}
							else
							{
								/*il y a un enemie proche sur la ligne du dessus */
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION8); }
								else if (GetCanReload()) {/*on peut recharger*/Reload(); }
							}
						} else {/*il y a un enemie sur la ligne du dessus mais pas proche*/
							if (!EUtils::IsAreaEmptyDown(this, GetRadius() * 5)) 
							{
								/*il y a un enemie sur la ligne du dessous proche donc tirer sur la ligne du dessous*/
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION10); }
								else if (GetCanReload()) {/*on peut recharger*/Reload(); }
							}
							else
							{
								/*il y a un enemie sur la ligne du dessous mais pas proche donc tirer sur la ligne du dessus ou dessous*/
								if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION6); }
								else if (GetCanReload()) {/*on peut recharger*/Reload(); }
							}
						}
					}
				}
			} else if (enemieUp) {/*il y a un enemie sur la ligne du dessus*/
				if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION8); }
				else if (GetCanReload()) {/*on peut recharger*/Reload(); }
			} else if (enemieDown) {/*il y a un enemie sur la ligne du dessous*/
				if (GetCanShoot()) {/*on peut tirer*/Shoot(TAGACTION10); }
				else if (GetCanReload()) {/*on peut recharger*/Reload(); }
			}
			else if (GetCanReload()) {/*on peut super charger*/SuperReload(); }
		}
	}
}

void TriplePeat::OnShoot(int tag)
{
	Garden* garden = GetScene<Garden>();
	switch (tag)
	{
	// Up My Down
	case TAGACTION1:
		//tirer sur notre ligne et autour
		garden->InstanceShot(this, UPLINE);
		garden->InstanceShot(this, MYLINE);
		garden->InstanceShot(this, DOWNLINE);
		break;
	
	// Up My
	case TAGACTION2:
		//tirer sur notre ligne et autour sauf au dessous
		garden->InstanceShot(this, UPLINE);
		garden->InstanceShot(this, MYLINE);
		break;
	// Up Down
	case TAGACTION3:
		//tirer sur autour
		garden->InstanceShot(this, UPLINE);
		garden->InstanceShot(this, DOWNLINE);
		break;
	// My Down
	case TAGACTION4:
		//tirer sur notre ligne et autour sauf au dessus
		garden->InstanceShot(this, MYLINE);
		garden->InstanceShot(this, DOWNLINE);
		break;

	// Up My
	case TAGACTION5:
		//super tirer sur notre ligne et autour sauf au dessous
		garden->InstanceShotRoc(this, UPLINE);
		garden->InstanceShotRoc(this, MYLINE);
		AmmoLessLess();
		AmmoLessLess();
		break;
	// Up Down
	case TAGACTION6:
		//super tirer sur autour
		garden->InstanceShotRoc(this, UPLINE);
		garden->InstanceShotRoc(this, DOWNLINE);
		AmmoLessLess();
		AmmoLessLess();
		break;
	// My Down
	case TAGACTION7:
		//super tirer sur notre ligne et autour sauf au dessus
		garden->InstanceShotRoc(this, MYLINE);
		garden->InstanceShotRoc(this, DOWNLINE);
		AmmoLessLess();
		AmmoLessLess();
		break;

	// Up Up Up
	case TAGACTION8:
		//tirer 3 sur la ligne du haut
		garden->InstanceShot(this, UPLINE, GetPosition());
		garden->InstanceShot(this, UPLINE, GetPosition() - sf::Vector2f(0.f, UPLINE));
		garden->InstanceShot(this, UPLINE, GetPosition());
		break;
	// My My My
	case TAGACTION9:
		//tirer 3 sur notre ligne
		garden->InstanceShot(this, MYLINE);
		garden->InstanceShot(this, MYLINE);
		garden->InstanceShot(this, MYLINE);
		break;
	// Down Down Down
	case TAGACTION10:
		//tirer 3 sur la ligne du bas
		garden->InstanceShot(this, DOWNLINE);
		garden->InstanceShot(this, DOWNLINE);
		garden->InstanceShot(this, DOWNLINE);
		break;

	// Up Up Up  Up
	case TAGACTION11:
		//tirer 3 et super tirer 1 sur la ligne du haut
		garden->InstanceShot(this, UPLINE);
		garden->InstanceShot(this, UPLINE);
		garden->InstanceShot(this, UPLINE);

		garden->InstanceShotRoc(this, UPLINE);
		AmmoLessLess();
		AmmoLessLess();
		break;
	// My My My  My
	case TAGACTION12:
		//tirer 3 et super tirer 1 sur notre ligne
		garden->InstanceShot(this, MYLINE);
		garden->InstanceShot(this, MYLINE);
		garden->InstanceShot(this, MYLINE);

		garden->InstanceShotRoc(this, MYLINE);
		AmmoLessLess();
		AmmoLessLess();
		break;
	// Down Down Down  Down
	case TAGACTION13:
		//tirer 3 et super tirer 1 sur la ligne du bas
		garden->InstanceShot(this, DOWNLINE);
		garden->InstanceShot(this, DOWNLINE);
		garden->InstanceShot(this, DOWNLINE);

		garden->InstanceShotRoc(this, DOWNLINE);
		AmmoLessLess();
		AmmoLessLess();
		break;

	// Up My Down
	case TAGACTION14:
		//super tirer sur notre ligne et autour
		garden->InstanceShotRoc(this, UPLINE);
		garden->InstanceShotRoc(this, MYLINE);
		garden->InstanceShotRoc(this, DOWNLINE);
		AmmoLessLess();
		AmmoLessLess();
		break;
	}
}
