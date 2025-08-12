
# 5.1 Constant Variables

A variable whose value cannot be changed after initialization is called a **constant variable**.

- Prefer constant variables over object-like macros with substitution text.

# 5.2 Literals

**Literals** are values that are inserted directly into the code.

## String literals

1. All C-style string literals have an implicit null terminator. Consider a string such as `"hello"`. While this C-style string appears to only have five characters, it actually has six: `'h'`, `'e'`, `'l`‘, `'l'`, `'o'`, and `'\0'` (a character with ASCII code 0). This trailing ‘\0’ character is a special character called a **null terminator**, and it is used to indicate the end of the string. A string that ends with a null terminator is called a **null-terminated string**.
2. Unlike most other literals (which are values, not objects), C-style string literals are const objects that are created at the start of the program and are guaranteed to exist for the entirety of the program. This fact will become important in a few lessons, when we discuss `std::string_view`.
3. Unlike C-style string literals, `std::string` and `std::string_view` literals create temporary objects. These temporary objects must be used immediately, as they are destroyed at the end of the full expression in which they are created.


# 5.4 The as-if rule

In C++, compilers are given a lot of leeway to optimize programs. The **as-if rule** says that the compiler can modify a program however it likes in order to produce more optimized code, so long as those modifications do not affect a program’s “observable behavior”.

![[Pasted image 20250722095625.png]]
- If this program were compiled exactly as it was written (with no optimizations), the compiler would generate an executable that calculates the result of `3 + 4` at runtime (when the program is run). If the program were executed a million times, `3 + 4` would be evaluated a million times, and the resulting value of `7` produced a million times.

- Because the result of `3 + 4` never changes (it is always `7`), re-calculating this result every time the program is run is wasteful.
- Compile-time evaluation allows the compiler to do work at compile-time that would otherwise be done at runtime. Because such expressions no longer need to be evaluated at runtime, the resulting executables are faster and smaller (at the cost of slightly slower compilation times).

## Constant folding

One of the original forms of compile-time evaluation is called “constant folding”. **Constant folding** is an optimization technique where the compiler replaces expressions that have literal operands with the result of the expression. Using constant folding, the compiler would recognize that the expression `3 + 4` has constant operands, and then replace the expression with the result `7`.

## Constant propagation

**Constant propagation** is an optimization technique where the compiler replaces variables known to have constant values with their values. Using constant propagation, the compiler would realize that `x` always has the constant value `7`, and replace any use of variable `x` with the value `7`.

## Dead code optimization

**Dead code elimination** is an optimization technique where the compiler removes code that may be executed but has no effect on the program’s behavior.
When a variable is removed from a program because it is no longer needed, we say the variable has been **optimized out** (or **optimized away**).


## Const variable are easier to optimize

Using const variables can help the compiler optimize more effectively.

## Compile-time v/s Run-time constants

A **compile-time constant** is a constant whose value is known at compile-time. Examples include:

- Literals.
- Constant objects whose initializers are compile-time constants.

A **runtime constant** is a constant whose value is determined in a runtime context. Examples include:

- Constant function parameters.
- Constant objects whose initializers are non-constants or runtime constants.

For example:

![[Pasted image 20250722100358.png]]

# 5.5 Constant expressions

- The use of language features that result in compile-time evaluation is called **compile-time programming**.

- The following C++ features are the most foundational to compile-time programming:

	- Constexpr variables 
	- Constexpr functions 
	- Templates 
	- static_assert 

All of these features have one thing in common: they make use of constant expressions.

 - A **constant expression** is a non-empty sequence of literals, constant variables, operators, and function calls, all of which must be evaluatable at compile-time. 
 - The key difference is that in a constant expression, each part of the expression must be evaluatable at compile-time.

- An expression that is not a constant expression is often called a non-constant expression, and may informally be called a **runtime expression** (as such expressions typically evaluate at runtime).

Notably, the following cannot be used in a constant expression:

- Non-const variables.
- Const non-integral variables, even when they have a constant expression initializer (e.g. `const double d { 1.2 };`). To use such variables in a constant expression, define them as constexpr variables instead 
- The return values of non-constexpr functions (even when the return expression is a constant expression).
- Function parameters (even when the function is constexpr).
- Operators with operands that are not constant expressions (e.g. `x + y` when `x` or `y` is not a constant expression, or `std::cout << "hello\n"` as `std::cout` is not a constant expression).
- Operators `new`, `delete`, `throw`, `typeid`, and `operator,` (comma).

