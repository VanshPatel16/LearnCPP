#include<iostream>

class Cents
{
    int m_cents{};

public: 
    Cents(int cents)
    : m_cents { cents }
    {}
    

    Cents operator+(int value)const;

    int getCents()const {return m_cents;}
};

Cents Cents::operator+(int value)const
{
    return Cents {m_cents + value};
}


int main(){
    const Cents c1 {6};
    const Cents c2 {c1 + 2};
    std::cout << "I have " << c2.getCents() << " cents.\n";
    
    return 0;
}