#include<iostream>

constexpr double calcCircumference(double radius){
    constexpr double pi {3.14159};
    return 2 * (pi) * radius;
}

int main(){
    constexpr double circumference{calcCircumference(3.0)};
    std::cout << circumference << std::endl;
    return 0;
}