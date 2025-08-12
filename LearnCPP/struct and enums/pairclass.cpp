#include<iostream>

struct IntPair{
    int first;
    int  second;
    void print(){
        std::cout  << "Pair(" << first << ", " << second << ")" << std::endl;
    }

    bool isEqual(const IntPair& p){
        return (p.first == first && p.second == second);
    }
};

int main()
{   
    IntPair p1 {1,2};
    IntPair p2 {5,6};
    std::cout << "p1 : ";
    p1.print();
    std::cout << "p1 and p1 " << (p1.isEqual(p1) ? "are equal\n" : "are not equal\n");
    std::cout << "p1 and p2 " << (p1.isEqual(p2) ? "are equal\n" : "are not equal\n");
    return 0;
}

