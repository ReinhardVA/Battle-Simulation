#pragma once
#include <Core/Vector2.h>

class Unit {
	Core::Vector2<float> position;
	Core::Vector2<float> velocity;
	int health;
	bool alive = true;
	int team; // 1 for red team, 2 for blue team
	int attackCount;
	int attackDamage;
		
public:
	
	int cellX, cellY;

	Unit(const Core::Vector2<float>& position,const Core::Vector2<float>& velocity, int health, int team, int attackCount, int attackDamage)
		: position(position), velocity(velocity), health(health), team(team), attackCount(attackCount), attackDamage(attackDamage)
	{
	}
	

	Core::Vector2<float> getPosition() const {
		return position;
	}

	void setPosition(const Core::Vector2<float>& newPosition) {
		position = newPosition;
	}

	Core::Vector2<float> getVelocity() const {
		return velocity;
	}

	void setVelocity(const Core::Vector2<float>& newVelocity) {
		velocity = newVelocity;
	}

	int getHealth() const {
		return health;
	}
	
	void setHealth(int newHealth) {
		health = newHealth;
	}
	bool isAlive() const {
		return health > 0;
	}
	int getTeam() const {
		return team;
	}

	int getAttackDamage() const {
		return attackDamage;
	}
	void death() {
		health = 0;
		velocity = Core::Vector2<float>(0.0f, 0.0f);
		//position = Core::Vector2<float>(-100.0f, -100.0f); // Move off-screen
	}
};