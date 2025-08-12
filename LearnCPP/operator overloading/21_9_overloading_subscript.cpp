#include<iostream>

class IntList
{
    int m_list[10]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
public:

    int& operator[](int index)
    {
        return m_list[index];
    }

    //returning a const reference
    // which means it will treat the 
    // referred variable as const.
    // we can also return by value
    // if type is cheap.
    int operator[](int index)const
    {
        return m_list[index];
    }
};

int main()
{
    IntList list{};
    list[2] = 3;
    std::cout << list[2] << "\n";

    const IntList clist{};
    list[3] = 4;
    std::cout << clist[3] << "\n";
    return 0;
}