An expression containing any of the above is a runtime expression.

![[Pasted image 20250722101353.png]]
![[Pasted image 20250722101444.png]]

## When constant expressions are evaluated at compile-time

Since constant expressions are always capable of being evaluated at compile-time, you may have assumed that constant expressions will always be evaluated at compile-time. Counterintuitively, this is not the case.

The compiler is only _required_ to evaluate constant expressions at compile-time in contexts that _require_ a constant expression.

- `const int x{ 3 + 4}` must be evaluated at compile-time, otherwise the value of x wont be know at compile-time and x wouldn't be usable in a constant expression.
- `int y {3 + 4}` may or may not be evaluated at runtime. As y is a non-const variable, it will never be used in a constant expression, even though its initializer is a constant expression, the compiler can decide to evaluate the initializer at compile-time or runtime.

The likelihood that an expression is fully evaluated at compile-time can be categorized as follows:

- Never: A non-constant expression where the compiler is not able to determine all values at compile-time.
- Possibly: A non-constant expression where the compiler is able to determine all values at compile-time (optimized under the as-if rule).
- Likely: A constant expression used in a context that does not require a constant expression.
- Always: A constant expression used in a context that requires a constant expression.

![[Pasted image 20250722102206.png]]

# 5.6 Constexpr variables

We can enlist the compiler’s help to ensure we get a compile-time constant variable where we desire one. To do so, we use the `constexpr` keyword (which is shorthand for “constant expression”) instead of `const` in a variable’s declaration. A **constexpr** variable is always a compile-time constant. As a result, a constexpr variable must be initialized with a constant expression, otherwise a compilation error will result.

Because functions normally execute at runtime, the return value of a function is not constexpr (even when the return expression is a constant expression). This is why `five()` is not a legal initialization value for `constexpr int f{ five()};` 

## Constexpr v/s Const

- `const` means that the value of an object cannot be changed after initialization. The value of the initializer may be known at ***compile-time or runtime***. The const object can be evaluated at runtime.
- `constexpr` means that the object can be used in a constant expression. The value of the initializer ***must be known at compile-time***. The constexpr object can be evaluated at runtime or compile-time.

### Best practice : 

- Any constant variable whose initializer is a constant expression should be declared as `constexpr`.

- Any constant variable whose initializer is not a constant expression (making it a runtime constant) should be declared as `const`.

- Caveat: In the future we will discuss some types that are not fully compatible with `constexpr` (including `std::string`, `std::vector`, and other types that use dynamic memory allocation). For constant objects of these types, either use `const` instead of `constexpr`, or pick a different type that is constexpr compatible (e.g. `std::string_view` or `std::array`).

## Const and constexpr function parameters

Normal function calls are evaluated at ***runtime***, with the supplied arguments being used to initialize the function’s parameters. Because the initialization of function parameters happens at runtime, this leads to two consequences:

1. `const` function parameters are treated as runtime constants (even when the supplied argument is a compile-time constant).
2. Function parameters cannot be declared as `constexpr`, since their initialization value isn’t determined until runtime.
	![[Pasted image 20250722105430.png]]



# 5.7 Intro to std::string

## Use `std::getline()` to input text

To get strings with whitespace use this.

- If using `std::getline()` to read strings, use `std::cin >> std::ws` input manipulator to ignore leading whitespace. This needs to be done for each `std::getline()` call, as `std::ws` is not preserved across calls.
- When extracting to a variable, the extraction operator (`>>`) ignores leading whitespace. It stops extracting when encountering non-leading whitespace.

- `std::getline()` does not ignore leading whitespace. If you want it to ignore leading whitespace, pass `std::cin >> std::ws` as the first argument. It stops extracting when encountering a newline.

# 5.8 Introduction to std::string_view



- Prefer `std::string_view` over `std::string` when you need a read-only string, especially for function parameters.
- A view is dependent on the object being viewed. If the object being viewed is modified or destroyed while the view is still being used, unexpected or undefined behavior will result.
- A `std::string_view` that is viewing a string that has been destroyed is sometimes called a **dangling** view.

## Warnings

- Do not initialize a `std::string_view` with a `std::string` literal, as this will leave the `std::string_view` dangling.

