#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>

struct Patient {
	std::string name;
	int urgency;
};

bool operator<(const Patient& a, const Patient& b)
{
	return a.urgency < b.urgency;
}

class Clinic {
private:
	std::queue<Patient> ordinary;
	std::priority_queue<Patient> urgent;
public:
	void arrive(const std::string& name)
	{
		ordinary.push({ name, 0 });
	}

	void arrive_urgent(const std::string& name, int urgency)
	{
		urgent.push({ name, urgency });
	}
	Patient next()
	{
		if (!urgent.empty())
		{
			Patient p = urgent.top();
			urgent.pop();
			return p;
		}
		if (!ordinary.empty())
		{
			Patient p = ordinary.front();
			ordinary.pop();
			return p;
		}
		throw std::logic_error("nitko ne ceka");
	}

	int waiting() const
	{
		return ordinary.size() + urgent.size();
	}
};

void print(const Patient& p)
{
	std::cout << "pregled: " << p.name << " (" << p.urgency << ") " << std::endl;
}

int main()
{
	Clinic clinic;

	clinic.arrive("Ana");
	clinic.arrive("Marko");
	clinic.arrive_urgent("Ivo", 3);
	clinic.arrive("Petra");
	clinic.arrive_urgent("Lucija", 5);

	std::cout << "ceka: " << clinic.waiting() << std::endl;

	print(clinic.next());
	print(clinic.next());

	clinic.arrive_urgent("Tomislav", 4);

	while (clinic.waiting() > 0)
		print(clinic.next());

	try {
		clinic.next();
	}
	catch (const std::logic_error& e)
	{
		std::cout << "greska: " << e.what() << std::endl;
	}
	return 0;
}