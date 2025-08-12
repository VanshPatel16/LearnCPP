#include<iostream>

class Average
{
private:
    int m_sum{};
    int m_count{};
public:
    Average(){};

    friend std::ostream& operator<<(std::ostream& out,const Average& avg);

    friend Average& operator+=(Average& a,const int b);
};

std::ostream& operator<<(std::ostream&out,const Average& avg)
{
    if(!avg.m_count)
    {
        out << 0 ;
    }else{
        out << static_cast<double>(avg.m_sum) / avg.m_count;
    }
    return out;
}

Average& operator+=(Average&a,const int b)
{
    a.m_count++;
    a.m_sum += b;
    return a;
}

int main()
{
    Average avg{};
    std::cout << avg << "\n";
    avg += 4;
    std::cout << avg << "\n";
    avg += 8;
    std::cout << avg << "\n";
    avg += 24;
    std::cout << avg << "\n";
    avg += -10;
    std::cout << avg << "\n";
    (avg += 6) += (10);
    std::cout << avg << "\n";

    Average copy {avg};
    std::cout << copy << "\n";
    
    return 0;
}