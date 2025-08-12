
# 12.1 Intro to compound data types 

C++ supports the following compound types:

- Functions
- C-style Arrays
- Pointer types:
    - Pointer to object
    - Pointer to function
- Pointer to member types:
    - Pointer to data member
    - Pointer to member function
- Reference types:
    - L-value references
    - R-value references
- Enumerated types:
    - Unscoped enumerations
    - Scoped enumerations
- Class types:
    - Structs
    - Classes
    - Unions


# 12.2 Value categories (lvalues and rvalues)

All expressions have 2 properties :
1. Type
2. Value category

- Type of an expression is equivalent to the type of the value, object, or function that results from the evaluated expression.
- Value category of an expression indicates whether an expression resolves to a value, a function, or an object of some kind.

## Lvalue and Rvalue expressions

- **lvalue** : is an expression that evaluates to and identifiable object of function (or bit-field).
	- An entity that has an identity can be differentiated from other similar entities. Entities with identities can be accessed via an identifier, reference, or pointer, and typically have a lifetime longer than a single expression or statement.]
- `int x { 5 }` . `x` is an lvalue expression as it evaluates to a variable `x` (which has an identifier).
	- **modifiable lvalue** : is a lvalue whose value can be modified.
	- **non-modifiable lvalue** : is an lvalue whose value can't be modified (because its constexpr or const).
- **rvalue** : is an expression that is NOT an lvalue. rvalue evaluates to a value. 
	- Commonly seen rvalues are literals (except C-stype string literals, which are lvalues) and then return value of functions and operators that return by value. They arent identifiable, they only exist in the scope of the expression of which they are a part of.
- *Insights* : 
	- Lvalue expressions evaluate to an identifiable object.  
	- Rvalue expressions evaluate to a value.


## Value categories and operators

- Unless otherwise specified, operators expect their operands to be rvalues.

- Now we can answer the question about why `x = 5` is valid but `5 = x` is not: an assignment operation requires its left operand to be a modifiable lvalue expression. The latter assignment (`5 = x`) fails because the left operand expression `5` is an rvalue, not a modifiable lvalue.

- In cases where an rvalue is expected but an lvalue is provided, the lvalue will undergo an lvalue-to-rvalue conversion so that it can be used in such contexts. This basically means the lvalue is evaluated to produce its value, which is an rvalue.
	- eg. `x = y` where both `x` and `y` are int variables.
	- In case where rvalue is expected but lvalue is provided, the lvalue will undergo lvalue -> rvalue conversion.
- An lvalue will implicitly convert to an rvalue. This means an lvalue can be used anywhere an rvalue is expected.  An rvalue, on the other hand, will not implicitly convert to an lvalue.


## How to differentiate b/w lvalues and rvalues

A rule of thumb to identify lvalue and rvalue expressions:

- Lvalue expressions are those that evaluate to functions or identifiable objects (including variables) that persist beyond the end of the expression.
- Rvalue expressions are those that evaluate to values, including literals and temporary objects that do not persist beyond the end of the expression.

***Unlike the other literals (which are rvalues), a C-style string literal is an lvalue because C-style strings (which are C-style arrays) decay to a pointer. The decay process only works if the array is an lvalue (and thus has an address that can be stored in the pointer). C++ inherited this for backwards compatibility.***

**`x++` is rvalue. `++x` is lvalue.**



# 12.3 Lvalue references 


An **lvalue reference** (commonly just called a “reference” since prior to C++11 there was only one type of reference) acts as an alias for an existing lvalue (such as a variable).

A type that specifies a reference (e.g. `int&`) is called a **reference type**. The type that can be referenced (e.g. `int`) is called the **referenced type**.

An **lvalue reference variable** is a variable that acts as a reference to an lvalue (usually another variable).

- the ampersand in this context does not mean “address of”, it means “lvalue reference to”.
- `int& ref { x }` is an lvalue reference to x.

## Reference initialization

Much like constants, all references must be initialized. References are initialized using a form of initialization called **reference initialization**.

When a reference is initialized with an object (or function), we say it is **bound** to that object (or function). The process by which such a reference is bound is called **reference binding**. The object (or function) being referenced is sometimes called the **referent**.

Non-const lvalue references can only be bound to a _modifiable_ lvalue.
- `int& ref{ 0 }` does NOT work, since 0 is rvalue.

## Reference will (usually) only bind to its referenced type

