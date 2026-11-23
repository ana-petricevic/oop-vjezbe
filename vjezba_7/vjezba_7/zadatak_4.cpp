#include <iostream>
#include <string>
#include <vector>

class Inventory
{
private:
	std::vector<std::string>predmeti;
	std::size_t kapacitet;
public:
	Inventory(std::size_t max)
		: kapacitet(max)
	{
	}
	Inventory& operator+=(const std::string& predmet)
	{
		if (predmeti.size() < kapacitet)
		{
			predmeti.push_back(predmet);
		}
		return *this;
	}
	std::string& operator[](std::size_t index)
	{
		return predmeti[index];
	}
	const std::string& operator[] (std::size_t index) const
	{
		return predmeti[index];
	}
	std::size_t size() const
	{
		return predmeti.size();
	}
	explicit operator bool() const
	{
		return !predmeti.empty();
	}
};
void show(const Inventory& inv)
{
	if (!inv)
	{
		std::cout << "prazno" << std::endl;
		return;
	}
	for (std::size_t i = 0; i < inv.size(); ++i)
		std::cout << i << ":" << inv[i] << std::endl;
}
int main()
{
	Inventory bag(3);
	show(bag);

	bag += "mac";
	bag += "stit";
	bag += "kljuc";
	bag += "baklja";
	show(bag);

	bag[0] = "zlatni mac";
	std::cout << bag[0] << ' ' << bag.size() << std::endl;

	if (bag)
		std::cout << "ime predmeta" << std::endl;


	return 0;
}