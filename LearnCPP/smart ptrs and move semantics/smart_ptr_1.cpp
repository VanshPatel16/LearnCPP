#include<iostream>

template<typename T>
class Auto_ptr1{
private:
    T* m_ptr{};
public:
    Auto_ptr1(T* ptr = nullptr) : m_ptr(ptr)
    {

    }

    ~Auto_ptr1()
    {
        delete m_ptr;
    }


    T& operator*()const{ return *m_ptr;}
    T* operator->()const{ return m_ptr;}
};

template<typename T>
class Auto_ptr2{
    T* m_ptr{};
public:
    Auto_ptr2(T* ptr=nullptr): m_ptr(ptr)
    {

    } 

    ~Auto_ptr2()
    {
        delete m_ptr;
    }
    // a copy constructor implementing move semantics.
    Auto_ptr2(Auto_ptr2& a)//non const
    {
        m_ptr = a.m_ptr;//transfer our dumb pointer from source to local object
        a.m_ptr = nullptr;//make sure source no longer owns that pointer.
    }
    // overloaded assignment operator implementing 
    // move semantics
    Auto_ptr2& operator=(Auto_ptr2& a)//non const
    {
        if(&a == this)
            return *this;
        delete m_ptr;//make sure we deallocate any other pointer that the destination is already holding
        m_ptr = a.m_ptr;

        a.m_ptr = nullptr;

        return *this;
    }

    T& operator*()const{return *m_ptr;}
    T* operator->()const{return m_ptr;}
    bool isNull() const {return (m_ptr == nullptr);}
};

template<typename T>
class Auto_ptr3{
    T* m_ptr{};
public:
    Auto_ptr3(T* ptr=nullptr) : m_ptr {ptr}
    {

    }
    ~Auto_ptr3()
    {
        delete m_ptr;
    }

    Auto_ptr3(const Auto_ptr3 &a){ 
        m_ptr = new T;
        *m_ptr = *a.m_ptr;
    }

    Auto_ptr3& operator=(const Auto_ptr3& a)
    {
        if(&a == this)
            return *this;
        
        delete m_ptr;
        m_ptr = new T;
        *m_ptr = *a.m_ptr;
        return *this;
    }

    T& operator*()const {return *m_ptr;}
    T* operator->()const {return m_ptr;}
    bool isNull()const {return m_ptr == nullptr;}
};

template<typename T>
class Auto_ptr4{
    T* m_ptr{};
public:
    Auto_ptr4(T* ptr=nullptr) : m_ptr {ptr}
    {

    }
    ~Auto_ptr4()
    {
        delete m_ptr;
    }
    // copy constructor doing deep copy.
    Auto_ptr4(const Auto_ptr4 &a){ 
        m_ptr = new T;
        *m_ptr = *a.m_ptr;
    }
    // move constructor transferring ownership
    Auto_ptr4(Auto_ptr4 &&a)noexcept // doesnt throw exceptions
        : m_ptr { a.m_ptr}
    {
        a.m_ptr = nullptr;
    }
    // copy assignment
    // do deep copy of a.m_ptr to m_ptr
    Auto_ptr4& operator=(const Auto_ptr4& a)
    {
        if(&a == this)
            return *this;
        
        delete m_ptr;
        m_ptr = new T;
        *m_ptr = *a.m_ptr;
        return *this;
    }
    // move assignment
    // transfer ownership of a.m_ptr to m_ptr
    Auto_ptr4& operator=(Auto_ptr4&& a)
    {
        if(&a == this)
            return *this;
        
        delete m_ptr;

        m_ptr = a.m_ptr;
        a.m_ptr = nullptr;

        return *this;
    }
    T& operator*()const {return *m_ptr;}
    T* operator->()const {return m_ptr;}
    bool isNull()const {return m_ptr == nullptr;}
};

template<typename T>
class Auto_ptr5{
    T* m_ptr{};
public:
    Auto_ptr5(T* ptr=nullptr) : m_ptr {ptr}
    {

    }
    ~Auto_ptr5()
    {
        delete m_ptr;
    }
    Auto_ptr5(const Auto_ptr5& a) = delete;
    // move constructor transferring ownership
    Auto_ptr5(Auto_ptr5 &&a)noexcept // doesnt throw exceptions
        : m_ptr { a.m_ptr}
    {
        a.m_ptr = nullptr;
    }
    
    Auto_ptr5& operator=(Auto_ptr5& a) = delete;
    // move assignment
    // transfer ownership of a.m_ptr to m_ptr
    Auto_ptr5& operator=(Auto_ptr5&& a)
    {
        if(&a == this)
            return *this;
        
        delete m_ptr;

        m_ptr = a.m_ptr;
        a.m_ptr = nullptr;

        return *this;
    }
    T& operator*()const {return *m_ptr;}
    T* operator->()const {return m_ptr;}
    bool isNull()const {return m_ptr == nullptr;}
};

class Resource{
public:
    Resource(){
        std::cout << "Resource acquired\n";
    }

    ~Resource(){
        std::cout << "Resource deleted\n";
    }

    void sayHi()const{
        std::cout << "Hi\n";
    }
};

// Auto_ptr3<Resource>generateResource()
// {
//     Auto_ptr3<Resource>ptr(new Resource);
//     //first resource acquired.
//     return ptr;
// }

Auto_ptr4<Resource>generateResource(){
    Auto_ptr4<Resource>res { new Resource};
    return res;//this return valeu will invoke the move constructor
}
void someFunction(){
    Auto_ptr1<Resource>ptr(new Resource());
    Auto_ptr1<Resource>ptr2(ptr);
    // int x;
    // std::cin >> x;
    // if(x == 0)
    //     return;
    
    // ptr->sayHi();
}
int main(){
    // someFunction();
    // Auto_ptr3 <Resource>mainres;
    // since its return by value, a copy to temporary object is made, so second acquired.
    // the local object is deleted.
    // main res creates a resource to make a deep copy
    // the temp variable loses its copy;
    // mainres loses its copy.
    // mainres = generateResource();

    Auto_ptr4 <Resource>mainres;
    mainres = generateResource();
    return 0;
}