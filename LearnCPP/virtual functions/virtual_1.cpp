#include<iostream>


class Base
{
public:
    virtual void f(int x)const
    {
        std::cout << "base\n";
    }
};

class Derived : public Base
{
public:
    void f(int x)const override
    {
        std::cout << "derived\n";
    }
};

int main(){
    Derived d{};
    Base&b {d};
    b.f(3);
    return 0;
}