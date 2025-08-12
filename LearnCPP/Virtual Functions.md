

# 25.1 — Pointers and references to the base class of derived objects

- We can create l-value references to Derived object while using the type Base&.
- `Base& rBase { derived }` is legal.
- `Base* pBase { &derived }` is also, legal.

>These variables cannot see Derived member functions

## 25.2 Virtual functions and polymorphism

A **virtual function** is a special type of member function that, when called, resolves to the most-derived version of the function for the actual type of the object being referenced or pointed to.

A derived function is considered a match if it has the same signature (name, parameter types, and whether it is const) and return type as the base version of the function. Such functions are called **overrides**.

>Note that virtual function resolution only works when a virtual member function is called through a pointer or reference to a class type object. This works because the compiler can differentiate the type of the pointer or reference from the type of the object being pointed to or referenced. 

## Polymorphism

**Polymorphism** refers to the ability of an entity to have multiple forms (the term “polymorphism” literally means “many forms”).

1. **Compile-time polymorphism** refers to forms of polymorphism that are resolved by the compiler. These include function overload resolution, as well as template resolution.
2. **Runtime polymorphism** refers to forms of polymorphism that are resolved at runtime. This includes virtual function resolution.

>Best practice : Never call virtual functions from constructors or destructors.



# 25.3 The override and final specifiers, and covariant return types

>**Best practice** : Use the virtual keyword on virtual functions in a base class. Use the override specifier (but not the virtual keyword) on override functions in derived classes. This includes virtual destructors.
>**Rule** : If a member function is both `const` and an `override`, the `const` must be listed first. `const override` is correct, `override const` is not.

## Final specifier

- Stops from being overidden.

# 25.4 Virtual destructors, virtual assignment and overriding virtualization

## Virtual destructors

>You should always make your destructors  virtual if you're dealing with inheritance.

>Whenever you are dealing with inheritance, you should make any explicit destructors virtual.

- If you intend your class to be inherited from, make sure your destructor is virtual and public.
- If you do not intend your class to be inherited from, mark your class as final. This will prevent other classes from inheriting from it in the first place, without imposing any other use restrictions on the class itself.


# 25.5 Early binding and late binding

- Optional but quick read.

# 25.6 The virtual table

>The **virtual table** is a lookup table of functions used to resolve function calls in a dynamic/late binding manner. The virtual table sometimes goes by other names, such as “vtable”, “virtual function table”, “virtual method table”, or “dispatch table”. In C++, virtual function resolution is sometimes called **dynamic dispatch**.

- Every class that uses virtual functions (or is derived from a class using them) has a corresponding vtable.
- This table is simply a `static array` that compiler sets at runtime.
- A virtual table contains one entry for each virtual function that can be called by objects of the class. Each entry in this table is simply a function pointer that points to the most-derived function accessible by that class.

- Compiler also adds a hidden pointer that is a member of the base class `*__vptr` 
- It is set when a class object is created so that it points to the vtable for that class.
- It is inherited by derived classes.

When a class object is created, `*__vptr` is set to point to the virtual table for that class. For example, when an object of type Base is created, `*__vptr` is set to point to the virtual table for Base. When objects of type D1 or D2 are constructed, `*__vptr` is set to point to the virtual table for D1 or D2 respectively.

![[Pasted image 20250729090211.png]]

# 25.7 Pure virtual functions, abstract base classes, and interface classes

A **pure virtual function** (or **abstract function**) that has no body at all! A pure virtual function simply acts as a placeholder that is meant to be redefined by derived classes.

When we add a pure virtual function to our class, we are effectively saying, “it is up to the derived classes to implement this function”.


1. Any class with one or more pure virtual functions becomes an **abstract base class**. It cannot be instantiated.
2. Any derived class must define a body for this function, or that derived class will be considered base class as well.


# 25.8 Virtual base class

- Advanced topic, can be skimmed

- The diamond problem base is inherited by 2 classes which are inherited by 1 class, adding the `virtual` keyword in the inheritance line solves this.
- This case allows the lowest class to call constructor of the base class directly.

# 25.9 Object slicing 

- What happens when we create a base class by assigning a derived class to it `Base b { derived }`. The base class only copies the members that are common to them both.

# 25.10 Dynamic casting

- Read it. not much to write.


# Summary

- C++ allows you to set base class pointers and references to a derived object. This is useful when we want to write a function or array that can work with any type of object derived from a base class.

- Without virtual functions, base class pointers and references to a derived class will only have access to base class member variables and versions of functions.

- A virtual function is a special type of function that resolves to the most-derived version of the function (called an override) that exists between the base and derived class. To be considered an override, the derived class function must have the same signature and return type as the virtual base class function. The one exception is for covariant return types, which allow an override to return a pointer or reference to a derived class if the base class function returns a pointer or reference to the base class.

- A function that is intended to be an override should use the override specifier to ensure that it is actually an override.

- The final specifier can be used to prevent overrides of a function or inheritance from a class.

- If you intend to use inheritance, you should make your destructor virtual, so the proper destructor is called if a pointer to the base class is deleted.

- You can ignore virtual resolution by using the scope resolution operator to directly specify which class’s version of the function you want: e.g. `base.Base::getName()`.

- Early binding occurs when the compiler encounters a direct function call. The compiler or linker can resolve these function calls directly. Late binding occurs when a function pointer is called. In these cases, which function will be called can not be resolved until runtime. Virtual functions use late binding and a virtual table to determine which version of the function to call.

- Using virtual functions has a cost: virtual functions take longer to call, and the necessity of the virtual table increases the size of every object containing a virtual function by one pointer.

- A virtual function can be made pure virtual/abstract by adding “= 0” to the end of the virtual function prototype. A class containing a pure virtual function is called an abstract class, and can not be instantiated. A class that inherits pure virtual functions must concretely define them or it will also be considered abstract. Pure virtual functions can have a body, but they are still considered abstract.

- An interface class is one with no member variables and all pure virtual functions. These are often named starting with a capital I.

- A virtual base class is a base class that is only included once, no matter how many times it is inherited by an object.

- When a derived class is assigned to a base class object, the base class only receives a copy of the base portion of the derived class. This is called object slicing.

- Dynamic casting can be used to convert a pointer to a base class object into a pointer to a derived class object. This is called downcasting. A failed conversion will return a null pointer.

- The easiest way to overload operator<< for inherited classes is to write an overloaded operator<< for the most-base class, and then call a virtual member function to do the printing.