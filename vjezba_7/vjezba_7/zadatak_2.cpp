#include <fstream>
#include <iostream>
#include <string>

class Money
{
private:
	int cents_;
public:
	Money(int euros = 0, int cents = 0)
	: cents_(euros * 100 + cents)
	{
	}
	Money operator+(const Money& other) const
	{
		return Money(0, cents_ + other.cents_);
	}
	Money& operator+=(const Money& other)
	{
		cents_ += other.cents_;
		return *this;
	}
	bool operator<(const Money& other) const
	{
		return cents_ < other.cents_;
	}
	friend std::ostream& operator<<(std::ostream& out, const Money& m)
	{
		int euros = m.cents_ / 100;
		int cents = m.cents_ % 100;

		out << euros << '.';

		if (cents < 0)
			cents = -cents;
		if (cents < 10)
			out << '0';
		out << cents << " EUR";

		return out;
	}
	friend std::istream& operator>>(std::istream& in, Money& m)
	{
		int euros, cents;
		char dot;
		if (in >> euros >> dot >> cents)
		{
			if (dot != '.')
			{
				in.setstate(std::ios::failbit);
			}
			else
			{
				m.cents_ = euros * 100 + cents;
			}
		}
		return in;
	}
};
int main()
{
	Money a(1, 5);
	Money b(0, 95);
	std::cout << a << "+" << b << "=" << a + b << std::endl;

	std::ifstream in("racun.txt");
	if (!in)
	{
		std::cout << "Datoteka racun.txt ne postoji" << std::endl;
		return 1;
	}
	std::string item;
	Money price;
	Money total;
	Money max_price;
	std::string max_item;
	int count = 0;

	while (in >> item >> price)
	{
		total += price;
		if (max_price < price)
		{
			max_price = price;
			max_item = item;
		}
		count++;
	}
	if (!in.eof())
		std::cout << "Nispravan zapis: " << item << std::endl;

	std::cout << "Stavki: " << count << std::endl;
	std::cout << "Ukupno: " << total << std::endl;
	std::cout << "Najskuplje: " << max_item << ' ' << max_price << std::endl;

	return 0;
}