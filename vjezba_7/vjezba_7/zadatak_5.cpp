#include<algorithm>
#include<iostream>
#include<string>
#include<vector>

struct Vec2
{
	int x;
	int y;

	Vec2& operator+=(const Vec2& v)
	{
		x += v.x;
		y += v.y;
		return *this;
	}
	Vec2& operator-=(const Vec2& v)
	{
		x -= v.x;
		y -= v.y;
		return *this;
	}
};
Vec2 operator+(Vec2 a, const Vec2& b)
{
	a += b;
	return a;
}
Vec2 operator-(Vec2 a, const Vec2& b)
{
	a -= b;
	return a;
}
Vec2 operator*(const Vec2& v, int n)
{
	return { v.x * n, v.y * n };
}
Vec2 operator*(int n, const Vec2& v)
{
	return v * n;
}
bool operator==(const Vec2& a, const Vec2& b)
{
	return a.x == b.x && a.y == b.y;
}
bool operator!=(const Vec2& a, const Vec2& b)
{
	return !(a == b);
}
std::ostream& operator<<(std::ostream& os, const Vec2& v)
{
	os << "(" << v.x << ", " << v.y << ")";
	return os;
}
struct Enemy
{
	std::string name;
	Vec2 position;
};
class InRange
{
private:
	Vec2 center;
	int range;
public:
	InRange(const Vec2& c, int r)
		: center(c), range(r)
	{
	}
	bool operator()(const Enemy& enemy) const
	{
		int dx = enemy.position.x - center.x;
		int dy = enemy.position.y - center.y;

		return dx * dx + dy * dy <= range * range;
	}
};

int main()
{
	std::vector<Enemy>enemies = {
		{"Goblin", {2,2}}, {"Troll", {6,1}}, {"Bat",{3
	,5}}, {"Ghost", {0,0}}, {"Slime", {7, 7}}
	};

	Vec2 player{ 3,3 };

	InRange near(player, 2);

	std::cout << near(enemies[0]) << ' ' << near(enemies[1]) << std::endl;

	int count1 = std::count_if(enemies.begin(), enemies.end(), near);

	std::cout << count1 << std::endl;

	int range = 2;

	int count2 = std::count_if(enemies.begin(), enemies.end(), [player, range](const Enemy& enemy)
		{
			int dx = enemy.position.x - player.x;
			int dy = enemy.position.y - player.y;

			return dx * dx + dy * dy <= range * range;
		});

	std::cout << count2 << std::endl;

	return 0;
}


