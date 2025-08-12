
# 7.1 Compound statements (blocks)

- Keep nesting level 3 or less.

# 7.2 User-defined namespaces and scope resolution operator


A naming collision occurs when two identical identifiers are introduced into the same scope, and the compiler can’t disambiguate which one to use. When this happens, compiler or linker will produce an error because they do not have enough information to resolve the ambiguity.

## Identifier resolution from within a namespace

If an identifier inside a namespace is used and no scope resolution is provided, the compiler will first try to find a matching declaration in that same namespace. If no matching identifier is found, the compiler will then check each containing namespace in sequence to see if a match is found, with the global namespace being checked last.

![[Pasted image 20250724110023.png]]

- we can use `::print()` to explicitly search in global namespace.


# 7.3 Local variables

A variable’s **storage duration** (usually just called **duration**) determines what rules govern when and how a variable will be created (instantiated) and destroyed. In most cases, a variable’s storage duration directly determines its `lifetime`. 
## Local variables have no linkage

Identifiers have another property named _linkage_. An identifier’s **linkage** determines whether a declaration of that same identifier in a different scope refers to the same object (or function).

Local variables have no linkage. Each declaration of an identifier with no linkage refers to a unique object or function.


# 7.4 Intro to global variables

In C++, variables can also be declared _outside_ of a function. Such variables are called **global variables**.

Identifiers declared in the global namespace have **global namespace scope** (commonly called **global scope**, and sometimes informally called **file scope**), which means they are visible from the point of declaration until the end of the _file_ in which they are declared
s.
- _BEST PRACTICE_ : Variables declared inside a namespace are also global variables.

## Global variables have static duration

Global variables are created when the program starts (before `main()` begins execution), and destroyed when it ends. This is called **static duration**. Variables with _static duration_ are sometimes called **static variables**.

- Unlike local variables, which are uninitialized by default, variables with static duration are _zero-initialized by default_.

- Just like local variables, global variables can be constant. As with all constants, constant global variables must be initialized.


# 7.5 Variable shadowing (name hiding)

Avoid variable shadowing.


# 7.6 Internal linkage 


Global variables and function identifiers can have either `internal linkage` or `external linkage`.

An identifier with **internal linkage** can be seen and used within a single translation unit, but it is not accessible from other translation units. This means that if two source files have identically named identifiers with internal linkage, those identifiers will be treated as independent (and do not result in an ODR violation for having duplicate definitions).

## Global variables with internal linkage

Global variables with internal linkage are sometimes called **internal variables**.

To make a non-constant global variable internal, we use the `static` keyword.

Const and constexpr global variables have internal linkage by default (and thus don’t need the `static` keyword -- if it is used, it will be ignored).

- `non-const global` : external linkage (require static for internal)
- `const global` : internal linkage
- `constexpr global` : internal linkage

The use of the `static` keyword above is an example of a **storage class specifier**, which sets both the name’s linkage and its storage duration. The most commonly used `storage class specifiers` are `static`, `extern`, and `mutable`. The term `storage class specifier` is mostly used in technical documentations.

##  Why const variables have internal linkage by default

- Const objects should be usable in constant expressions. In order to be usable in a constant expression, the compiler must have seen a definition (not a declaration) so it be evaluated at compile-time.
- Const objects should be able to be propagated via header files without violating ODR.
- If const objects had external linkage by default, they would only be usable in constant expressions in the single translation unit containing the definition, and they could not be effectively propagated via header files, as `#including` the header into more than one source file would result in an ODR violation.

## Functions with internal linkage

Functions default to `external linkage` (which we’ll cover in the next lesson), but can be set to internal linkage via the `static` keyword:



# 7.7 External linkage and variable forward declarations

An identifier with **external linkage** can be seen and used both from the file in which it is defined, and from other code files (via a forward declaration). In this sense, identifiers with external linkage are truly “global” in that they can be used anywhere in your program!

## Global variables with external linkage

Global variables with external linkage are sometimes called **external variables**. To make a global variable external (and thus accessible by other files), we can use the `extern` keyword to do so:
- Non-const global variables are external by default, so we don’t need to mark them as `extern`.

## Variable forward declarations via the extern keyword

To actually use an external global variable that has been defined in another file, you also must place a `forward declaration` for the global variable in any other files wishing to use the variable. For variables, creating a forward declaration is also done via the `extern` keyword (with no initialization value).

