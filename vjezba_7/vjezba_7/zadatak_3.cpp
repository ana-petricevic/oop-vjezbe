#include <iostream>
#include <utility>

class IntStack
{
private:
	int* niz;
	int br;
	int kapacitet;
public:
	IntStack(int k = 2)
	{
		kapacitet = k;
		br = 0;
		niz = new int[kapacitet];
	}
	~IntStack()
	{
		delete[] niz;
	}
	IntStack(const IntStack& s)
	{
		std::cout << "copy konstruktor" << std::endl;

		br = s.br;
		kapacitet = s.kapacitet;
		niz = new int[kapacitet];
		for (int i = 0; i < br; i++)
		{
			niz[i] = s.niz[i];
		}
	}
	IntStack& operator= (const IntStack& s)
	{
		std::cout << "copy assigment" << std::endl;

		if (this == &s)
			return *this;
		int* novi = new int[s.kapacitet];
		for (int i = 0; i < s.br; i++)
		{
			novi[i] = s.niz[i];
		}
		delete[] niz;

		niz = novi;
		br = s.br;
		kapacitet = s.kapacitet;
		return *this;
	}
	IntStack(IntStack&& s)
	{

		std::cout << "move konstruktor" << std::endl;

		niz = s.niz;
		br = s.br;
		kapacitet = s.kapacitet;

		s.niz = nullptr;
		s.br = 0;
		s.kapacitet = 0;
	}
	IntStack& operator=(IntStack&& s)
	{

		std::cout << "move assignment" << std::endl;

		if (this == &s)
			return *this;

		delete[] niz;

		niz = s.niz;
		br = s.br;
		kapacitet = s.kapacitet;

		s.niz = nullptr;
		s.br = 0;
		s.kapacitet = 0;

		return *this;
	}
	void push(int x)
	{
		if (br == kapacitet)
		{
			if (br == 0)
				kapacitet = 2;
			else
				kapacitet *= 2;

			int* novi = new int[kapacitet];
			for (int i = 0; i < br; i++)
			{
				novi[i] = niz[i];
			}
			delete[]niz;
			niz = novi;
		}
		niz[br] = x;
		br++;
	}
	void pop()
	{
		if (br > 0)
			br--;
	}
	int top() const
	{
		if (br > 0)
			return niz[br - 1];
		return -1;
	}
	bool empty() const
	{
		return br == 0;
	}
	int size() const
	{
		return br;
	}
	int capacity() const
	{
		return kapacitet;
	}

};
int main()
{
	IntStack a;
	a.push(10);
	a.push(20);
	a.push(30);

	IntStack b = a;              // ispis: copy konstruktor
	b = a;                       // ispis: copy assignment
	IntStack c = std::move(a);   // ispis: move konstruktor
	b = std::move(c);            // ispis: move assignment

	std::cout << a.size() << ' ' << c.size() << ' ' << b.size() << ' ' << b.top() << '\n';


	return 0;
}