- It is okay to initialize a `std::string_view` with a C-style string literal or a `std::string_view` literal. It’s also okay to initialize a `std::string_view` with a C-style string object, a `std::string` object, or a `std::string_view` object, as long as that string object outlives the view.
- In this example, `sv` is again set to view `s`. `s` is then modified. When a `std::string` is modified, any views into that `std::string` are likely to be **invalidated**, meaning those views are now invalid or incorrect. Using an invalidated view will result in undefined behavior.
![[Pasted image 20250722114137.png]]
- If the `std::string` reallocates memory in order to accommodate the new string data, it will return the memory used for the old string data back to the operating system. Since the `std::string_view` is still viewing the old string data, it is now dangling (pointing to a now-invalid object).
- If the `std::string` does not reallocate memory, it will copy the new string data over the old string data (starting at the same memory address). The `std::string_view` will now be viewing the new string data (since it was placed at the same memory address as it was viewing), but it will not realize that the length of the `std::string` has probably changed. If the new string is longer than the old string, the `std::string_view` will now be viewing a substring of the new string (of the same length as the old string). If the new string is shorter than the old string, the `std::string_view` will now be viewing a superstring of the new string (consisting of the entire new string, plus whatever garbage characters are still in the memory beyond the end of the string).
- If an argument is a temporary that is destroyed at the end of the full expression containing the function call, the returned `std::string_view` must be used immediately, as it will be left dangling after the temporary is destroyed.

-` NOTE : C-style string literals live throughout the entire program.`

## View modification functions

Consider a window in your house, looking at an electric car sitting on the street. You can look through the window and see the car, but you can’t touch or move the car. Your window just provides a view to the car, which is a completely separate object.

Many windows have curtains, which allow us to modify our view. We can close either the left or right curtain to reduce what we can see. We don’t change what’s outside, we just reduce the visible area.

Because `std::string_view` is a view, it contains functions that let us modify our view by “closing the curtains”. This does not modify the string being viewed in any way, just the view itself.

- The `remove_prefix()` member function removes characters from the left side of the view.
- The `remove_suffix()` member function removes characters from the right side of the view.

Unlike real curtains, once `remove_prefix()` and `remove_suffix()` have been called, the only way to reset the view is by reassigning the source string to it again.

## `std::string_view` may or may not be null-terminated

- The ability to view just a substring of a larger string comes with one consequence of note: a `std::string_view` may or may not be null-terminated.

- A C-style string literal and a `std::string` are always null-terminated.  
- A `std::string_view` may or may not be null-terminated.
- ***WARNING*** Take care not to write any code that assumes a `std::string_view` is null terminated.
- If you have a non-null-terminated `std::string_view` and you need a null-terminated string for some reason, convert the `std::string_view` into a `std::string`.


## Insights : 

Things to remember about `std::string`:

- Initializing and copying `std::string` is expensive, so avoid this as much as possible.
- Avoid passing `std::string` by value, as this makes a copy.
- If possible, avoid creating short-lived `std::string` objects.
- Modifying a `std::string` will invalidate any views to that string.
- It is okay to return a local `std::string` by value.

Things to remember about `std::string_view`:

- `std::string_view` is typically used for passing string function parameters and returning string literals.
- Because C-style string literals exist for the entire program, it is always okay to set a `std::string_view` to a C-style string literal.
- When a string is destroyed, all views to that string are invalidated.
- Using an invalidated view (other than using assignment to revalidate the view) will cause undefined behavior.
- A `std::string_view` may or may not be null-terminated.







# Revision

## 5.1 Constant variables

- 2 types of constants
	1. Named constants : value associated with identifier
	2. Literal constants : value not associated with identifier.

- Const variables MUST be initialized, when defining.
- Dont make function params constant 
- Dont make return value as constant

## 5.2 Literals

-  Unlike most other literals (which are values, not objects), C-style string literals are const objects that are created at the start of the program and are guaranteed to exist for the entirety of the program.
## 5.4 As-if-rule and compile time optimization

- Compile time evaluation
- Constant Folding : evaluates expressions like 4 + 5 while compiling.
- Constant Propagation : replaces identifiers with their values. can produce a result optimizable further by constant folding.
- Dead-code optimization : removes line that have no use.

## 5.5 Constant expressions

