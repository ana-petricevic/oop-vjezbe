#include <iostream>
#include <string>
#include <vector>

class Vehicle
{
protected:
	std::string name;
	double kilometers;
	double base_consumption;
public:
	Vehicle(std::string n, double km, double consumption)
		: name(n), kilometers(km), base_consumption(consumption)
	{
	}
	virtual double consumption() const
	{
		return base_consumption;
	}
	double fuel() const
	{
		return kilometers * consumption() / 100;
	}
	virtual void print() const
	{
		std::cout << name << ": " << fuel() << " l ";
	}
	virtual ~Vehicle() = default;
};
class Car : public Vehicle
{
private:
	bool eco;
public:
	Car(std::string n, double km, double consumption, bool e)
		: Vehicle(n, km, consumption), eco(e)
	{
	}
	double consumption() const override
	{
		if (eco)
		{
			return Vehicle::consumption() * 0.8;
		}
		return Vehicle::consumption();
	}
};
class Truck : public Vehicle
{
private:
	double load;
public:
	Truck(std::string n, double km, double consumption, double l)
		: Vehicle(n, km, consumption), load(l)
	{
	}
	double consumption() const override
	{
		return Vehicle::consumption() + 2 * load;
	}
	void print() const override
	{
		Vehicle::print();
		std::cout << " (teret " << load << " t)";
	}
};
int main()
{
	Car clio("Clio", 200, 6.0, false);
	Car yaris("Yaris", 200, 6.0, true);

	Truck iveco("Iveco", 300, 20.0, 5);

	std::vector<Vehicle*> fleet = { &clio, &yaris, &iveco };

	double total = 0;

	for (Vehicle* v : fleet)
	{
		v->print();
		std::cout << std::endl;

		total += v->fuel();
	}
	std::cout << "ukupno: " << total << " 1" << std::endl;

	return 0;
}