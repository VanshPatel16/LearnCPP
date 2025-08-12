#include<iostream>
#include<algorithm>
#include<numeric>
class Cents
{
private:
    int m_cents{};
public:
    Cents(int cents)
    : m_cents{cents}
    {}

    int getCents() const 
    {
        return m_cents;
    }
    friend Cents operator+(const Cents& a,const Cents& b);
    friend Cents operator-(const Cents& a,const Cents& b);
    friend Cents operator+(const Cents&a,int b);
    friend Cents operator+(int b,const Cents& a);
};

Cents operator+(const Cents&a,int b)
{
    return a.m_cents + b;
}

Cents operator+(int b,const Cents&a)
{
    return a + b;
}
Cents operator+(const Cents&a, const Cents& b)
{
    return a.m_cents + b.m_cents;
}

Cents operator-(const Cents&a, const Cents& b)
{
    return a.m_cents - b.m_cents;
}

class Fraction
{
private:
    int m_numerator{};
    int m_denominator{1};
public:
    Fraction(int numerator,int denominator)
    : m_numerator{numerator},m_denominator{denominator}
    {}

    void print() const{
        std::cout << m_numerator << "/" << m_denominator << std::endl;
    }

    friend Fraction operator*(const Fraction&a,const Fraction&b);
};

Fraction operator*(const Fraction&a,const Fraction&b)
{
    int new_num = a.m_numerator * b.m_numerator;
    int new_denom = a.m_denominator * b.m_denominator;
    int g = std::gcd(new_num,new_denom);
    new_num /= g;
    new_denom /= g;
    return Fraction{new_num,new_denom};
}

int main(){
    // Cents a {6};
    // Cents b {8};
    // Cents c {a + b};
    // std::cout << "I have " << c.getCents() << " cents.\n";
    // std::cout << (b - a).getCents() << std::endl;
    // std::cout << (a + 6).getCents() << std::endl;
    // std::cout << (b + a - 5).getCents() << std::endl;

    Fraction f1{3,4};
    f1.print();

    Fraction f2{1,3};
    f2.print();

    (f1 * f2).print();
    return 0;
}