If you try to bind a reference to an object that does not match its referenced type, the compiler will try to implicitly convert the object to the referenced type and then bind the reference to that.

Since the result of a conversion is an rvalue, and a non-const lvalue reference can’t bind to an rvalue, trying to bind a non-const lvalue reference to an object that does not match its referenced type will result in a compilation error.

```
double d {6.0}
int x {6}
int &invalidRef {d} narrowing doesnt occur in list init.
int &invalidRef2 {6} non-const lvalue reference cannot bind to rvalue (as a result of type conversion).
```

## References cannot be reseated

Once initialized, a reference in C++ cannot be **reseated**, meaning it cannot be changed to reference another object.

## Reference scope and duration

Same scoping and duration rules as normal variables.


## References and referents have independent lifetimes

With one exception (that we’ll cover next lesson), the lifetime of a reference and the lifetime of its referent are independent. In other words, both of the following are true:

- A reference can be destroyed before the object it is referencing.
- The object being referenced can be destroyed before the reference.

When a reference is destroyed before the referent, the referent is not impacted.

When an object being referenced is destroyed before a reference to it, the reference is left referencing an object that no longer exists. Such a reference is called a **dangling reference**. Accessing a dangling reference leads to undefined behavior.

## References aren't objects 

Perhaps surprisingly, references are not objects in C++. A reference is not required to exist or occupy storage. If possible, the compiler will optimize references away by replacing all occurrences of a reference with the referent. However, this isn’t always possible, and in such cases, references may require storage.

This also means that the term “reference variable” is a bit of a misnomer, as variables are objects with a name, and references aren’t objects.

Because references aren’t objects, they can’t be used anywhere an object is required (e.g. you can’t have a reference to a reference, since an lvalue reference must reference an identifiable object). In cases where you need a reference that is an object or a reference that can be reseated, `std::reference_wrapper` provides a solution.

```
int var{}
int& ref1{var}
int& ref2 {ref1}
```

- here ref2 is not a reference to ref1, ref to a ref is not allowed. ref2 is just a reference to var, like ref1.


# 12.4 Lvalue references to const

- We can bind const reference to a modifiable value, it will allow us to change value through the object's identifier but not through reference's identifier.
- Favor `lvalue references to const` over `lvalue references to non-const` unless you need to modify the object being referenced.

## Lvalue references to const with an rvalue

- `const int& ref { 5 }` works. Here a temporary object is created and ref is bound to it.

## Initializing an lvalue reference to const with a value of a different type

Lvalue references to const can even bind to values of a different type, so long as those values can be implicitly converted to the reference typ

- `const double& r1 { 5 }` a temporary double initialized with value 5 is created and r1 is binds to it.
- `char c { 'a' }` and then `const int& r2 { c } `
- temporary int initialized with value 'a', r2 binds to it.
- *Warning* : a NEW temp object is created when the compiler has to covert object of one type to the other.

```
short bombs {1}

const int& you {bombs}
--bombs

if (you){
	std:: cout << "Bombs away! \n";
}
```

Here a new temp const int object with value 1 is created to initialize `you` . So decrementing bombs doesn't affect `you`.

## Const references bound to temporary objects extend the lifetime of the temporary object

To avoid dangling references in such cases, C++ has a special rule: When a const lvalue reference is _directly_ bound to a temporary object, the lifetime of the temporary object is extended to match the lifetime of the reference.

_Key Insights_
- Lvalue references can only bind to modifiable lvalues.

- Lvalue references to const can bind to modifiable lvalues, non-modifiable lvalues, and rvalues. This makes them a much more flexible type of reference.

## Constexpr lvalue references 

When applied to a reference, `constexpr` allows the reference to be used in a constant expression. Constexpr references have a particular limitation: *they can only be bound to objects with static duration* (either globals or static locals). This is because the compiler knows where static objects will be instantiated in memory, so it can treat that address as a compile-time constant.

`A constexpr reference cannot bind to a (non-static) local variable. This is because the address of local variables is not known until the function they are defined within is actually called.`



# 12.5 Pass by lvalue reference

Lite. Its just pass by reference explained.

# 12.6 Pass by const lvalue reference

Unlike a reference to non-const (which can only bind to modifiable lvalues), a reference to const can bind to modifiable lvalues, non-modifiable lvalues, and rvalues. Therefore, if we make a reference parameter const, then it will be able to bind to any type of argument:

- Passing by const reference offers the same primary benefit as pass by non-const reference (avoiding making a copy of the argument), while also guaranteeing that the function can _not_ change the value being referenced.

