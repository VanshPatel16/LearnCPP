#include<iostream>

class Fraction{
    int m_numerator{0};
    int m_denominator{1};
public:
    Fraction(int numerator=0,int denominator=1) : m_numerator { numerator },m_denominator { denominator}
    {
    }

    friend std::ostream& operator<<(std::ostream& out,Fraction& f)
    {
        out << f.m_numerator << '/' << f.m_denominator;
        return out;
    }
};

void fun(const int& lref){
    std::cout << "l-value ref to const : " << lref << std::endl;
}
void fun(int &&rref){
    std::cout << "r-value referece : " << rref << std::endl;
}
int main(){
    Fraction &&rref {Fraction {3,5}};
    std::cout << rref << std::endl;
    int &&fiveref{5};
    std::cout << fiveref << std::endl;
    fiveref = 10;
    std::cout << fiveref << std::endl;
    fun(int {5});
    int y {5};
    fun(y);
    fun(5);
    fun(fiveref);
    return 0;
}