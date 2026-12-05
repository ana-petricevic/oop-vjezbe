#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Enemy {
protected:
	std::string name;
	int health;
public:
	Enemy(std::string n, int h) : name(n), health(h)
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
		std::cout << name << " (" << health << ") " << std::endl;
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
			std::cout << "Bat izbjegne udarac" << std::endl;
		else
			Enemy::take_damage(d);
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

std::unique_ptr<Enemy> spawn(const std::string& type)
{
	if (type == "goblin")
		return std::make_unique<Goblin>();
	if (type == "bat")
		return std::make_unique<Bat>();
	if (type == "ghost")
		return std::make_unique<Ghost>();
	throw std::invalid_argument("nepoznat neprijatelj: " + type);
}
class Level
{
private:
	std::vector<std::unique_ptr<Enemy>> enemies;
public:
	Level() = default;
	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;

	void add(std::unique_ptr<Enemy> enemy)
	{
		enemies.push_back(std::move(enemy));
	}
	int size() const
	{
		return static_cast<int>(enemies.size());
	}
	void explode(int d)
	{
		for (auto& enemy : enemies)
		{
			enemy->take_damage(d);
		}
		for (auto it = enemies.begin(); it != enemies.end(); )
		{
			if ((*it)->is_dead())
			{
				it = enemies.erase(it);
			}
			else
				++it;
		}
	}
	void print() const
	{
		for (const auto& enemy : enemies)
		{
			enemy->print();
		}
	}
};

int main()
{
	Level level;
	level.add(spawn("goblin"));
	level.add(spawn("bat"));

	auto ghost = spawn("ghost");
	level.add(std::move(ghost));

	level.print();

	std::cout << "--- bomba 12" << std::endl;

	level.explode(12);
	level.print();

	std::cout << "--- bomba 12" << std::endl;

	level.explode(12);
	level.print();

	try
	{
		level.add(spawn("dragon"));
	}
	catch (const std::invalid_argument& e)
	{
		std::cout << e.what() << std::endl;
	}

	std::cout << "---kraj" << std::endl;

	return 0;
}