- With pass by reference, ensure the type of the argument matches the type of the reference, or it will result in an unexpected (and possibly expensive) conversion.
- _Best practice_ : As a rule of thumb, pass fundamental types by value and class types by const reference. If you aren’t sure what to do, pass by const reference, as you’re less likely to encounter unexpected behavior.


## Cost of pass by value vs pass by reference

Not all class types need to be passed by reference (such as `std::string_view`, which is normally passed by value).

1. First, we need to consider the cost of initializing the function parameter. With pass by value, initialization means making a copy. The cost of copying an object is generally proportional to two things:

	- The size of the object. Objects that use more memory take more time to copy.
	- Any additional setup costs. Some class types do additional setup when they are instantiated (e.g. such as opening a file or database, or allocating a certain amount of dynamic memory to hold an object of a variable size). These setup costs must be paid each time an object is copied.

2. Second, we need to consider the cost of using the function parameter. When setting up a function call, the compiler may be able to optimize by placing a reference or copy of a passed-by-value argument (if it is small in size) into a CPU register (which is fast to access) rather than into RAM (which is slower to access).

	- Each time a value parameter is used, the running program can directly access the storage location (CPU register or RAM) of the copied argument. However, when a reference parameter is used, there is usually an extra step. The running program must first directly access the storage location (CPU register or RAM) allocated to the reference, in order to determine which object is being referenced. Only then can it access the storage location of the referenced object (in RAM).

	- Therefore, each use of a value parameter is a single CPU register or RAM access, whereas each use of a reference parameter is a single CPU register or RAM access plus a second RAM access.

3. Third, the compiler can sometimes optimize code that uses pass by value more effectively than code that uses pass by reference. In particular, optimizers have to be conservative when there is any chance of **aliasing** (when two or more pointers or references can access the same object). Because pass by value results in the copy of argument values, there is no chance for aliasing to occur, allowing optimizers to be more aggressive.

We can now answer these question of why we don’t pass everything by reference:

- For objects that are cheap to copy, the cost of copying is similar to the cost of binding, but accessing the objects is faster and the compiler is likely to be able to optimize better.
- For objects that are expensive to copy, the cost of the copy dominates other performance considerations


## For function params, prefer `std::string_view` over `const std::string&` 

Prefer passing strings using `std::string_view` (by value) instead of `const std::string&`, unless your function calls other functions that require C-style strings or `std::string` parameters.

For string_view : if we pass a string, it converts it to string_view which is inexpensive, if we pass a string_view it makes a cheap copy, and if we pass a C-style string, it converts it to string_view which is also cheap, so in all cases this is good.



# 12.7 Intro to pointers


A **pointer** is an object that holds a _memory address_ (typically of another variable) as its value. This allows us to store the address of some other object to use later.

There are some other differences between pointers and references worth mentioning:

- References must be initialized, pointers are not required to be initialized (but should be).
- References are not objects, pointers are.
- References can not be reseated (changed to reference something else), pointers can change what they are pointing at.
- References must always be bound to an object, pointers can point to nothing (we’ll see an example of this in the next lesson).
- References are “safe” (outside of dangling references), pointers are inherently dangerous (we’ll also discuss this in the next lesson)

## &(address of) operator returns a pointer.

- can be checked like this `std::cout << typeid(&x).name()` it returns `int *`.

The size of the pointer is always the same. This is because a pointer is just a memory address, and the number of bits needed to access a memory address is constant.

Dereferencing an invalid pointer will lead to undefined behavior. Any other use of an invalid pointer value is implementation-defined.



# 12.8 Null pointers

Besides a memory address, there is one additional value that a pointer can hold: a null value. A **null value** (often shortened to **null**) is a special value that means something has no value. When a pointer is holding a null value, it means the pointer is not pointing at anything. Such a pointer is called a **null pointer**.

Much like the keywords `true` and `false` represent Boolean literal values, the **nullptr** keyword represents a null pointer literal. We can use `nullptr` to explicitly initialize or assign a pointer a null value.

Much like dereferencing a dangling (or wild) pointer leads to undefined behavior, dereferencing a null pointer also leads to undefined behavior. In most cases, it will crash your application.


# 12.9 Pointers and const

 - We can’t set a normal pointer to point at a const variable.

## Pointer to const value

- A **pointer to a const value** (sometimes called a `pointer to const` for short) is a (non-const) pointer that points to a constant value.

