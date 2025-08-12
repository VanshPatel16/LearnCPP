
# 13.1 Intro to program-defined types

## Defining program-defined types

Just like type aliases, program-defined types must also be defined and given a name before they can be used. The definition for a program-defined type is called a **type definition**.

```
struct Fraction
{
	int numerator {};
	int denominator {};
};
```

we’re using the `struct` keyword to define a new program-defined type named `Fraction` (in the global scope, so it can be used anywhere in the rest of the file). This doesn’t allocate any memory -- it just tells the compiler what a `Fraction` looks like, so we can allocate objects of a `Fraction` type later. Then, inside `main()`, we instantiate (and initialize) a variable of type `Fraction` named `f`.

### Best practice

- Name your program-defined types starting with a capital letter and do not use a suffix
- A program-defined type used in only one code file should be defined in that code file as close to the first point of use as possible.
- A program-defined type used in multiple code files should be defined in a header file with the same name as the program-defined type and then `#included` into each code file as needed.


# 13.2 Unscoped Enumerations

An **enumeration** (also called an **enumerated type** or an **enum**) is a compound data type whose values are restricted to a set of named symbolic constants (called **enumerators**).

- Each enumeration needs to be fully defined before we can use it (a forward declaration is not sufficient).

### A reminder 

- An _enumeration_ or _enumerated type_ is the program-defined type itself (e.g. `Color`).
- An _enumerator_ is a specific named value belonging to the enumeration (e.g. `red`).

## Scope of unscoped enums

Unscoped enumerations are named such because they put their enumerator names into the same scope as the enumeration definition itself (as opposed to creating a new scope region like a namespace does).

### Best practice

Prefer putting your enumerations inside a named scope region (such as a namespace or class) so the enumerators don’t pollute the global namespace.


# 13.3 Unscoped enumerator integral conversions

When we define an enumeration, each enumerator is automatically associated with an integer value based on its position in the enumerator list. By default, the first enumerator is given the integral value `0`, and each subsequent enumerator has a value one greater than the previous enumerator:

- It is possible to explicitly define the value of enumerators. These integral values can be positive or negative, and can share the same value as other enumerators. Any non-defined enumerators are given a value one greater than the previous enumerator.

### Best practice

Avoid assigning explicit values to your enumerators unless you have a compelling reason to do so

Make the enumerator representing 0 the one that is the best default meaning for your enumeration. If no good default meaning exists, consider adding an “invalid” or “unknown” enumerator that has value 0, so that state is explicitly documented and can be explicitly handled where appropriate.


## Enumeration size and underlying type(base)

It is implementation dependent which underlying type will be taken up by the enum, generally it is `int` and you can also choose it of your choice.

### Best practice

Specify the base type of an enumeration only when necessary.

 Since enumerators are constexpr, their values must also be constexpr.

## Integer to unscoped enumerator conversion

While the compiler will implicitly convert an unscoped enumeration to an integer, it will _not_ implicitly convert an integer to an unscoped enumeration.


# 13.4 Converting an enumeration to and from a string

## Getting the name of an enumerator

The typical way to get the name of an enumerator is to write a function that allows us to pass in an enumerator and returns the enumerator’s name as a string. But that requires some way to determine which string should be returned for a given enumerator.

### A reminder

Because C-style string literals exist for the entire program, it's okay to return a `std::string_view` that is viewing a C-style string literal. When the `std::string_view` is copied back to the caller, the C-style string literal being viewed will still exist.

### Getting an enumeration from a string

View code its ez.


# 13.5 Intro to overloading of I/O operators

- `<<` is a binary operator which takes in (`std::ostream&`, primitive type and others like string etc.) and returns `std::ostream&` so we can chain it further.
- we want to overload it to support (`std::ostream`,`Pet`) as arguments.
- So we overload it as follows `std::ostream& operator<< (std::ostream& out,Pet pet)`
- `std::ostream` is a user-defined type in the standard library, it is the type of `std::cout`,`std::cerr` etc.

- `>>` is a binary operator which takes in (`std::istream&`,some defined type &) and returns `std::istream&` so we can chain it further.
- we want to overload it to support(`std::istream&`,`Pet&`) as arguments.
- So we overload it as follows `std::istream& operator>>(std::istream& in, Pet &pet)`
- Look for codes on site, or the folder.


# 13.6 Scoped enumerations (enum classes)

- equating `Color color {red}` with `Fruit fruit {banana}` where both of them are the first enumerators, the equality evaluates to `true`.

## Scoped Enumerations

Scoped enumerations work similarly to unscoped enumerations, but have two primary differences: They won’t implicitly convert to integers, and the enumerators are _only_ placed into the scope region of the enumeration (not into the scope region where the enumeration is defined).

To make a scoped enumeration, we use the keywords `enum class`. The rest of the scoped enumeration definition is the same as an unscoped enumeration definition.

## Scoped enums define their own scope regions

Unlike unscoped enumerations, which place their enumerators in the same scope as the enumeration itself, scoped enumerations place their enumerators _only_ in the scope region of the enumeration. In other words, scoped enumerations act like a namespace for their enumerators. This built-in namespacing helps reduce global namespace pollution and the potential for name conflicts when scoped enumerations are used in the global scope.

- So we must access colors as `Color::red` .
- Now, no need to put them in another namespace.

