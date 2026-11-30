#include <iostream>
#include <string>
#include <vector>

class Enemy
{
protected:
	std::string name;
	int health;
public:
	Enemy(std::string n, int h)
		: name(n), health(h)
	{
	}
	virtual void take_damage(int d)
	{
		health -= d;
		if (health < 0)
			health = 0;
	}
	bool is_dead() const
	{
		return health <= 0;
	}
	void print() const
	{
		std::cout << name << " " << health << std::endl;
	}
	virtual ~Enemy()
	{
		std::cout << name << " nestaje" << std::endl;
	}
};
class Goblin : public Enemy
{
public:
	Goblin() : Enemy("Goblin", 20)
	{
	}
};
class Bat : public Enemy
{
private:
	int hits = 0;
public:
	Bat() : Enemy("Bat", 15)
	{
	}
	void take_damage(int d) override
	{
		++hits;
		if (hits % 2 == 1)
		{
			std::cout << "Bat izbjegne udarac" << std::endl;
		}
		else
		{
			Enemy::take_damage(d);
		}
	}
};
class Ghost : public Enemy
{
public:
	Ghost() : Enemy("Ghost", 30)
	{
	}
	void take_damage(int d) override
	{
		Enemy::take_damage(d / 2);
	}
};
class Level
{
private:
	std::vector<Enemy*> enemies;
public:
	Level() = default;

	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;

	void add(Enemy* enemy)
	{
		enemies.push_back(enemy);
	}
	int size()
	{
		return static_cast<int>(enemies.size());
	}
	void explode(int d)
	{
		for (Enemy* enemy : enemies)
			enemy->take_damage(d);
	}
	void print() const
	{
		for (Enemy* enemy : enemies)
			enemy->print();
	}
	void remove_dead()
	{
		for (auto it = enemies.begin(); it != enemies.end(); )
		{
			if ((*it)->is_dead())
			{
				delete* it;
				it = enemies.erase(it);
			}
			else
			{
				++it;
			}
		}
	}
	~Level()
	{
		for (Enemy* enemy : enemies)
		{
			delete enemy;
		}
	}
};
int main()
{
	Level cave;

	cave.add(new Goblin);
	cave.add(new Bat);
	cave.add(new Ghost);
	cave.add(new Goblin);

	std::cout << cave.size() << std::endl;

	cave.explode(10);
	cave.print();

	std::cout << "---" << std::endl;

	cave.explode(10);
	cave.print();

	cave.remove_dead();

	std::cout << "---" << std::endl;

	std::cout << cave.size() << std::endl;

	std::cout << "---kraj---" << std::endl;

	return 0;
}