- Just like a reference to const, a pointer to const can point to non-const variables too. A pointer to const treats the value being pointed to as constant, regardless of whether the object at that address was initially defined as const or not. _Cannot change non-const values using const pointer. But the pointer itself can change who its pointing to_

## Const pointer

We can also make a pointer itself constant. A **const pointer** is a pointer whose address can not be changed after initialization.

- To declare a const pointer, use the `const` keyword after the asterisk in the pointer declaration:
- Just like a normal const variable, a const pointer must be initialized upon definition, and this value can’t be changed via assignment
- However, because the _value_ being pointed to is non-const, it is possible to change the value being pointed to via dereferencing the const pointer:
- Finally, it is possible to declare a **const pointer to a const value** by using the `const` keyword both before the type and after the asterisk
- A const pointer to a const value can not have its address changed, nor can the value it is pointing to be changed through the pointer. It can only be dereferenced to get the value it is pointing at.



# 12.10 Pass by address

- Pass by value : makes a copy
- Pass by reference : we create a new reference variable for our argument
- Pass by address : we send a pointer.

Prefer pointer-to-const function parameters over pointer-to-non-const function parameters, unless the function needs to modify the object passed in.  
Do not make function parameters const pointers unless there is some specific reason to do so.

Prefer pass by reference to pass by address unless you have a specific reason to use pass by address

# 12.11 Pass by address (part 2)

Because references to pointers are fairly uncommon, it can be easy to mix up the syntax (is it `int*&` or `int&*`?). The good news is that if you do it backwards, the compiler will error because you can’t have a pointer to a reference (because pointers must hold the address of an object, and references aren’t objects). Then you can switch it around.


# 12.12 Return by reference and return by address


## Lifetime extension doesn’t work across function boundaries

![[Pasted image 20250723201908.png]]

## Don’t return non-const static local variables by reference

![[Pasted image 20250723202102.png]]Both `id1` and `id2` are referring to the same object `s_x` 

## Assigning/initializing a normal variable with a returned reference makes a copy

If a function returns a reference, and that reference is used to initialize or assign to a non-reference variable, the return value will be copied (as if it had been returned by value).


# 12.13 In and out parameters

- In parameters : In most cases, a function parameter is used only to receive an input from the caller. Parameters that are used only for receiving input from the caller are sometimes called **in parameters**.
- out parameters : A function parameter that is used only for the purpose of returning information back to the caller is called an **out parameter**.


# 12.14 Type deduction with pointers, references, and const

_NOTE_ : `auto` drops `const` from types.
- `const double d{7.8}` 
- `auto b { d }` // double deduced as double (const dropped)
- Const (or constexpr) can be reapplied by adding the `const` (or `constexpr`) qualifier to the definition of the deduced type
_NOTE_ : `auto` drops `references` 
- `std::string& getRef()` 
- `auto ref { getRef() }` // type deduces as std::string
- Just like with dropped `const`, if you want the deduced type to be a reference, you can reapply the reference at the point of definition

## Top-level const and low-level const

- A **top-level const** is a const qualifier that applies to an object itself.

```
like:
const int x;
int* const ptr;
//references dont have a top-level const syntax, as they are implicitly top-level const
```

- In contrast, a **low-level const** is a const qualifier that applies to the object being referenced or pointed to:
```
like:
const int& ptr; // this const applies to the object being referenced to.
const int* ptr; // this const applies to the object being referenced to.
```

- A reference to a const value is always a low-level const. A pointer can have a top-level, low-level, or both kinds of const:

```
const int* const ptr; // the left const is a low-level and the right const is a top-level
```

- _NOTE_ : When we say that type deduction drops const qualifiers, it only drops `top-level consts`. `Low-level consts are not dropped.`

## Type deduction and const references

If the initializer is a reference to const, the reference is dropped first (and then reapplied if applicable), and then any top-level const is dropped from the result.

![[Pasted image 20250723213555.png]]

In the above example, since `getConstRef()` returns a `const std::string&`, the reference is dropped first, leaving us with a `const std::string`. This const is now a top-level const, so it is also dropped, leaving the deduced type as `std::string`.

- _Key Insight_ : Dropping a reference may change a low-level const to a top-level const: `const std::string&` is a low-level const (as it applies to the referred object) , but dropping the reference yields `const std::string`, which is a top-level const.

We can reapply a reference and/or const:

![[Pasted image 20250723213950.png]]

