
# 14.1-14.3

Just like structs, a **class** is a program-defined compound type that can have many member variables with different types.

Functions that belong to a class type are called **member functions**.

In other object-oriented languages (such as Java and C#), these are called **methods**. Although the term “method” is not used in C++, programmers who learned one of those other languages first may still use that term.

Member functions defined inside the class type definition are implicitly inline, so they will not cause violations of the one-definition rule if the class type definition is included into multiple code files.

The object that a member function is called on is often called **the implicit object**.


In C, structs only have data members, not member functions.

In C++, while designing classes, Bjarne Stroustrup spent some amount of time considering whether structs (which were inherited from C) should be granted the ability to have member functions. Upon consideration, he determined that they should.

### Best practice

Member functions can be used with both structs and classes.

However, structs should avoid defining constructor member functions, as doing so makes them a non-aggregate.


# 14.4 Const class objects and const member functions

## Modifying the data members of const objects is disallowed

Once a const class type object has been initialized, any attempt to modify the data members of the object is disallowed, as it would violate the const-ness of the object. This includes both changing member variables directly (if they are public), or calling member functions that set the value of member variables.

## Const objects may not call non-const member functions

- Even if the function is just print(), it is not allowed to be called.

## Const member functions

Making `print()` a const member function is easy -- we simply append the `const` keyword to the function prototype, after the parameter list, but before the function body:
### Key insight

A const member function may not: modify the implicit object, call non-const member functions.  
A const member function may: modify objects that aren’t the implicit object, call const member functions, call non-member functions.

## A const function can be called on a non-const object
### Best practice

A member function that does not (and will not ever) modify the state of the object should be made const, so that it can be called on both const and non-const objects.

We can also `not call a non-const member function on a const reference of the object`.
![[Pasted image 20250725115205.png]]

- Since the object is being treated as a const by the reference, it cannot call a non-const member-function.


# 14.5 Public and private members and access specifiers

## Member access

A similar concept applies to the members of a class type. Each member of a class type has a property called an **access level** that determines who can access that member.

C++ has three different access levels: _public_, _private_, and _protected_. In this lesson, we’ll cover the two commonly used access levels: public and private.

## Members of a struct are public by default

### Key Insight

The members of a struct are public by default. Public members can be accessed by other members of the class type, and by the public.

The term “the public” is used to refer to code that exists outside of the members of a given class type. This includes non-member functions, as well as the members of other class types.

## Members of a class are private by default

Members that have the _private_ access level are called _private members_. **Private members** are members of a class type that can only be accessed by other members of the same class.

`**A class with private members is no longer an aggregate, and therefore can no longer use aggregate initialization.**`

## Naming private member variables

### Best practice

Consider naming your private data members starting with an “m_” prefix to help distinguish them from the names of local variables, function parameters, and member functions.

Public members of classes may also follow this convention if desired. However, the public members of structs typically do not use this prefix since structs generally do not have many member functions (if any)

## Access level summary

![[Pasted image 20250725122025.png]]

### Best practice

Classes should generally make member variables private (or protected), and member functions public.

Structs should generally avoid using access specifiers (all members will default to public).


## Access levels work on a per-class basis

One nuance of C++ access levels that is often missed or misunderstood is that access to members is defined on a per-class basis, not on a per-object basis.

You already know that a member function can directly access private members (of the implicit object). However, because access levels are per-class, not per-object, a member function can also directly access the private members of **ANY** other object of the same class type that is in scope.

- So a public method called `kisses(Person& p)` of a class `Person` can access the private data field `m_name` of any `Person object` not just the object it is part of .
- So `p.m_name` is valid inside of `kisses()`.

![[Pasted image 20250725122545.png]]


# 14.6 Access functions

An **access function** is a trivial public member function whose job is to retrieve or change the value of a private member variable.

Access functions come in two flavors: getters and setters. **Getters** (also sometimes called **accessors**) are public member functions that return the value of a private member variable. **Setters** (also sometimes called **mutators**) are public member functions that set the value of a private member variable.

- Getters are usually made const, so they can be called on both const and non-const objects. 
- Setters should be non-const, so they can modify the data members.


# 14.7 Member functions and returning references to data members

## Returning data members by lvalue references

- As making copies and returning by value can by expensive, we can return by reference.
- Data members have the same lifetime as the object containing them. Since member functions are always called on an object, and that object must exist in the scope of the caller, it is generally safe for a member function to return a data member by (const) lvalue reference (as the member being returned by reference will still exist in the scope of the caller when the function returns).

### Key insight

It is okay to return a (const) lvalue reference to a data member. The implicit object (containing the data member) still exists in the scope of the caller after the function returns, so any returned references will be valid.

## Rvalue implicit objects and return by reference

![[Pasted image 20250725124349.png]]
### Key insight

The evaluation of a full expression ends _after_ any uses of that full expression as an initializer. This allows objects to be initialized with an rvalue of the same type (as the rvalue won’t be destroyed until after initialization occurs).

### Best practice

Prefer to use the return value of a member function that returns by reference immediately, to avoid issues with dangling references when the implicit object is an rvalue.

## Do not return non-const references to private data members

Because a reference acts just like the object being referenced, a member function that returns a non-const reference provides direct access to that member (even if the member is private).

## Const member functions can’t return non-const references to data members

A const member function is not allowed to return a non-const reference to members. This makes sense -- a const member function is not allowed to modify the state of the object, nor is it allowed to call functions that would modify the state of the object. It should not be doing anything that might lead to the modification of the object.

If a const member function was allowed to return a non-const reference to a member, it would be handing the caller a way to directly modify that member. This violates the intent of a const member function.


# 14.8 Encapsulation

- The **interface** of a class type (also called a **class interface**) defines how a user of the class type will interact with objects of the class type. Because only public members can be accessed from outside of the class type, the public members of a class type form its interface. For this reason, an interface composed of public members is sometimes called a **public interface**.
- The **implementation** of a class type consists of the code that actually makes the class behave as intended. This includes both the member variables that store data, and the bodies of the member functions that contain the program logic and manipulate the member variables.

## Best practice

Declare public members first, protected members next, and private members last. This spotlights the public interface and de-emphasizes implementation details.


# 14.9 Intro to constructors

A **constructor** is a special member function that is automatically called after a non-aggregate class type object is created.

### Key insight

- Many new programmers are confused about whether constructors create the objects or not. They do not -- the compiler sets up the memory allocation for the object prior to the constructor call. The constructor is then called on the uninitialized object.

- However, if a matching constructor cannot be found for a set of initializers, the compiler will error. So while constructors don’t create objects, the lack of a matching constructor will prevent creation of an object.


# 14.10 Constructor member initializer lists

## Member initialization order

- the members in member initializer list are **always** `initialized in the order they are defined inside the class`, **not** in the order they're defined in the member list
### Best Practice

Member variables in a member initializer list should be listed in order that they are defined in the class.

Prefer using the member initializer list to initialize your members over assigning values in the body of the constructor.


# 14.11 Default constructors and default arguments

A **default constructor** is a constructor that accepts no arguments. Typically, this is a constructor that has been defined with no parameters.

If a class type has a default constructor, both value initialization and default initialization will call the default constructor. Thus, for such a class such as the `Foo` class in the example above, the following are essentially equivalent:

- Prefer `value initialization` over default initialization for all class types.

A class should only have one default constructor. If more than one default constructor is provided, the compiler will be unable to disambiguate which should be used

## An implicit default constructor

If a non-aggregate class type object has no user-declared constructors, the compiler will generate a public default constructor (so that the class can be value or default initialized). This constructor is called an **implicit default constructor**.

## Best practice

Prefer an explicitly defaulted default constructor (`= default`) over a default constructor with an empty body.

## Explicitly defaulted default constructor vs empty user-defined constructor

1. When value initializing a class, if the class has a user-defined default constructor, the object will be default initialized. However, if the class has a default constructor that is not user-provided (that is, a default constructor that is either implicitly defined, or defined using `= default`), the object will be zero-initialized before being default initialized.

# 14.12 Delegating constructors

If you have multiple constructors, consider whether you can use delegating constructors to reduce duplicate code.


# 14.13 Temporary class objects

Read through.

# 14.14 Intro to copy constructor


A **copy constructor** is a constructor that is used to initialize an object with an existing object of the same type. After the copy constructor executes, the newly created object should be a copy of the object passed in as the initializer.

If you do not provide a copy constructor for your classes, C++ will create a public **implicit copy constructor** for you. In the above example, the statement `Fraction fCopy { f };` is invoking the implicit copy constructor to initialize `fCopy` with `f`.

### A reminder

Access controls work on a per-class basis (not a per-object basis). This means the member functions of a class can access the private members of any class object of the same type (not just the implicit object).

We use that to our advantage in the `Fraction` copy constructor above in order to directly access the private members of the `fraction` parameter. Otherwise, we would have no way to access those members directly (without adding access functions, which we might not want to do).

### Best Practice

- Copy constructors should have no side effects beyond copying.
- Prefer the implicit copy constructor, unless you have a specific reason to create your own.
- If you write your own copy constructor, the parameter should be a const lvalue reference.

When we pass by value : copy constructor is called to copy the arguments to parameter objects.

Similarly, when we return by value, we create a temp object by copy constructor, and suppose we use that in the copy constructor of another object, copy constructor is again called.

## Using `= delete` to prevent copies

Occasionally we run into cases where we do not want objects of a certain class to be copyable. We can prevent this by marking the copy constructor function as deleted, using the `= delete` syntax:

## Some extra points

The **rule of three** is a well known C++ principle that states that if a class requires a user-defined copy constructor, destructor, or copy assignment operator, then it probably requires all three. In C++11, this was expanded to the **rule of five**, which adds the move constructor and move assignment operator to the list.

Not following the rule of three/rule of five is likely to lead to malfunctioning code. We’ll revisit the rule of three and rule of five when we cover dynamic memory allocation.


#### Q : In the lesson above, we noted that the parameter for a copy constructor must be a (const) reference. Why aren’t we allowed to use pass by value?

When we pass a class type argument by value, the copy constructor is implicitly invoked to copy the argument into the parameter.

If the copy constructor used pass by value, the copy constructor would need to call itself to copy the initializer argument into the copy constructor parameter. But that call to the copy constructor would also be pass by value, so the copy constructor would be invoked again to copy the argument into the function parameter. This would lead to an infinite chain of calls to the copy constructor.



# 14.15 Class Initialization and copy epsilon

## Copy elision

 **Copy elision** is a compiler optimization technique that allows the compiler to remove unnecessary copying of objects. In other words, in cases where the compiler would normally call a copy constructor, the compiler is free to rewrite the code to avoid the call to the copy constructor altogether. When the compiler optimizes away a call to the copy constructor, we say the constructor has been **elided**.


# 14.16 Converting constructors

A constructor that can be used to perform an implicit conversion is called a **converting constructor**. By default, all constructors are converting constructors.

- Only one user-defined conversion may be applied to perform an implicit conversion.
- An implicit conversion can be trivially converted into an explicit definition by using direct list initialization (or direct initialization).

## The explicit keyword

To address such issues, we can use the **explicit** keyword to tell the compiler that a constructor should not be used as a converting constructor.

Making a constructor `explicit` has two notable consequences:

- An explicit constructor cannot be used to do copy initialization or copy list initialization.
- An explicit constructor cannot be used to do implicit conversions (since this uses copy initialization or copy list initialization).


# 14.7 Constexpr aggregates and classes

## Constexpr member functions

Just like non-member functions, member functions can be made constexpr via use of the `constexpr` keyword. Constexpr member functions can be evaluated at either compile-time or runtime.

### Nomenclature

A literal and a literal type are distinct (but related) things. A literal is a constexpr value that is inserted into the source code. A literal type is a type that can be used as the type of a constexpr value. A literal always has a literal type. However, a value or object with a literal type need not be a literal.

The definition of a literal type is complex, and a summary can be found on [cppreference](https://en.cppreference.com/w/cpp/named_req/LiteralType). However, it’s worth noting that literal types include:

- Scalar types (those holding a single value, such as fundamental types and pointers)
- Reference types
- Most aggregates
- Classes that have a constexpr constructor

Since initially we didn't have constexpr constructor, our `constexpr Pair p { 5, 6 }` program didnt compile.
### Best practice

If you want your class to be able to be evaluated at compile-time, make your member functions and constructor constexpr.



- TO MUCH CONSTNESS, JUST READ EXAMPLES.

### Summary : 

- In **procedural programming**, the focus is on creating “procedures” (which in C++ are called functions) that implement our program logic. We pass data objects to these functions, those functions perform operations on the data, and then potentially return a result to be used by the caller.

- With **Object-oriented programming** (often abbreviated as OOP), the focus is on creating program-defined data types that contain both properties and a set of well-defined behaviors.

- A **class invariant** is a condition that must be true throughout the lifetime of an object in order for the object to remain in a valid state. An object that has a violated class invariant is said to be in an **invalid state**, and unexpected or undefined behavior may result from further use of that object.

- A **class** is a program-defined compound type that bundles both data and functions that work on that data.

- Functions that belong to a class type are called **member functions**. The object that a member function is called on is often called the **implicit object**. Functions that are not member functions are called **non-member functions** to distinguish them from member functions. If your class type has no data members, prefer using a namespace instead.

- A **const member function** is a member function that guarantees it will not modify the object or call any non-const member functions (as they may modify the object). A member function that does not (and will not ever) modify the state of the object should be made const, so that it can be called on both non-const and const objects.

- Each member of a class type has a property called an **access level** that determines who can access that member. The access level system is sometimes informally called **access controls**. Access levels are defined on a per-class basis, not on a per-object basis.

- **Public members** are members of a class type that do not have any restrictions on how they can be accessed. Public members can be accessed by anyone (as long as they are in scope). This includes other members of the same class. Public members can also be accessed by **the public**, which is what we call code that exists outside the members of a given class type. Examples of the public include non-member functions, as well as the members of other class types.

- By default, all members of a struct are public members.

- **Private members** are members of a class type that can only be accessed by other members of the same class.

- By default, the members of a class are private. A class with private members is no longer an aggregate, and therefore can no longer use aggregate initialization. Consider naming your private members starting with an “m_” prefix to help distinguish them from the names of local variables, function parameters, and member functions.

- We can explicitly set the access level of our members by using an **access specifier**. Structs should generally avoid using access specifiers so all members default to public.

- An **access function** is a trivial public member function whose job is to retrieve or change the value of a private member variable. Access functions come in two flavors: getters and setters. **Getters** (also sometimes called **accessors**) are public member functions that return the value of a private member variable. **Setters** (also sometimes called **mutators**) are public member functions that set the value of a private member variable.

- The **interface** of a class type defines how a user of the class type will interact with objects of the class type. Because only public members can be accessed from outside of the class type, the public members of a class type form its interface. For this reason, an interface composed of public members is sometimes called a **public interface**.

- The **implementation** of a class type consists of the code that actually makes the class behave as intended. This includes both the member variables that store data, and the bodies of the member functions that contain the program logic and manipulate the member variables.

- In programming, **data hiding** (also called **information hiding** or **data abstraction**) is a technique used to enforce the separation of interface and implementation by hiding the implementation of a program-defined data type from users.

- The term **encapsulation** is also sometimes used to refer to data hiding. However, this term is also used to refer to the bundling of data and functions together (without regard for access controls), so its use can be ambiguous.

- When defining a class, prefer to declare your public members first and your private members last. This spotlights the public interface and de-emphasizes implementation details.

- A **constructor** is a special member function that is used to initialize class type objects. A matching constructor must be found in order to create a non-aggregate class type object.

- A **Member initializer list** allows you to initialize your member variables from within a constructor. Member variables in a member initializer list should be listed in order that they are defined in the class. Prefer using the member initializer list to initialize your members over assigning values in the body of the constructor.

- A constructor that takes no parameters (or has all default parameters) is called a **default constructor**. The default constructor is used if no initialization values are provided by the user. If a non-aggregate class type object has no user-declared constructors, the compiler will generate a default constructor (so that the class can be value or default initialized). This constructor is called an **implicit default constructor**.

- Constructors are allowed to delegate initialization to another constructor from the same class type. This process is sometimes called **constructor chaining** and such constructors are called **delegating constructors**. Constructors can delegate or initialize, but not both.

- A **temporary object** (sometimes called an **anonymous object** or an **unnamed object**) is an object that has no name and exists only for the duration of a single expression.

- A **copy constructor** is a constructor that is used to initialize an object with an existing object of the same type. If you do not provide a copy constructor for your classes, C++ will create a public **implicit copy constructor** for you that does memberwise initialization.

- The **as-if rule** says that the compiler can modify a program however it likes in order to produce more optimized code, so long as those modifications do not affect a program’s “observable behavior”. One exception to the as-if rule is copy elision. **Copy elision** is a compiler optimization technique that allows the compiler to remove unnecessary copying of objects. When the compiler optimizes away a call to the copy constructor, we say the constructor has been **elided**.

- A function that we’ve written to convert a value to or from a program-defined type is called a **user-defined conversion**. A constructor that can be used to perform an implicit conversion is called a **converting constructor**. By default, all constructors are converting constructors.

- We can use the **explicit** keyword to tell the compiler that a constructor should not be used as a converting constructor. Such a constructor can not be used to do copy initialization or copy list initialization, nor can it be used to do implicit conversions.

- Make any constructor that accepts a single argument explicit by default. If an implicit conversion between types is both semantically equivalent and performant (such as a conversion from `std::string` to `std::string_view`), you can consider making the constructor non-explicit. Do not make copy or move constructors explicit, as these do not perform conversions.

- Member functions (including constructors) may be constexpr. As of C++14, constexpr member functions are not implicitly const.