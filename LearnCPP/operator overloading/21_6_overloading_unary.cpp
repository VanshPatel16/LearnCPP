#include<iostream>

class Cents
{
    int m_cents{};

public: 
    Cents(int cents)
    : m_cents { cents }
    {}
    
    Cents operator+() const;
    Cents operator-() const;
    int getCents()const {return m_cents;}
};

Cents Cents::operator+() const{
    return Cents{m_cents};
}

Cents Cents::operator-() const{
    return Cents{-m_cents};
}
int main(){
    const Cents nickle { 5 };
    std::cout << -nickle.getCents() << std::endl;
    return 0;
}