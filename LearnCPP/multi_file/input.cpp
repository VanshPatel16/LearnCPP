#include<iostream>
#include "input.h"

int getInteger(){
    int x{};
    std::cout << "Enter an integer : " << std::endl;
    std::cin >> x;
    return x;
}