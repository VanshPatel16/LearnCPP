
# 15.1 The hidden "this" pointer and member function chaining

Inside every member function, the keyword **this** is a const pointer that holds the address of the current implicit object.

Although the call to function `setID(2)` looks like it only has one argument, it actually has two! When compiled, the compiler rewrites the expression `simple.setID(2);` as follows:

`Simple::setID(&simple, 2);`// note that simple has been changed from an object prefix to a function argument!

```cpp
static void setID(Simple* const this, int id) { this->m_id = id; }
```

All non-static member functions have a `this` const pointer that holds the address of the implicit object.

New programmers are sometimes confused about how many `this` pointers exist. Each member function has a single `this` pointer parameter that points to the implicit object.


## Method chaining

- returning `*this`

```cpp
#include <iostream>

int main()
{
    Calc calc{};
    calc.add(5).sub(3).mult(4); // method chaining

    std::cout << calc.getValue() << '\n';

    return 0;
}
```

- Achieved by doing  : 
```cpp
class Calc
{
private:
    int m_value{};

public:
    Calc& add(int value) { m_value += value; return *this; }
    Calc& sub(int value) { m_value -= value; return *this; }
    Calc& mult(int value) { m_value *= value; return *this; }

    int getValue() const { return m_value; }
};
```

## Resetting a class back to default state

The best way to reset a class back to a default state is to create a `reset()` member function, have that function create a new object (using the default constructor), and then assign that new object to the current implicit object, like this:

```cpp
void reset()
{
    *this = {}; // value initialize a new object and overwrite the implicit object
}
```


# 15.2 Classes and header files

### Best practice

Prefer to put your class definitions in a header file with the same name as the class. Trivial member functions (such as access functions, constructors with empty bodies, etc…) can be defined inside the class definition.

Prefer to define non-trivial member functions in a source file with the same name as the class.

## Key insight

Functions defined inside the class definition are implicitly inline, which allows them to be `#included` into multiple code files without violating the ODR.

Functions defined outside the class definition are not implicitly inline. They can be made inline by using the `inline` keyword.



# 15.3 Nested types

- Lite

# 15.4 Intro to Destructors

 Classes have another type of special member function that is called automatically when an object of a non-aggregate class type is destroyed. This function is called a **destructor**. Destructors are designed to allow a class to do any necessary clean up before an object of the class is destroyed.
### Destructor naming

Like constructors, destructors have specific naming rules:

1. The destructor must have the same name as the class, preceded by a tilde (~).
2. The destructor can not take arguments.
3. The destructor has no return type.

A class can only have a single destructor.

Generally you should not call a destructor explicitly (as it will be called automatically when the object is destroyed), since there are rarely cases where you’d want to clean up an object more than once.

Destructors may safely call other member functions since the object isn’t destroyed until after the destructor executes.


# 15.5 Class templates with member functions

- Just do the Triad problem on your own.

# 15.6 Static member variables

- Unlike normal member variables, **static member variables** are shared by all objects of the class. 
- Static variables exist even if there exists no instantiation of the class.

### Key insight

Static members are global variables that live inside the scope region of the class.

### Best practice

Access static members using the class name and the scope resolution operator (::).

## Defining and initializing static member variables

When we declare a static member variable inside a class type, we’re telling the compiler about the existence of a static member variable, but not actually defining it (much like a forward declaration). Because static member variables are essentially global variables, you must explicitly define (and optionally initialize) the static member outside of the class, in the global scope.

```cpp
int Something::s_value{ 1 };
```
- where `s_value` is a static variable in the class `Something`.

#### Note : 
- static member variables are not subjected to access controls.
- `public:` or `private` does NOT matter.

## Initialization of static member variables inside the class definition

1. When the static member is a constant integral type (which includes `char` and `bool`) or a const enum, the static member can be initialized inside the class definition
	```cpp
	class Whatever{
	public:
		static const int s_value { 4 };
	};
	```

#### Best Practice

Make your static members `inline` or `constexpr` so they can be initialized inside the class definition.

Static member variables are also useful when the class needs to utilize a lookup table (e.g. an array used to store a set of pre-calculated values). By making the lookup table static, only one copy exists for all objects, rather than making a copy for each object instantiated. This can save substantial amounts of memory.


# 15.7 Static member functions

- We saw that we could access public static member variables like
- `Something::s_value`
- But what if we want them to be private ? 
- We'd need a function to access them.
- But if the function is a normal public accessor method, `we'd need to instantiate the class to access the variable`.

## Static member functions

- They're not associated to a single object, they can be accessed as 
- `Something::do()`


### Static member functions have no `this` pointer

- makes sense, as `this` pointer points to the object that the method is working on. BUT, since `static` methods dont belong to an object, it doesn't have a `this` pointer.
- static member functions can access `other static member variables and functions` but **NOT** `non-static members`, as static member functions dont have an object to work with.

# 15.8 Friend non-member functions

A **friend declaration** (using the `friend` keyword) can be used to tell the compiler that some other class or function is now a friend. In C++, a **friend** is a class or function (member or non-member) that has been granted full access to the private and protected members of another class. In this way, a class can selectively give other classes or functions full access to their members without impacting anything else.

### Key Insight

Friendship is always granted by the class whose members will be accessed (not by the class or function desiring access). Between access controls and granting friendship, a class always retains the ability to control who can access its members.

## Friend non-member functions

A **friend function** is a function (member or non-member) that can access the private and protected members of a class as though it were a member of that class. In all other regards, the friend function is a normal function.

## Defining a friend non-member inside a class

- Though a `friend` function may be defined inside inside the class, it is a `non-member function`, so we need not access it using the scope resolution operator on the ClassName.

## Multiple friends

- A function can have multiple friend classes.
- example `printWeather(const Temperature& T,const Humidity& H)` will access the private member variables of both `Temperature` and `Humidity`, so it'll be a friend of both.

### Best practice

A friend function should prefer to use the class interface over direct access whenever possible.

Prefer to implement a function as a non-friend when possible and reasonable.


# 15.9 Friend classes and friend member functions

## Friend classes

A **friend class** is a class that can access the private and protected members of another class.

```cpp
class Storage{
	friend class Display;
};

class Display{

};

```

- Here `Display` is a `friend class` of `Storage` and can access the private members.
- `Friendship is *non-mutual*`
- `Friendship is not-transitive` : classes derived from B will not be friend to A if B is a friend of A.

## Friend member functions

- Instead of making a full class friend, we can also make a member function of another class friend.

- If that’s a bit confusing, see the comments in the program above. The key points are that a class forward declaration satisfies references to the class. However, accessing members of a class requires that the compiler have seen the full class definition.