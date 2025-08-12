
# 24.2 Basic Inheritance in C++

Inheritance in C++ takes place between classes. In an inheritance (is-a) relationship, the class being inherited from is called the **parent class**, **base class**, or **superclass**, and the class doing the inheriting is called the **child class**, **derived class**, or **subclass**.

- `class BaseballPlayer : public Person` : public inheritance.

# 24.3 Order of construction of derived classes

Derived is really two parts:
1. a Base part, and 
2. a Derived part. 
 
When C++ constructs derived objects, it does so in phases. First, the most-base class (at the top of the inheritance tree) is constructed. Then each child class is constructed in order, until the most-child class (at the bottom of the inheritance tree) is constructed last.


# 24.4 Constructors and initialization of the derived class

- When a derived class is called, it : 
1. Memory for derived is set aside (enough for both the Base and Derived portions)
2. The appropriate Derived constructor is called
3. **The Base object is constructed first using the appropriate Base constructor**. If no base constructor is specified, the default constructor will be used.
4. The member initializer list initializes variables
5. The body of the constructor executes
6. Control is returned to the caller
> Destructors are called in the reverse order of construction.


## Summary


When constructing a derived class, the derived class constructor is responsible for determining which base class constructor is called. If no base class constructor is specified, the default base class constructor will be used. In that case, if no default base class constructor can be found (or created by default), the compiler will display an error. The classes are then constructed in order from most base to most derived.



# 24.5 Inheritance and access specifiers

## Protected access specifier

The **protected** access specifier allows the class the member belongs to, friends, and derived classes to access the member. However, protected members are not accessible from outside the class.

- So `class Derived : public Base`
- Derived can access
	- Public members
	- Protected members
- Outside code can access
	- public members

>**Best Practice** : favor private over protected members

## Different kinds of inheritance, and their impact on access

```cpp
// Inherit from Base publicly
class Pub: public Base
{
};

// Inherit from Base protectedly
class Pro: protected Base
{
};

// Inherit from Base privately
class Pri: private Base
{
};

class Def: Base // Defaults to private inheritance
{
};
```

Keep in mind the following rules as we step through the examples:

- A class can always access its own (non-inherited) members.
- The public accesses the members of a class based on the access specifiers of the class it is accessing.
- A derived class accesses inherited members based on the access specifier inherited from the parent class. This varies depending on the access specifier and type of inheritance used.

## Public inheritance


| Access Specifier in base class | Access specifier when inherited publicly |
| ------------------------------ | ---------------------------------------- |
| Public                         | Public                                   |
| Protected                      | Protected                                |
| Private                        | Inaccessible                             |
>*Best practice* : Use public inheritance unless you have a specific reason to do otherwise.

# 24.7 Calling inherited functions and overriding behavior


# 24.9 Multiple inheritance

- **Multiple inheritance** enables a derived class to inherit members from more than one parent.

### Issues

1.  Ambiguity can result when multiple base classes contain a function with the same name. We can explicitly specify which function we want to call using scope resolution.
2. The *diamond problem* : when a class inherits from two classes which inherit from a single base class. 

>Best practice : Avoid multiple inheritance unless alternatives lead to more complexity.


## Summary

Inheritance allows us to model an is-a relationship between two objects. The object being inherited from is called the parent class, base class, or superclass. The object doing the inheriting is called the child class, derived class, or subclass.

When a derived class inherits from a base class, the derived class acquires all of the members of the base class.

When a derived class is constructed, the base portion of the class is constructed first, and then the derived portion is constructed. In more detail:

1. Memory for the derived class is set aside (enough for both the base and derived portions).
2. The appropriate derived class constructor is called.
3. The base class object is constructed first using the appropriate base class constructor. If no base class constructor is specified, the default constructor will be used.
4. The initialization list of the derived class initializes members of the derived class.
5. The body of the derived class constructor executes.
6. Control is returned to the caller.

Destruction happens in the opposite order, from most-derived to most-base class.

C++ has 3 access specifiers: public, private, and protected. The protected access specifier allows the class the member belongs to, friends, and derived classes to access protected members, but not the public.

Classes can inherit from another class publicly, privately, or protectedly. Classes almost always inherit publicly.

Here’s a table of all of the access specifier and inheritance types combinations:

|Access specifier in base class|Access specifier when inherited publicly|Access specifier when inherited privately|Access specifier when inherited protectedly|
|---|---|---|---|
|Public|Public|Private|Protected|
|Private|Inaccessible|Inaccessible|Inaccessible|
|Protected|Protected|Private|Protected|

Derived classes can add new functions, change the way functions that exist in the base class work in the derived class, change an inherited member’s access level, or hide functionality.

Multiple inheritance enables a derived class to inherit members from more than one parent. You should generally avoid multiple inheritance unless alternatives lead to more complexity.