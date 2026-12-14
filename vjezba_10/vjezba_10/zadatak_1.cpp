#include <iostream>
#include <stdexcept>
#include <string>

template <typename T>
class Box {
private:
	T value;
	bool saved;
public:
	Box() : saved(false)
	{
	}
	Box(const T& x) : value(x), saved(true)
	{
	}
	void set(const T& x)
	{
		value = x;
		saved = true;
	}
	void clear()
	{
		saved = false;
	}
	bool is_empty() const
	{
		return !saved;
	}
	const T& get() const
	{
		if (is_empty())
			throw std::logic_error("kutija je prazna");
		return value;
	}
	T get_or(const T& fallback) const
	{
		if (is_empty())
			return fallback;
		return value;
	}
};
struct Song {
	std::string title;
	std::string artist;

	Song() = default;

	Song(const std::string& t, const std::string& a) : title(t), artist(a)
	{
	}
};
std::ostream& operator<<(std::ostream& out, const Song& s)
{
	return out << s.title << " (" << s.artist << ")";
}

int main()
{
	Box<int> score;

	std::cout << std::boolalpha;
	std::cout << score.is_empty() << std::endl;
	std::cout << score.get_or(0) << std::endl;

	score.set(120);

	std::cout << score.is_empty() << ' ' << score.get() << ' ' << score.get_or(0) << std::endl;

	Box<Song> current(Song{ "B.Y.O.B.", "SOAD" });

	std::cout << current.get() << std::endl;

	current.set(Song{ "Kalopsia", "QOTSA" });

	std::cout << current.get() << std::endl;

	current.clear();

	std::cout << current.is_empty() << std::endl;

	try {
		std::cout << current.get() << std::endl;
	}
	catch (const std::logic_error& e)
	{
		std::cout << "greska: " << e.what() << std::endl;
	}
	return 0;
}