## Scoped enums don't implicitly convert to integers

- There are occasionally cases where it is useful to be able to treat a scoped enumerator as an integral value. In these cases, you can explicitly convert a scoped enumerator to an integer by using a `static_cast`. A better choice in C++23 is to use `std::to_underlying()` (defined in the `<utility>` header), which converts an enumerator to a value of the underlying type of the enumeration.
- Conversely, you can also `static_cast` an integer to a scoped enumerator, which can be useful when doing input from users


# 13.7 Intro to structs, members and member selection

A struct is a class type (as are classes and unions). As such, anything that applies to class types applies to structs.

In everyday language, a _member_ is a individual who belongs to a group. For example, you might be a member of the basketball team, and your sister might be a member of the choir.

In C++, a **member** is a variable, function, or type that belongs to a struct (or class). All members must be declared within the struct (or class) definition.


# 13.8 Struct aggregate initialization

## Data members are not initialized by default

Much like normal variables, data members are not initialized by default. Consider the following struct:

## What is an aggregate ? 

In general programming, an **aggregate data type** (also called an **aggregate**) is any type that can contain multiple data members. Some types of aggregates allow members to have different types (e.g. structs), while others require that all members must be of a single type (e.g. arrays).

The key thing to understand at this point is that structs with only data members are aggregates.

## Aggregate initialization of a struct

Aggregates use a form of initialization called **aggregate initialization**, which allows us to directly initialize the members of aggregates. To do this, we provide an **initializer list** as an initializer, which is just a braced list of comma-separated values.

```
struct Employee
{
	int id{};
	int age{};
	double wage{};
};

int main()
{
	Employee frank = {1,32,6000.0}; // copy list
	Employee joe {2, 28, 4500.0}; // list initialization (preferred).
	return 0;
}
```

## Missing initializer in an initializer list


If an aggregate is initialized but the number of initialization values is fewer than the number of members, then each member without an explicit initializer is initialized as follows:

- If the member has a default member initializer, that is used.
- Otherwise, the member is copy-initialized from an empty initializer list. In most cases, this will perform value-initialization on those members (on class types, this will invoke the default constructor even if a list constructor exist).

### Tip

This means we can generally use an empty initialization list to value-initialize all members of the struct:

- `Employee joe {} // value-init all members`

## Overloading `operator<<` to print a struct

- See code its lite.

## Const structs

- Variables of a struct type can be const (or constexpr), and just like all const variables, they must be initialized.

### Best practice :

When adding a new member to an aggregate, it’s safest to add it to the bottom of the definition list so the initializers for other members don’t shift.


## Assignment with designated initializers

```
struct Employee
{
    int id {};
    int age {};
    double wage {};
};

int main()
{
    Employee joe { 1, 32, 60000.0 };
    joe = { .id = joe.id, .age = 33, .wage = 66000.0 }; // Joe had a birthday and got a raise

    return 0;
}
```

- If we hadn’t have specified a designated initializer for `joe.id`, `joe.id` would have been assigned the value 0.



# 13.9 Default member initialization

When we define a struct (or class) type, we can provide a default initialization value for each member as part of the type definition. For members not marked as `static`, this process is sometimes called **non-static member initialization**. The initialization value is called a **default member initializer**.

Using default member initializers (or other mechanisms that we’ll cover later), structs and classes can self-initialize even when no explicit initializers are provided


## Recapping the initialization possibilities

If an aggregate is defined with an initialization list:

- If an explicit initialization value exists, that explicit value is used.
- If an initializer is missing and a default member initializer exists, the default is used.
- If an initializer is missing and no default member initializer exists, value initialization occurs.

If an aggregate is defined with no initialization list:

- If a default member initializer exists, the default is used.
- If no default member initializer exists, the member remains uninitialized.

Members are always initialized in the order of declaration.

### Best practice

Provide a default value for all members. This ensures that your members will be initialized even if the variable definition doesn’t include an initializer list.

For aggregates, prefer value initialization (with an empty braces initializer) to default initialization (with no braces).


# 13.11 Struct miscellany

## Struct size and data structure alignment


![[Pasted image 20250725102617.png]]
- short is 2 byte
- int is 4 byte
- double is 8 byte
- Foo is 16 byte. 2 byte of padding after a

### Tip

You can minimize padding by defining your members in decreasing order of size.

The C++ compiler is not allowed to reorder members, so this has to be done manually.


# 13.12 Member selection with pointers and reference

### Best practice
When using a pointer to access a member, use the member selection from pointer operator (->) instead of the member selection operator (.).



# 13.13 Class Templates

Just see the examples, lite stuff.


# 13.14 Class template argument deduction (CTAD)

`C++17`

This is because in C++17, CTAD doesn’t know how to deduce the template arguments for aggregate class templates. To address this, we can provide the compiler with a **deduction guide**, which tells the compiler how to deduce the template arguments for a given class template.

### Tip

C++20 added the ability for the compiler to automatically generate deduction guides for aggregates, so deduction guides should only need to be provided for C++17 compatibility.

Because of this, the version of `Pair` without the deduction guides should compile in C++20.

`std::pair` (and other standard library template types) come with pre-defined deduction guides, which is why our example above that uses `std::pair` compiles fine in C++17 without us having to provide deduction guides ourselves.

