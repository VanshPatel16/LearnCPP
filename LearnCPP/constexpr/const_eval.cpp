#include<iostream>

consteval auto CONSTEVAL(auto value){
    return value;
}
constexpr int compare(int x,int y){
    if consteval{
        return (x > y ? x : y);
    }else{
        return (x < y ? x : y);
    }
}
int main(){
    std::cout << CONSTEVAL(compare(5,6)) << std::endl;
    
    return 0;
}