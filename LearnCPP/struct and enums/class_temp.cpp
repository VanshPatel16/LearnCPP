#include<iostream>

#include "pair.h"

int main(){
    Pair<int> p1 {5,6};
    std::cout << max(p1) << std::endl;
    Pair<double>p2 {123.12,53245.2};
    std::cout << max(p2) << std::endl;
    return 0;
}