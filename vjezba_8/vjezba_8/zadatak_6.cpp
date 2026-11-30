#include <iostream>
#include <string>
#include <vector>

class Notification
{
private:
    std::string recipient;
public:
    Notification(const std::string& r) : recipient(r)
    {
    }
    // Ispravak 1: recipient je protected kako bi ga izvedene klase mogle koristiti.
protected:
    std::string get_recipient() const
    {
        return recipient;
    }
public:
    // Ispravak 2: destruktor mora biti virtualan zbog brisanja preko baznog pokazivaca.
    virtual ~Notification()
    {
        std::cout << "~Notification\n";
    }
    virtual void send() const
    {
        std::cout << "obavijest za " << recipient << '\n';
    }
};
class Email : public Notification
{
private:
    std::string subject;
public:
    // Ispravak 3: nedostajao je poziv konstruktora bazne klase Notification(r).
    Email(const std::string& r, const std::string& s)
        : Notification(r), subject(s)
    {
    }
    ~Email()
    {
        std::cout << "~Email\n";
    }
    // Ispravak 4: send mora biti virtualna metoda u baznoj klasi.
    // override provjerava nadjacava li se bazna metoda.
    void send() const override
    {
        std::cout << "email za " << get_recipient() << ": " << subject << '\n';
    }
};
class Sms : public Notification
{
private:
    std::string text;
public:
    // Ispravak 5: nedostajao je public kod nasljedivanja.
    Sms(const std::string& r, const std::string& t)
        : Notification(r), text(t)
    {
    }
    void send() const override
    {
        std::cout << "SMS za " << get_recipient() << ": " << text << '\n';
    }
};
// Ispravak 6: treba koristiti referencu kako ne bi doslo do rezanja objekta.
void send_twice(const Notification& n)
{
    n.send();
    n.send();
}
int main()
{
    std::vector<Notification*> inbox;

    inbox.push_back(new Email("Ana", "Kolokvij u petak"));
    inbox.push_back(new Sms("Marko", "Kasnim 10 min"));

    for (Notification* n : inbox)
    {
        n->send();
    }
    std::cout << "---\n";

    send_twice(*inbox[1]);

    std::cout << "---\n";

    for (Notification* n : inbox)
    {
        delete n;
    }

    return 0;
}
/*
Ocekivani ispis:

    email za Ana: Kolokvij u petak
    SMS za Marko: Kasnim 10 min
    ---
    SMS za Marko: Kasnim 10 min
    SMS za Marko: Kasnim 10 min
    ---
    ~Email
    ~Notification
    ~Notification
*/