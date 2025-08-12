#include<iostream>

struct Employee
{
	int id{};
	int age{};
	double wage{};
};

std::ostream& operator<< (std::ostream& out, Employee e){
    out << "id : " << e.id << std::endl;
    out << "age : " << e.age << std::endl;
    out << "wage : " << e.wage << std::endl;

    return out;
};
int main()
{
	Employee frank = {1,32,6000.0}; // copy list
	Employee joe {2, 28, 4500.0}; // list initialization (preferred).
    std::cout << joe;
    Employee ross {.id{3},.age{32},.wage{10000.0}};
    std::cout << ross;
	return 0;
}