
# 1.1 Statements

- A computer program is a sequence of instructions that tell the computer what to do. A **statement** is a type of instruction that causes the program to _perform some action_.
- Compilers will sometimes report that an error has occurred on the line after the one where we’d conventionally fix the issue. If you can’t find the error on the line indicated, check the prior line.

# 1.2 Comments

- Multi-line style comments can not be nested. Consequently, the following will have unexpected results.
- Don’t use multi-line comments inside other multi-line comments. Wrapping single-line comments inside a multi-line comment is okay.
- Typically, comments should be used for three things. First, for a given library, program, or function, comments are best used to describe _what_ the library, program, or function, does. These are typically placed at the top of the file or library, or immediately preceding the function.
- Second, _within_ a library, program, or function described above, comments can be used to describe _how_ the code is going to accomplish its goal.
- Third, at the statement level, comments should be used to describe _why_ the code is doing something. A bad statement comment explains _what_ the code is doing. If you ever write code that is so complex that needs a comment to explain _what_ a statement is doing, you probably need to rewrite your statement, not comment it.

# 1.3 Introduction To Objects and Variables

- Values that are placed directly into the source code are called **literals**.
- Literals are the easiest way to provide values for your program, but they have some shortcomings. Literals are read-only values, so their values can’t be modified. Thus, if we want to store data in memory, we need some other way to do this.
- An object is “**created**” once actual storage has been reserved for the object’s use.
- In C++, the type of an object must be known at compile-time, and that type can not be changed without recompiling the program. This means an integer variable can only hold integer values (so the compiler knows how much memory that object requires).

# 1.4 Variable Assignment and Initialization

- By default, assignment copies the value on the right-hand side of the _= operator_ to the variable on the left-hand side of the operator. This is called **copy-assignment**.

## Initialization

When an object is defined, you can optionally provide an initial value for the object. The process of specifying an initial value for an object is called **initialization**, and the syntax used to initialize an object is called an **initializer**.
``
```
int a;         // default-initialization (no initializer)

// Traditional initialization forms:
int b = 5;     // copy-initialization (initial value after equals sign)
int c ( 6 );   // direct-initialization (initial value in parenthesis)

// Modern initialization forms (preferred):
int d { 7 };   // direct-list-initialization (initial value in braces)
int e {};      // value-initialization (empty braces)
```

- Default Initialization : leaves the variable with an indeterminate value ( garbage ).
- Copy Initialization : when initial value is provided after an equals sign.
	- Copy-initialization is also used whenever values are implicitly copied, such as when passing arguments to a function by value, returning from a function by value, or catching exceptions by value.
- Direct Initialization : when initial value is inside a parenthesis.
	- Direct-initialization is also used when values are explicitly cast to another type (e.g. via `static_cast`).
- List Initialization : using curly braces. This is called **list-initialization** (or **uniform initialization** or **brace initialization**).
- `int width{ 5 } // direct-list-initialization (preferred)`
- `int heigh = {6} // copy-list-initialization (rarely used)`
- When we see curly braces, we know we’re list-initializing an object.
## List-initialization disallows narrowing conversions

- Initializing an int with fractional value 4.5 requires narrowing as the .5 gets lost.
- It is **not** allowed using direct-list-initialization (gives compile-error). For others it will equate the int variable with 4. 
## Value-initialization and zero-initialization

When a variable is initialized using an empty set of braces, a special form of list-initialization called **value-initialization** takes place. In most cases, value-initialization will implicitly initialize the variable to zero (or whatever value is closest to zero for a given type). In cases where zeroing occurs, this is called **zero-initialization**.

## List-initialization is the preferred form of initialization in modern C++

List-initialization (including value-initialization) is generally preferred over the other initialization forms because it works in most cases (and is therefore most consistent), it disallows narrowing conversions (which we normally don’t want), and it supports initialization with a list of values .

- Prefer direct-list-initialization or value-initialization to initialize your variables.

NOTE : use list-init for 0 when value will be used and use zero-init when the value will be overwritten soon.

## Instantiation

The term **instantiation** is a fancy word that means a variable has been created (allocated) and initialized (this includes default initialization). An instantiated object is sometimes called an **instance**. Most often, this term is applied to class type objects, but it is occasionally applied to objects of other types as

## maybe_unused attribute

C++17 introduced the `[[maybe_unused]]` attribute, which allows us to tell the compiler that we’re okay with a variable being unused. The compiler will not generate unused variable warnings for such variables.

# 1.5 Intro to iostream

-  we use ``std::cout``, along with the **insertion operator (`<<`)**, to send the text Hello world! to the console to be printed.
## `std::cout` is buffered
- Consider a rollercoaster ride at your favorite amusement park. Passengers show up (at some variable rate) and get in line. Periodically, a train arrives and boards passengers (up to the maximum capacity of the train). When the train is full, or when enough time has passed, the train departs with a batch of passengers, and the ride commences. Any passengers unable to board the current train wait for the next one.

- This analogy is similar to how output sent to `std::cout` is typically processed in C++. Statements in our program request that output be sent to the console. However, that output is typically not sent to the console immediately. Instead, the requested output “gets in line”, and is stored in a region of memory set aside to collect such requests (called a **buffer**). Periodically, the buffer is **flushed**, meaning all of the data collected in the buffer is transferred to its destination (in this case, the console).

