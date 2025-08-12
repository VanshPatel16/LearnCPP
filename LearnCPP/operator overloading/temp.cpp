#include<iostream>

using namespace std;


namespace n1{
    
    void t(int x)
    {
        print(x);
        ::print(x);
    }
    void print(int x)
    {
        cout  << x << endl;
    }
}

void print(int x){
    cout << 2 * x << endl;
}
int main(){
    
    return 0;
}

