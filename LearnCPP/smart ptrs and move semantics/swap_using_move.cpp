#include<iostream>
#include<string>
#include<utility>

template<typename T>
void mySwap(T& a,T& b)
{
    // too much copying cause of 
    // l-value references.
    T c(a);// copy constructor 
    a = b;// copy assignment
    b = c;// copy assignment
}

template<typename T>
void mySwapMove(T& a,T& b)
{
    T c(std::move(a));// invokes move constructor
    a = std::move(b);// invokes move assignment
    b = std::move(c);//invokes move assignment
}
int main(){
    std::string x{"abc"};
    std::string y{"de"};
    
    std::cout << "x : " << x << std::endl;

    std::cout << "y : " << y << std::endl;

    mySwapMove(x,y);

    std::cout << "x : " << x << std::endl;
    std::cout << "y : " << y << std::endl;


    return 0;
}