- This also means that if your program crashes, aborts, or is paused (e.g. for debugging purposes) before the buffer is flushed, any output still waiting in the buffer will not be displayed.

- The opposite of buffered output is unbuffered output. With unbuffered output, each individual output request is sent directly to the output device.

- Writing data to a buffer is typically fast, whereas transferring a batch of data to an output device is comparatively slow. Buffering can significantly increase performance by batching multiple output requests together to minimize the number of times output has to be sent to the output device.

## `std::endl` vs `\n`

Using `std::endl` is often inefficient, as it actually does two jobs: it outputs a newline (moving the cursor to the next line of the console), and it flushes the buffer (which is slow). If we output multiple lines of text ending with `std::endl`, we will get multiple flushes, which is slow and probably unnecessary.

- When outputting text to the console, we typically don’t need to explicitly flush the buffer ourselves. C++’s output system is designed to self-flush periodically, and it’s both simpler and more efficient to let it flush itself.
- `BEST PRACTICE` : Prefer `\n` over `std::endl` when outputting text to console.

## `std::cin` is buffered

Outputting data is a two staged process
- Data from each output request is added to the end of an output buffer.
- Later, data from the front of the buffer is flushed to the output device. `(FIFO)`
Inputting data is also a two staged process
- Individual characters we enter are pushed to the end of the buffer and the enter key is also stored as a `\n` character.
- The extraction operator `>>` removes the character from the front of the input buffer and converts them into a value that is assigned (via -copy assignment) to the associated variable.
- Each line of input data in the input buffer is terminated by a `'\n'` character.


# 1.6 Uninitialized variables and undefined behavior

Nothing much here. Just read if you want.

# 1.7 Keywords and naming identifiers

C++ reserves a set of 92 words (as of C++23) for its own use. These words are called **keywords** (or reserved words), and each of these keywords has a special meaning within the C++ language.

## Identifier naming rules

- The identifier can not be a keyword. Keywords are reserved.
- The identifier can only be composed of letters (lower or upper case), numbers, and the underscore character. That means the name can not contain symbols (except the underscore) nor whitespace (spaces or tabs).
- The identifier must begin with a letter (lower or upper case) or an underscore. It can not start with a number.
- C++ is case sensitive, and thus distinguishes between lower and upper case letters. `nvalue` is different than `nValue` is different than `NVALUE`.

## Identifier naming best practices

1. Variables and Functions have the same naming practice. Start with lowercase letters and if the name is multi-word, use camelCase or snake_case depending on codebase.
2. First letter capital is used generally for classes,structs enums etc.
3. Avoid naming identifiers starting with underscore.
4. Name should make clear what the value they are holding means.

	A good rule of thumb is to make the length of an identifier proportional to how specific and accessible the identifier is. This means:
	
	- An identifier that exists for only a few statements (e.g. in the body of a short function) can have a shorter name.
	- An identifier that is accessible from anywhere might benefit from a longer name.
	- An identifier that represents a non-specific number (e.g. anything the user provides) can have a shorter name.
	- An identifier that represents a specific value (e.g. the length of an inseam in millimeters) should have a longer name.

5. Avoid abbreviations, except when they are common and unambiguous.
6. Sometimes instead of creating a long ass variable name, its better to just drop a comment when declaring it.


# 1.8 Whitespace and basic formatting

- Quoted text separated by nothing but whitespace (spaces, tabs, or newlines) will be concatenated:
	- `std::cout << "Hello "`
	- `"world!"; // prints "Hello World!"`
- `NOT MUCH IN THIS MODULE EITHER READ IF REQUIRED`

# 1.9 Introduction to literals and operators

What are ‘”Hello world!”‘ and ‘5’? They are literals. A **literal** (also known as a **literal constant**) is a fixed value that has been inserted directly into the source code.

- A literal's value is placed directly into the executable. 
- `int x{ 5 }` and the `std::cout << x` will fetch x from memory.
- `cout << 5 ` will not fetch 5 from memory it will be inserted directly into executable.

Both `operator=` and `operator<<` (when used to output values to the console) return their left operand. Thus, `x = 5` returns `x`, and `std::cout << 5` returns `std::cout`. This is done so that these operators can be chained.

For example, `x = y = 5` evaluates as `x = (y = 5)`. First `y = 5` assigns `5` to `y`. This operation then returns `y`, which can then be assigned to `x`.

`std::cout << "Hello " << "world!"` evaluates as `(std::cout << "Hello ") << "world!"`. This first prints `"Hello "` to the console. This operation returns `std::cout`, which can then be used to print `"world!"` to the console as well.


# 1.10 Introduction to expressions

- `Subexpressions` : is an expression used as an operand.
	- `x = 4 + 5`. Here `x` and `4 + 5` are subexpressions.
- `Full exppression` : is an expression that is not a subexpression.
	- `x = 4 + 5` itself is an expression.
- `Compound expression` : is an expression that contains two or more uses of operators.
	- `x = 4 + 5` is also a compound expression.


# 1.11 Summary

Just read it not much to note.