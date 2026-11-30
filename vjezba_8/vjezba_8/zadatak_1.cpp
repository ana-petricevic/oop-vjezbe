#include <iostream>

class Member
{
public:
	Member()
	{
		std::cout << "M ";
	}
	~Member()
	{
		std::cout << "~M ";
	}
};
class Base
{
public:
	Base()
	{
		std::cout << "B ";
	}
	virtual ~Base()
	{
		std::cout << "~B ";
	}
	void hello() const
	{
		std::cout << "Base::heloo" << std::endl;
	}
	virtual void greet() const
	{
		std::cout << "Base::greet" << std::endl;
	}
};
class Derived : public Base
{
private:
	Member m;
public:
	Derived()
	{
		std::cout << "D" << std::endl;
	}
	~Derived()
	{
		std::cout << "~D ";
	}
	void hello() const
	{
		std::cout << "Derived::hello" << std::endl;
	}
	void greet() const override
	{
		std::cout << "Derived::greet" << std::endl;
	}
};
int main()
{
	{
		Derived d;
		d.hello();
		d.greet();

		Base& r = d;

		r.hello();
		r.greet();
	}
	std::cout << std::endl;

	Base* p = new Derived;

	p->greet();

	delete p;

	std::cout << std::endl;

	return 0;
}