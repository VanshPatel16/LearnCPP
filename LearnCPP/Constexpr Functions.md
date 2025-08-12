# F.1 Constexpr functions

- A **constexpr function** is a function that is allowed to be called in a constant expressions
- The `constexpr` keyword is used to signal to the compiler and other developers that a function can be used in a constant expression.
- To evaluate at compile-time, two other things must also be true:
	- The call to the constexpr function must have arguments that are known at compile time (e.g. are constant expressions).
	- All statements and expressions within the constexpr function must be evaluatable at compile-time.

- When a constexpr (or consteval) function is being evaluated at compile-time, any other functions it calls are required to be evaluated at compile-time (otherwise the initial function would not be able to return a result at compile-time).
- When a constexpr function evaluates at runtime, it evaluates just like a normal (non-constexpr) function would. In other words, the `constexpr` has no effect in this case.

# F.2 Constexpr functions (part 2)

```
constexpr int getValue(int x)
{
	return x;
}

int main()
{
	int x { getValue(5) };
	return 0;
}
```

- as getValue() is constexpr -> the call getValue(5) is constexpr, but since x is not constexpr, the compiler may or may not evaluate the call at compile-time. 
- Compile-time evaluation of constexpr functions is only guaranteed when a constant expression is required.
- *Best practice :*  All constexpr functions should be evaluatable at compile-time, as they will be required to do so in contexts that require a constant expression.
- Always test your constexpr functions in a context that requires a constant expression, as the constexpr function may work when evaluated at runtime but fail when evaluated at compile-time.

## Constexpr/consteval function parameters are not constexpr

The parameters of a constexpr function are not implicitly constexpr, nor may they be declared as `constexpr`.

A constexpr function parameter would imply the function could only be called with a constexpr argument. But this is not the case -- constexpr functions can be called with non-constexpr arguments when the function is evaluated at runtime.

## Constexpr functions are implicitly inline

When a constexpr function is evaluated at compile-time, the compiler must be able to see the full definition of the constexpr function prior to such function calls (so it can perform the evaluation itself). A forward declaration will not suffice in this case, even if the actual function definition appears later in the same compilation unit.

This means that a constexpr function called in multiple files needs to have its definition included into each translation unit -- which would normally be a violation of the one-definition rule. To avoid such problems, constexpr functions are implicitly inline, which makes them exempt from the one-definition rule.

- `RULE` : The compiler must be able to see the full definition of a constexpr (or consteval) function, not just a forward declaration.
- `BEST PRACTICE` : Constexpr/consteval functions used in a single source file (.cpp) should be defined in the source file above where they are used. Constexpr/consteval functions used in multiple source files should be defined in a header file so they can be included into each source file.


## Recap

- Marking a function as `constexpr` means it can be used in a constant expression. It does not mean “will evaluate at compile-time”.

- A constant expression (which may contain constexpr function calls) is only required to evaluate at compile-time in contexts where a constant expression is required.

- In contexts that do not require a constant expression, the compiler may choose whether to evaluate a constant expression (which may contain constexpr function calls) at compile-time or at runtime.

- A runtime (non-constant) expression (which may contain constexpr function calls or non-constexpr function calls) will evaluate at runtime.


# F.3 Constexpr functions (part 3) and consteval

C++20 introduces the keyword **consteval**, which is used to indicate that a function _must_ evaluate at compile-time, otherwise a compile error will result. Such functions are called **immediate functions**.

- Use `consteval` if you have a function that must evaluate at compile-time for some reason (e.g. because it does something that can only be done at compile time).


# F.4 Constexpr functions (part 4)

Just read it if needed. The final recap is very good. Good example to clear almost all doubts.