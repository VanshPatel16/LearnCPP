#include<iostream>

class Digit{
private:
    int m_digit{};
public:
    Digit(int digit = 0)
    : m_digit {digit}
    {
    }

    Digit& operator++();//no int param -> prefix
    Digit& operator--();//no int param -> prefix

    //postfix.
    Digit operator++(int);
    Digit operator--(int);

    friend std::ostream& operator<<(std::ostream& out,const Digit& d);
};

Digit& Digit::operator++()
{
    m_digit = (m_digit + 1) % 10;

    return *this;
}

Digit& Digit::operator--()
{
    m_digit = (m_digit - 1 + 10) % 10;

    return *this;
}

Digit Digit::operator++(int)
{
    Digit temp {*this};
    ++(*this);
    return temp;
}

Digit Digit::operator--(int)
{
    Digit temp {*this};
    --(*this);
    return temp;
}
std::ostream& operator<<(std::ostream& out, const Digit& d)
{
    out << d.m_digit;
    return out;
}
int main(){
    Digit digit { 5 };

    std::cout << digit;
    std::cout << ++digit; // calls Digit::operator++();
    std::cout << digit++; // calls Digit::operator++(int);
    std::cout << digit;
    std::cout << --digit; // calls Digit::operator--();
    std::cout << digit--; // calls Digit::operator--(int);
    std::cout << digit;
    return 0;
}