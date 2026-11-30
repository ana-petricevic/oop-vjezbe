#include <iostream>
#include <string>
#include <vector>

class Item
{
protected:
    std::string title;
public:
    Item(std::string t) : title(t)
    {
    }
    virtual void print() const
    {
        std::cout << title;
    }
    virtual ~Item() = default;
};
class Book : public Item
{
private:
    std::string author;
public:
    Book(std::string t, std::string a) : Item(t), author(a)
    {
    }
    void print() const override
    {
        Item::print();
        std::cout << " (" << author << ")";
    }
};
class Film : public Item
{
private:
    int duration;
public:
    Film(std::string t, int d) : Item(t), duration(d)
    {
    }
    void print() const override
    {
        Item::print();
        std::cout << " [" << duration << " min]";
    }
};
class Member
{
private:
    std::string name;
    std::vector<Item*> items;

    friend class Library;
public:
    Member(std::string n) : name(n)
    {
    }
    void print() const
    {
        std::cout << name << ": ";

        for (int i = 0; i < items.size(); ++i)
        {
            if (i > 0)
            {
                std::cout << " ";
            }

            items[i]->print();
        }
        std::cout << '\n';
    }
};
class Library
{
private:
    std::vector<Item*> items;
public:
    void add(Item* item)
    {
        items.push_back(item);
    }
    bool lend(int index, Member& member)
    {
        if (index < 0 || index >= items.size())
        {
            return false;
        }
        member.items.push_back(items[index]);
        items.erase(items.begin() + index);

        return true;
    }
    void take_back(Member& member, int index)
    {
        if (index < 0 || index >= member.items.size())
        {
            return;
        }
        items.push_back(member.items[index]);
        member.items.erase(member.items.begin() + index);
    }
    void print() const
    {
        std::cout << "knjiznica: ";

        for (int i = 0; i < items.size(); ++i)
        {
            if (i > 0)
            {
                std::cout << " ";
            }
            items[i]->print();
        }
        std::cout << '\n';
    }
};
int main()
{
    Book dune("Dina", "Frank Herbert");
    Film dune_film("Dina", 155);
    Book odyssey("2001: Odiseja u svemiru", "Arthur C. Clarke");

    Library lib;

    lib.add(&dune);
    lib.add(&dune_film);
    lib.add(&odyssey);

    lib.print();

    Member ana("Ana");

    lib.lend(1, ana);

    std::cout << lib.lend(5, ana) << '\n';

    lib.print();
    ana.print();

    lib.take_back(ana, 0);

    lib.print();
    ana.print();

    return 0;
}
/*
Ocekivani ispis:

    knjiznica: Dina (Frank Herbert) Dina [155 min] 2001: Odiseja u svemiru (Arthur C. Clarke)
    0
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke)
    Ana: Dina [155 min]
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke) Dina [155 min]
    Ana:
*/