#include<iostream>
#include<cassert>
#include <cstring>
class MyString
{
private:
    char* m_data{};
    int m_length{};
public:
    MyString(const char*  source = "")
    {
        assert(source);

        m_length = std::strlen(source) + 1;

        m_data = new char[m_length];

        std::strcpy(m_data,source);
    }

    ~MyString()
    {
        delete[] m_data;
    }

    void deepCopy(const MyString& source);
    char* getString() {return m_data;}
    int getLength() {return m_length;}
    MyString& operator=(const MyString& source);
};


void MyString::deepCopy(const MyString& source)
{
    delete[] m_data;

    m_length = source.m_length;

    if(source.m_data)
    {
        m_data = new char[m_length];

        std::strcpy(m_data,source.m_data);
    }else{
        m_data = nullptr;
    }
}
// copy constructor
MyString::MyString(const MyString& source)
{
    deepCopy(source);
}

MyString& MyString::operator=(const MyString& source)
{
    if(this != &source)
    {
        deepCopy(source);
    }

    return *this;
}
int main(){
    MyString hello{ "Hello, world!" };
    {
        MyString copy{ hello }; // use default copy constructor
    } // copy is a local variable, so it gets destroyed here.  The destructor deletes copy's string, which leaves hello with a dangling pointer

    std::cout << hello.getString() << '\n'; // this will have undefined behavior
    return 0;
}