- We covered the case for `ref1` in the prior example. For `ref2`, this is similar to the `ref1` case, except we’re reapplying the `const` qualifier, so the deduced type is `const std::string`.

- Things get more interesting with `ref3`. Normally the reference would be dropped first, but since we’ve reapplied the reference, it is not dropped. That means the type is still `const std::string&`. And since this const is a low-level const, it is not dropped. Thus the deduced type is `const std::string&`.

- The `ref4` case works similarly to `ref3`, except we’ve reapplied the `const` qualifier as well. Since the type is already deduced as a reference to const, us reapplying `const` here is redundant. That said, using `const` here makes it explicitly clear that our result will be const (whereas in the `ref3` case, the constness of the result is implicit and not obvious).

- If you want a const reference, reapply the `const` qualifier even when it’s not strictly necessary, as it makes your intent clear and helps prevent mistakes.

## What about constexpr references ? 

`Constexpr is not part of an expression’s type, so it is not deduced by` `auto` 

- NOT `deduced` -> `MUST REAPPLY`.

_A reminder_ 

- When defining a const reference (e.g. `const int&`), the const applies to the object being referenced, not the reference itself.

- When defining a constexpr reference to a const variable (e.g. `constexpr const int&`), we need to apply both `constexpr` (which applies to the reference) and `const` (which applies to the type being referenced).

![[Pasted image 20250723215254.png]]
- getConstRef() returns a `constexpr const string_view&`
- first, reference is dropped, and then high-level const is dropped.
- so ref1 will just be string_view.
- ref2 since constexpr is reapplied, its again `constexpr const string_view`
- ref3, since & is reapplied, it wont be removed, so constexpr is removed as its top-lvl const we get `const string_view&`
- ref4, & is reapplied, it wont be removed, constexpr is now high-level const, its removed, but its applied again.


## Type deduction and pointers

_NOTE_ : Unlike references, type deduction does NOT drop POINTERS.

_*KEY INSIGHTS*_
- The reason that references are dropped during type deduction but pointers are not dropped is because references and pointers have different semantics.
- When we evaluate a reference, we’re really evaluating the object being referenced. Therefore, when deducing a type, it makes sense that we should deduce the type of the thing being referenced, not the reference itself. Also, since we deduce a non-reference, it’s really easy to make it a reference by using `auto&`. If type deduction were to deduce a reference instead, the syntax for removing a reference if we didn’t want it is much more complicated.
- On the other hand, pointers hold the address of an object. When we evaluate a pointer, we are evaluating the pointer, not the object being pointed to (if we want that, we can dereference the pointer). Therefore, it makes sense that we should deduce the type of the pointer, not the thing being pointed to.


## Difference b/w auto and auto*

- auto* requires the initializer to be a pointer.
- `auto* ref(*getPtr())` will not compile.


## Type deduction and const pointers

Since pointers aren’t dropped, we don’t have to worry about that. But with pointers, we have both the const pointer and the pointer to const cases to think about, and we also have `auto` vs `auto*`. Just like with references, only top-level const is dropped during pointer type deduction.

- assume a function exists : `std::string* getPtr()`

- `const auto ptr1 {getPtr()}` OR `auto const ptr1 {getPtr()}` will give us `std::string* const` we are essentially telling, that make the deduced type be a _const pointer_.

-  For `auto*` the order in which const is applied matters.

- `const auto* ptr3 { getPtr() }` : returns `const string*` here we just mean, make deduced type  pointer to a const
- `auto* const ptr3 { getPtr() }` : returns `string* const` here we just mean, make the deduced type a const pointer.


Lets take an example where the initializer is a `const pointer to a const`.

```
std::string s{};
const std::string* const ptr { &s };
```

- `auto ptr1 { ptr }` : gives `const std::string*` i.e the top-level const is dropped.
- `auto* ptr2 { ptr }` : gives `const std::string*` i.e the top-level const is dropped again.
- `auto const ptr3 { ptr }` : gives `const std::string* const` i.e the top-level const is dropped but reapplied.
- `const auto ptr4 { ptr }` :  gives `const std::string* const` i.e the top-level const is dropped but reapplied.
- `auto* const ptr5 { ptr }` : gives `const std::string* const` i.e the top-level const is dropped but reapplied.
- `const auto* ptr6 { ptr }` : gives `const std::string*` since we dont reapply the high-level const.
- `const auto* const ptr7 { ptr }` : gives `const std::string* const` since, we reapply the top-level const.