- Although constexpr variables can be given external linkage via the `extern` keyword, they can not be forward declared as constexpr. This is because the compiler needs to know the value of the constexpr variable (at compile time). If that value is defined in some other file, the compiler has no visibility on what value was defined in that other file. However, you can forward declare a constexpr variable as const, which the compiler will treat as a runtime const. This isn’t particularly useful.


Only use `extern` for global variable forward declarations or const global variable definitions.  
Do not use `extern` for non-const global variable definitions (they are implicitly `extern`).



# 7.8 Why (non-const) global variables are evil

## The initialization order problem of global variables

Initialization of static variables (which includes global variables) happens as part of program startup, before execution of the `main` function. This proceeds in two phases.

The first phase is called **static initialization**. Static initialization proceeds in two phases:

- Global variables with constexpr initializers (including literals) are initialized to those values. This is called **constant initialization**.
- Global variables without initializers are zero-initialized. Zero-initialization is considered to be a form of static-initialization since `0` is a constexpr value.

The second phase is called **dynamic initialization**. This phase is more complex and nuanced, but the gist of it is that global variables with non-constexpr initializers are initialized.

The ambiguity in the order that objects with static storage duration in different translation units are initialized is often called the [static initialization order fiasco](https://en.cppreference.com/w/cpp/language/siof).


# 7.9 Inline functions and variables

## Inline expansion

**Inline expansion** is a process where a function call is replaced by the code from the called function’s definition.

-  However, inline expansion has its own potential cost: if the body of the function being expanded takes more instructions than the function call being replaced, then each inline expansion will cause the executable to grow larger. Larger executables tend to be slower (due to not fitting as well in memory caches).

## When inline expansion occurs

Every function falls into one of two categories, where calls to the function:

- May be expanded (most functions are in this category).
- Can’t be expanded.

The most common kind of function that can’t be expanded inline is a function whose definition is in another translation unit. Since the compiler can’t see the definition for such a function, it doesn’t know what to replace the function call with!

- Do not use the `inline` keyword to request inline expansion for your functions.

## The inline keyword, modernly

In previous chapters, we mentioned that you should not implement functions (with external linkage) in header files, because when those headers are included into multiple .cpp files, the function definition will be copied into multiple .cpp files. These files will then be compiled, and the linker will throw an error because it will note that you’ve defined the same function more than once, which is a violation of the one-definition rule.

In modern C++, the term `inline` has evolved to mean “multiple definitions are allowed”. Thus, an inline function is one that is allowed to be defined in multiple translation units (without violating the ODR).

### Rule

The compiler needs to be able to see the full definition of an inline function wherever it is used, and all definitions for an inline function (with external linkage) must be identical (or undefined behavior will result).

- The linker will consolidate all inline function definitions for an identifier into a single definition (thus still meeting the requirements of the one definition rule).
- Inline functions are typically defined in header files, where they can be `#included` into the top of any code file that needs to see the full definition of the identifier. This ensures that all inline definitions for an identifier are identical.

# 7.10 Sharing global constants across multiple files

## Global constants as inline variables

 We covered inline variables, which are variables that can have more than one definition, so long as those definitions are identical. By making our constexpr variables inline, we can define them in a header file and then` #include` them into any .cpp file that requires them. This avoids both ODR violations and the downside of duplicated variables.

### A reminder

Constexpr functions are implicitly inline, but constexpr variables are not implicitly inline. If you want an inline constexpr variable, you must explicitly mark it as `inline`.

Inline variables have external linkage by default, so that they are visible to the linker. This is necessary so the linker can de-duplicate the definitions.

Non-inline constexpr variables have internal linkage. If included into multiple translation units, each translation unit will get its own copy of the variable. This is not an ODR violation because they are not exposed to the linker.

### Best practice 

If you need global constants and your compiler is C++17 capable, prefer defining inline constexpr global variables in a header file.



# 7.11 Static local variables

The term `static` is one of the most confusing terms in the C++ language, in large part because `static` has different meanings in different contexts.

In prior lessons, we covered that global variables have static duration, which means they are created when the program starts and destroyed when the program ends.

We also discussed how the `static` keyword gives a global identifier internal-linkage, which means the identifier can only be used in the file in which it is defined.


## Static local variables

Using the `static` keyword on a local variable changes its duration from automatic duration to static duration. This means the variable is now created at the start of the program, and destroyed at the end of the program (just like a global variable). As a result, the static variable will retain its value even after it goes out of scope!

![[Pasted image 20250724163402.png]]

- 2
- 3
- 4

Static local variables are used when you need a local variable to remember its value across function calls.

Initialize your static local variables. Static local variables are only initialized the first time the code is executed, not on subsequent calls.

A static local variable has block scope like a local variable, but its lifetime is until the end of the program like a global variable.

Static local variables are best used to avoid expensive local object initialization each time a function is called.


### Best practice

Const static local variables are generally okay to use.

Non-const static local variables should generally be avoided. If you do use them, ensure the variable never needs to be reset, and isn’t used to alter program flow.

## Summary : 

When applied to a global variable, the static keyword defines the global variable as having internal linkage, meaning the variable cannot be exported to other files.

When applied to a local variable, the static keyword defines the local variable as having static duration, meaning the variable will only be created once, and will not be destroyed until the end of the program.


# 7.13 Using declarations and using directives

## Qualified and unqualified names

A **qualified name** is a name that includes an associated scope. Most often, names are qualified with a namespace using the scope resolution operator (::). For example:

An **unqualified name** is a name that does not include a scoping qualifier. For example, `cout` and `x` are unqualified names, as they do not include an associated scope.

Prefer explicit namespace qualifiers over using-statements.

Avoid using-directives altogether (except `using namespace std::literals` to access the `s` and `sv` literal suffixes). Using-declarations are okay in .cpp files, after the `#include` directives. Do not use using-statements in header files (especially in the global namespace of header files).



# Revision Summary : 

- external linkage allows you to just, forward declare, and then start using the thing.
	- Like if a.cpp has a function voidPrint() that prints some value, i can just forward declare it in main.cpp and then just call it, given that i compile them together. 
- Note that the `extern` keyword has different meanings in different contexts. In some contexts, `extern` means “give this variable external linkage”. In other contexts, `extern` means “this is a forward declaration for an external variable that is defined somewhere else”.


## Scope Summary : 

An identifier’s _scope_ determines where the identifier can be accessed within the source code.

- Variables with **block (local) scope** can only be accessed from the point of declaration until the end of the block in which they are declared (including nested blocks). This includes:
    - Local variables
    - Function parameters
    - Program-defined type definitions (such as enums and classes) declared inside a block
- Variables and functions with **global scope** can be accessed from the point of declaration until the end of the file. This includes:
    - Global variables
    - Functions
    - Program-defined type definitions (such as enums and classes) declared inside a namespace or in the global scope

## Duration summary : 

A variable’s _duration_ determines when it is created and destroyed.

- Variables with **automatic duration** are created at the point of definition, and destroyed when the block they are part of is exited. This includes:
    - Local variables
    - Function parameters
- Variables with **static duration** are created when the program begins and destroyed when the program ends. This includes:
    - Global variables
    - Static local variables
- Variables with **dynamic duration** are created and destroyed by programmer request. This includes:
    - Dynamically allocated variables

## Linkage summary

An identifier’s **linkage** determines whether a declaration of that same identifier in a different scope refers to the same entity (object, function, reference, etc…) or not.

Local variables have no linkage. Each declaration of an identifier with no linkage refers to a unique object or function.

- An identifier with **no linkage** means another declaration of the same identifier refers to a unique entity. Entities whose identifiers have no linkage include:
    - Local variables
    - Program-defined type identifiers (such as enums and classes) declared inside a block
- An identifier with **internal linkage** means a declaration of the same identifier within the same translation unit refers to the same object or function. Entities whose identifiers have internal linkage include:
    - Static global variables (initialized or uninitialized)
    - Static functions
    - Const global variables
    - Unnamed namespaces and anything defined within them
- An identifier with **external linkage** means a declaration of the same identifier within the entire program refers to the same object or function. Entities whose identifiers have external linkage include:
    - Non-static functions
    - Non-const global variables (initialized or uninitialized)
    - Extern const global variables
    - Inline const global variables
    - Namespaces

Identifiers with external linkage will generally cause a duplicate definition linker error if the definitions are compiled into more than one .cpp file (due to violating the one-definition rule). There are some exceptions to this rule (for types, templates, and inline functions and variables) -- we’ll cover these further in future lessons when we talk about those topics.

Also note that functions have external linkage by default. They can be made internal by using the static keyword.