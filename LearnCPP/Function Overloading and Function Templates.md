
# 11.1 Intro to function overloading

- Functions can be overloaded so long as each overloaded function can be differentiated by the compiler. If an overloaded function can not be differentiated, a compile error will result.

- Additionally, when a function call is made to a function that has been overloaded, the compiler will try to match the function call to the appropriate overload based on the arguments used in the function call. This is called **overload resolution**.

# 11.2 Function overload differentiation

- Number of params -> YES
- Type of params -> YES
- Return type -> NO
- *Type Signature* : A function’s **type signature** (generally called a **signature**) is defined as the parts of the function header that are used for differentiation of the function. In C++, this includes the function name, number of parameters, parameter type, and function-level qualifiers. It notably does _not_ include the return type.

# 11.3 Function overload resolution and ambiguous matches

With overloaded functions, there can be many functions that can potentially match a function call. Since a function call can only resolve to one of them, the compiler has to determine which overloaded function is the best match. The process of matching function calls to a specific overloaded function is called **overload resolution**.

Steps in resolution : 

1. Trivial conversions.
2. Numeric promotion, (eg. promoting 'a' (char) to (int))
3. Numeric conversion if no match found via numeric promotion. (eg. promoting 'a' (char) to (int) the converting to double if foo(int) doesn't exist)
4. User defined conversion.
5. Ellipsis
6. Compile error

If the compiler finds multiple matches in a given step, an ambiguous function call will result. This means no match from a given step is considered to be better than any other match from the same step.

If there are multiple arguments, the compiler applies the matching rules to each argument in turn. The function chosen is the one for which each argument matches at least as well as all the other functions, with at least one argument matching better than all the other functions. In other words, the function chosen must provide a better match than all the other candidate functions for at least one parameter, and no worse for all of the other parameters.


# 11.4 Deleting functions

`void print(int)` prints an integer. does a call like `print('a')` work ? Yes. Makes sense ? No.

In cases where we have a function that we explicitly do not want to be callable, we can define that function as deleted by using the **= delete** specifier. If the compiler matches a function call to a deleted function, compilation will be halted with a compile error.

`void print(char) = delete` //calls to this function will halt compilation


# 11.5 Default arguments

If more than one parameter has a default argument the leftmost parameter must be the one most likely to be explicitly set by the user.

If a parameter is given a default argument, all subsequent parameters (to the right) must also be given default arguments.

### Default arguments can not be redeclared, and must be declared before use

Once declared, a default argument can not be redeclared in the same translation unit. That means for a function with a forward declaration and a function definition, the default argument can be declared in either the forward declaration or the function definition, but not both.

The best practice is to declare the default argument in the forward declaration and not in the function definition, as the forward declaration is more likely to be seen by other files and included before use (particularly if it’s in a header file).

***Default values are not part of a function’s signature, so these function declarations are differentiated overloads.***



# 11.6 Function Templates

Instead of manually creating a bunch of mostly-identical functions or classes (one for each set of different types), we instead create a single _template_. Just like a normal definition, a **template** definition describes what a function or class looks like. Unlike a normal definition (where all types must be specified), in a template we can use one or more placeholder types. A placeholder type represents some type that is not known at the time the template is defined, but that will be provided later (when the template is used).

- A **function template** is a function-like definition that is used to generate one or more overloaded functions, each with a different set of actual types. This is what will allow us to create functions that can work with many different types. The initial function template that is used to generate other functions is called the **primary template**, and the functions generated from the primary template are called **instantiated functions**.


# 11.7 Function Template instantiation

- `max<int>(1,2)` is a function template instantiation of our template.
- Where the type of arguments match the type we want we dont need  to specify the actual types : 
- `max(1,2) or max<>(1,2) works`.
- The difference between the two cases has to do with how the compiler resolves the function call from a set of overloaded functions. In the top case (with the empty angled brackets), the compiler will only consider `max<int>` template function overloads when determining which overloaded function to call. In the bottom case (with no angled brackets), the compiler will consider both `max<int>` template function overloads and `max` non-template function overloads. When the bottom case results in both a template function and a non-template function that are equally viable, the non-template function will be preferred.
- The normal function call syntax will prefer a non-template function over an equally viable function instantiated from a template.
- Favor the normal function call syntax when making calls to a function instantiated from a function template (unless you need the function template version to be preferred over a matching non-template function).


# 11.10 Using function templates in multiple files

- main.cpp
```cpp
template <typename T>
T addOne(T x);

int main()
{
	std::cout << addOne(1) << '\n';
	std::cout << addOne(2.3) << '\n';
}
```

- add.cpp
```cpp
	template<typename T>
	T addOne(T x)
	{
		return x + 1;
	}
```

- If `addOne` were a non-template function, this program would work fine: In _main.cpp_, the compiler would be satisfied with the forward declaration of `addOne`, and the linker would connect the call to `addOne()` in _main.cpp_ to the function definition in _add.cpp_.

- In _main.cpp_, we call `addOne<int>` and `addOne<double>`. However, since the compiler can’t see the definition for function template `addOne`, it can’t instantiate those functions inside _main.cpp_. It does see the forward declaration for `addOne` though, and will assume those functions exist elsewhere and will be linked in later.

- When the compiler goes to compile _add.cpp_, it will see the definition for function template `addOne`. However, there are no uses of this template in _add.cpp_, so the compiler will not instantiate anything. The end result is that the linker is unable to connect the calls to `addOne<int>` and `addOne<double>` in _main.cpp_ to the actual functions, because those functions were never instantiated.
- *Best Practice* : Templates that are needed in multiple files should be defined in a header file, and then `#included`  wherever needed. This allows the compiler to see the full template definition and instantiate the template when needed.