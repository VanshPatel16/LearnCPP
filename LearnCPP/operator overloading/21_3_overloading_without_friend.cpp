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
};

Cents operator+(const Cents&a,const Cents&b){
    return {a.getCents() + b.getCents()};
}

Cents operator-(const Cents&a,const Cents&b){
    return {a.getCents() - b.getCents()};
}

int main(){
    Cents a {6};
    Cents b {8};
    Cents c {a + b};
    std::cout << "I have " << c.getCents() << " cents.\n";
    std::cout << (b - a).getCents() << std::endl;
    std::cout << (a + 6).getCents() << std::endl;
    std::cout << (b + a - 5).getCents() << std::endl;

}