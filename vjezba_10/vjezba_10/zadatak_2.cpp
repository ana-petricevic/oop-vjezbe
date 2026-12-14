#include <iostream>
#include <stdexcept>
#include <string>

template <typename T>
class MinMax {
private:
	T najmanja;
	T najveca;
	bool ima_vrijednosti;
public:
	MinMax();

	void add(const T& x);
	const T& min() const;
	const T& max() const;
};

template<typename T>
MinMax<T>::MinMax() : ima_vrijednosti(false)
{
}

template<typename T>
void MinMax<T>::add(const T& x)
{
	if (!ima_vrijednosti)
	{
		najmanja = x;
		najveca = x;
		ima_vrijednosti = true;
	}
	else
	{
		if (x < najmanja)
			najmanja = x;
		if (najveca < x)
			najveca = x;
	}
}
template <typename T>
const T& MinMax<T>::min() const
{
	if (!ima_vrijednosti)
		throw std::logic_error("nema vrijednosti");
	return najmanja;
}

template <typename T>
const T& MinMax<T>::max() const
{
	if (!ima_vrijednosti)
		throw std::logic_error("nema vrijednosti");
	return najveca;
}

struct Song {
	std::string title;
	std::string artist;
	int seconds;
};

bool operator<(const Song& a, const Song& b)
{
	return a.seconds < b.seconds;
}

std::ostream& operator<<(std::ostream& out, const Song& s)
{
	int minute = s.seconds / 60;
	int sekunde = s.seconds % 60;

	out << s.title << " (" << minute << ":";
	if (sekunde < 10)
		out << '0';
	out << sekunde << ')';

	return out;
}

int main()
{
	MinMax<int> temp_range;

	for (int t : {4, -2, 7, 0, 3})
		temp_range.add(t);

	std::cout << temp_range.min() << ' ' << temp_range.max() << std::endl;

	MinMax<double> price_range;

	price_range.add(2.5);

	std::cout << price_range.min() << ' ' << price_range.max() << std::endl;

	price_range.add(1.99);
	price_range.add(3.2);

	std::cout << price_range.min() << ' ' << price_range.max() << std::endl;

	MinMax<Song> song_range;

	song_range.add({ "Darkness", "RATM", 221 });
	song_range.add({ "B.Y.O.B", "SOAD", 255 });
	song_range.add({ "Kalopsia", "QOTSA", 278 });
	song_range.add({ "Fight Like a Brave", "RHCP", 233 });

	std::cout << "najkraca: " << song_range.min() << std::endl;
	std::cout << "najduza: " << song_range.max() << std::endl;

	MinMax<char> empty;

	try {
		std::cout << empty.min() << std::endl;
	}
	catch (const std::logic_error& e)
	{
		std::cout << "greska: " << e.what() << std::endl;
	}
	return 0;
}