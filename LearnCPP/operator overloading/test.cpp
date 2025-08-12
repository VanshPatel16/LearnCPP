#include<iostream>

constexpr int f(int x,int y)
{
    return x + y;
}
consteval int foo(){
    const int x = 5;
    return x;
}

int main(){
    int x = 5;
    int ans = f(x,x + 1);
    constexpr int a = 6;
    int b = foo();
    std::cout << a << std::endl;
    return 0;
}