#include<iostream>

template<typename T>
T add (const T& a,const T& b){
    return a + b;
}

template<typename T,size_t N>
class Array{
    T data[N];
public:
    Array(){};

    T& operator[](size_t index){return data[index];}

    const T& operator[](size_t)const {return data[index];}
};

int main(){
    int a{5},b{3};
    double c{3.2},d{7.9};
    std::string x{"Hello "},y{"World!"};
    std::cout << add(a,b) << std::endl;
    std::cout << add(c,d) << std::endl;
    std::cout << add(x,y) << std::endl;
    
    Array<int,10> int_array;

    Array<double,5> double_array;
    return 0;
}