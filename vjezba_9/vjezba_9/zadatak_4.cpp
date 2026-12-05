#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <exception>

class Enemy {
protected:
	std::string name;
public:
	Enemy(const std::string& n) : name(n)
	{
	}
	virtual ~Enemy()
	{
	}
	virtual void update() = 0;

	const std::string& get_name() const
	{
		return name;
	}
};
class Goblin : public Enemy {
public:
	Goblin() : Enemy("Goblin")
	{
	}
	~Goblin()
	{
		std::cout << "~Goblin" << std::endl;
	}
	void update() override
	{
		std::cout << "Goblin trci" << std::endl;
	}
};
class Bat : public Enemy {
public:
	Bat() : Enemy("Bat")
	{
	}
	~Bat()
	{
		std::cout << "~Bat" << std::endl;
	}
	void update() override
	{
		std::cout << "Bat leti" << std::endl;
	}
	void fly()
	{
		std::cout << "Bat leti" << std::endl;
	}
};

std::unique_ptr<Enemy> spawn(const std::string& type)
{
	if (type == "goblin")
		return std::make_unique<Goblin>();
	if (type == "bat")
		return std::make_unique<Bat>();
	throw std::invalid_argument("nepoznat neprijatelj: " + type);
}

int main()
{
	std::vector<std::unique_ptr<Enemy>> enemies;

	enemies.push_back(spawn("goblin"));
	enemies.push_back(spawn("bat"));

	auto boss = spawn("goblin");

	std::unique_ptr<Enemy> target = std::move(boss);

	enemies.push_back(std::move(target));

	std::cout << "boss: " << enemies.back()->get_name() << std::endl;

	for (const auto& e : enemies)
	{
		e->update();
	}

	std::cout << "meta: " << enemies.back()->get_name() << std::endl;

	try {
		enemies.push_back(spawn("dragon"));
	}
	catch (const std::invalid_argument& e)
	{
		std::cout << "nepoznat tip: " << e.what() << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << "nesto nije u redu" << std::endl;
	}
	return 0;
}