#include<iostream>
#include "add.h"
#include "input.h"
int main(){
    int x{getInteger()};
    int y{getInteger()};
    std::cout << add(x,y) << std::endl;
    return 0;
}