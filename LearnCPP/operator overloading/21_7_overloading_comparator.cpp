#include<iostream>
#include<string>
#include<string_view>

class Car{
private:
    std::string m_make;
    std::string m_model;
public:
    Car(std::string_view make,std::string_view model)
    :m_make{make}, m_model{model}
    {}

    friend bool operator==(const Car&a, const Car&b);
    friend bool operator!=(const Car&a, const Car&b);
};

bool operator==(const Car&a, const Car& b)
{
    if(a.m_make == b.m_make && a.m_model == b.m_model){
        return true;
    }
    return false;
}

bool operator!=(const Car&a, const Car&b)
{
    return !(a == b);
}
int main(){
    Car corolla {"Toyota", "Corolla"};
    Car camry {"Toyota","Camry"};

    if(corolla == camry)
        std::cout << "Equal\n";
    if(corolla != camry)
        std::cout << "Not equal\n";
    return 0;
}