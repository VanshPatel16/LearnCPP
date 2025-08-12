#include<iostream>

class Cents
{
private:
    int m_cents{};
public:
    Cents(int cents=0)
        : m_cents{ cents }
    {
    }
    explicit operator int() const {return m_cents;}
    int getCents() const { return m_cents; }
    void setCents(int cents) { m_cents = cents; }
};

class Dollars
{
private:
    int m_dollars{};
public:
    Dollars(int dollars=0)
        : m_dollars{ dollars }
    {
    }

    operator Cents() const { return Cents{ m_dollars * 100 }; }
};

void printInt(int value)
{
    std::cout << value;
}

void printCents(Cents cents)
{
    std::cout << (int)cents;
}

int main(){
    Cents cents {7};
    printInt(cents.getCents());
    std::cout << '\n';
    printInt((int)cents);
    std::cout << static_cast<int>(cents) << std::endl;
    Dollars dollars {9};
    printCents(dollars);
    return 0;
}