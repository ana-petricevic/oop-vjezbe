#include <iostream>
#include <string>
#include <vector>

class Account
{
private:
    std::string owner;
    double balance;
protected:
    void change(double amount)
    {
        balance += amount;
    }
    double get_balance() const
    {
        return balance;
    }
public:
    Account(std::string o, double b) : owner(o), balance(b)
    {
    }
    virtual bool withdraw(double amount)
    {
        if (balance - amount < 0)
        {
            return false;
        }
        change(-amount);
        return true;
    }
    virtual void month_end()
    {
    }
    void print() const
    {
        std::cout << owner << ": " << balance << '\n';
    }
    virtual ~Account() = default;
};
class SavingsAccount : public Account
{
private:
    double interest_rate;
public:
    SavingsAccount(std::string o, double b, double rate)
        : Account(o, b), interest_rate(rate)
    {
    }
    void month_end() override
    {
        change(get_balance() * interest_rate);
    }
};
class CurrentAccount : public Account
{
private:
    double allowed_overdraft;
public:
    CurrentAccount(std::string o, double b, double limit)
        : Account(o, b), allowed_overdraft(limit)
    {
    }
    bool withdraw(double amount) override
    {
        if (amount > 0 && get_balance() - amount < -allowed_overdraft)
        {
            return false;
        }
        change(-amount);
        return true;
    }
};
void end_by_value(Account a)
{
    a.month_end();
}
void end_by_ref(Account& a)
{
    a.month_end();
}
int main()
{
    // SavingsAccount: vlasnik, pocetno stanje, kamatna stopa
    SavingsAccount ana("Ana", 1000, 0.01);

    // CurrentAccount: vlasnik, pocetno stanje, dopusteni minus
    CurrentAccount marko("Marko", 100, 500);

    std::vector<Account*> accounts = { &ana, &marko };

    for (Account* a : accounts)
    {
        std::cout << a->withdraw(300) << ' ';
    }
    std::cout << '\n';

    for (Account* a : accounts)
    {
        a->print();
    }
    end_by_value(ana);
    ana.print();

    end_by_ref(ana);
    ana.print();

    return 0;
}
/*
Ocekivani ispis:

    1 1
    Ana: 700
    Marko: -200
    Ana: 700
    Ana: 707
*/