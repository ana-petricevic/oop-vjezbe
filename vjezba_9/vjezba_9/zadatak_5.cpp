#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Position {
	int x;
	int y;

	Position operator+(const Position& other) const
	{
		return { x + other.x, y + other.y };
	}
	bool operator==(const Position& other) const
	{
		return x == other.x && y == other.y;
	}
};

enum class Tile {
	Wall,
	Floor,
	Door
};

class Map {
private:
	int width;
	int height;

	std::vector<Tile> tiles;

	int index(Position p) const
	{
		if (!contains(p))
			throw std::out_of_range("pozicija izvan mape");
		return p.y * width + p.x;
	}
public:
	Map(const std::vector<std::string>& rows)
	{
		height = static_cast<int>(rows.size());

		if (height == 0)
		{
			width = 0;
			return;
		}
		width = static_cast<int>(rows[0].size());

		for (const std::string& row : rows)
		{
			if (static_cast<int>(row.size()) != width)
			{
				throw std::invalid_argument("retci mape nisu jednako dugi");
			}
			for (char c : row)
			{
				if (c == '#')
					tiles.push_back(Tile::Wall);
				else if (c == '.')
					tiles.push_back(Tile::Floor);
				else if (c == 'D')
					tiles.push_back(Tile::Door);
				else
					throw std::invalid_argument("nepoznat znak u mapi");
			}
		}
	}
	bool contains(Position p) const
	{
		return p.x >= 0 && p.x < width && p.y >= 0 && p.y < height;
	}
	Tile at(Position p) const
	{
		return tiles.at(index(p));
	}
	void set(Position p, Tile t)
	{
		tiles.at(index(p)) = t;
	}
	bool is_walkable(Position p) const
	{
		if (!contains(p))
			return false;
		return at(p) != Tile::Wall;
	}
	int get_width() const
	{
		return width;
	}
	int get_height() const
	{
		return height;
	}
}; 

void print(const Map& map, Position player)
{
	for (int y = 0; y < map.get_height(); ++y)
	{
		for (int x= 0; x < map.get_width(); ++x)
		{
			Position p{ x,y };

			if (p == player)
				std::cout << '@';
			else if (map.at(p) == Tile::Wall)
				std::cout << '#';
			else if (map.at(p) == Tile::Floor)
				std::cout << '.';
			else if (map.at(p) == Tile::Door)
				std::cout << 'D';
		}
		std::cout << std::endl;
	}
}
int main()
{
	Map map({ "#######",
			"#.....#",
			"#.###.D",
			"#.....#",
			"#######" });

	const Position up{ 0,-1 }, down{ 0,1 }, left{ -1,0 }, right{ 1,0 };

	Position player{ 1,1 };

	print(map, player);

	std::vector<Position> moves = { up, left, down, down, right, right, right, up, right };

	for (Position m : moves)
	{
		Position next = player + m;

		if (map.is_walkable(next))
			player = next;
	}
	std::cout << "igrac je na (" << player.x << " ," << player.y << ") " << std::endl;

	map.set({ 3,2 }, Tile::Floor);

	print(map, player);

	try {
		map.set({ 7,2 }, Tile::Floor);
	}
	catch (const std::out_of_range& e)
	{
		std::cout << "greska" << e.what() << std::endl;

	}
	try {
		Map bad({ "^####", "#..", "####" });
	}
	catch (const std::invalid_argument& e)
	{
		std::cout << "greska:" << e.what() << std::endl;
	}
	return 0;
}