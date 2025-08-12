****
# 21.1 Intro to smart pointers and move semantics

- Pointer variables have no inherent mechanism to clean up after themselves.
- For example : if a function has too many branches, and we miss to clear the memory before returning from that branch, it could lead to memory leak.

- We're planning to use destructors in our favor, by clearing the dynamic memory held by the pointer in the destructor.

Consider a class whose sole job was to hold and “own” a pointer passed to it, and then deallocate that pointer when the class object went out of scope. As long as objects of that class were only created as local variables, we could guarantee that the class would properly go out of scope (regardless of when or how our functions terminate) and the owned pointer would get destroyed.


- Check the first draft of our `Auto_ptr1` class. 
- As long as an object of type `Auto_ptr1` is a local variable (Auto duration), the resource will be guaranteed to be destroyed at the end of the block it is declared in, regardless of how the function terminates, even if it terminates early.

## Smart pointer

 A **Smart pointer** is a composition class that is designed to manage dynamically allocated memory and ensure that memory gets deleted when the smart pointer object goes out of scope. (Relatedly, built-in pointers are sometimes called “dumb pointers” because they can’t clean up after themselves).


Our smart pointer class seems to solve a big problem and doesn't introduce new ones, or does it ? 

#### Remember

If we dont provide a copy constructor, compiler generates the default one.

- It does **shallow** copy. i.e it copies each member of the object to the new object ,so the new pointer points to the same address, now whenever one of them will go out of scope and free the memory, the other one will be left dangling.

Now there are some other problems :

If we were to delete the copy constructor and assignment operator, and we were to write a copy constructor of our own, 

1. How would we return an `Auto_ptr1` object ? It would get deleted when the function call finishes.
2. We could return a pointer `Resource*`, but then we might forget to delete it, which was the whole point of using `Auto_ptr1`.
3. Returning it by value is the only thing that makes sense, but then we make shallow copies, duplicated pointers, and crashes.
4. We could overload the assignment operator and copy constructor to make deep copies, but copying can be expensive and may not be desirable and we dont want needless copies of objects just to return an `Auto_ptr1` from the function.


## Move Semantics

What if, instead of having our copy constructor and assignment operator copy the pointer (“copy semantics”), we instead transfer/move ownership of the pointer from the source to the destination object? This is the core idea behind move semantics. **Move semantics** means the class will transfer ownership of the object rather than making a copy.


- Read the `Auto_ptr2` move semantics implementation.


## Problems with `std::auto_ptr`

1. As `auto_ptr` implements move semantics through `operator=` and `copy constructors`, passing `std::auto_ptr` by value transfers ownership to the function parameter, and then its lost when that parameter goes out of scope.
2. `auto_ptr` always deletes its contents using non-array delete, this means it wont work correctly with dynamic arrays.


# 22.2 R-value references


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


## R-value refereces

- Created using double ampersand
- `int x { 5 }`
- `int& lref { x } // lvalue ref`
- `int&& rref { 5 } // rvalue ref`

_NOTE_ : r-value references cannot be initialized using an l-value.


### Useful properties of r-value refs : 

1. They extend the life-span of the object they are initialized with to the life-span of the r-value reference.
2. `non-const` r-value references allow you to modify the r-value.


## R-value references as function parameters

R-value references are more often used as function parameters. This is most useful for function overloads when you want to have different behavior for l-value and r-value arguments.

## R-value reference variables are l-values

- The type of an object and its value category are independent.
- So an rvalue ref like : `int &&rref { 5 } `, is of type `int&&` but its category is `l-value`.

### Recapping the binding combinations

- Non-const l-value references can only bind to non-const l-values.
- Const l-value references can bind to non-const l-values, const l-values, and r-values.
- R-value references can only bind to r-values.



# 22.3 Move constructors and move assignments

## Recapping copy constructors and copy assignment

Copy constructors are used to initialize a class by making a copy of an object of the same class. Copy assignment is used to copy one class object to another existing class object. By default, C++ will provide a copy constructor and copy assignment operator if one is not explicitly provided. These compiler-provided functions do shallow copies, which may cause problems for classes that allocate dynamic memory. So classes that deal with dynamic memory should override these functions to do deep copies.

- Look at the example, given.

Let’s take a closer look. There are 6 key steps that happen in this program (one for each printed message):

1. Inside generateResource(), local variable res is created and initialized with a dynamically allocated Resource, which causes the first “Resource acquired”.
2. Res is returned back to main() by value. We return by value here because res is a local variable -- it can’t be returned by address or reference because res will be destroyed when generateResource() ends. So res is copy constructed into a temporary object. Since our copy constructor does a deep copy, a new Resource is allocated here, which causes the second “Resource acquired”.
3. Res goes out of scope, destroying the originally created Resource, which causes the first “Resource destroyed”.
4. The temporary object is assigned to mainres by copy assignment. Since our copy assignment also does a deep copy, a new Resource is allocated, causing yet another “Resource acquired”.
5. The assignment expression ends, and the temporary object goes out of expression scope and is destroyed, causing a “Resource destroyed”.
6. At the end of main(), mainres goes out of scope, and our final “Resource destroyed” is displayed.


## Move constructors and move assignment

The goal of the move constructor and move assignment is to move ownership of the resources from one object to another (which is typically much less expensive than making a copy).

Defining a move constructor and move assignment work analogously to their copy counterparts. However, whereas the copy flavors of these functions take a const l-value reference parameter (which will bind to just about anything), the move flavors of these functions use non-const rvalue reference parameters (which only bind to rvalues).

The move constructor and move assignment operator are simple. Instead of deep copying the source object (`a`) into the destination object (the implicit object), we simply move (steal) the source object’s resources. This involves shallow copying the source pointer into the implicit object, then setting the source pointer to null.

1. Inside generateResource(), local variable res is created and initialized with a dynamically allocated Resource, which causes the first “Resource acquired”.
2. Res is returned back to main() by value. Res is move constructed into a temporary object, transferring the dynamically created object stored in res to the temporary object. We’ll talk about why this happens below.
3. Res goes out of scope. Because res no longer manages a pointer (it was moved to the temporary), nothing interesting happens here.
4. The temporary object is move assigned to mainres. This transfers the dynamically created object stored in the temporary to mainres.
5. The assignment expression ends, and the temporary object goes out of expression scope and is destroyed. However, because the temporary no longer manages a pointer (it was moved to mainres), nothing interesting happens here either.
6. At the end of main(), mainres goes out of scope, and our final “Resource destroyed” is displayed.

## When are the move constructor and move assignment called?

The move constructor and move assignment are called when those functions have been defined, and the argument for construction or assignment is an rvalue. Most typically, `this rvalue will be a literal or temporary value.`

The copy constructor and copy assignment are used otherwise (when the argument is an lvalue, or when the argument is an rvalue and the move constructor or move assignment functions aren’t defined).


## Implicit move constructor and move assignment operator

The compiler will create an implicit move constructor and move assignment operator if all of the following are true:

- There are no user-declared copy constructors or copy assignment operators.
- There are no user-declared move constructors or move assignment operators.
- There is no user-declared destructor.

These functions do a **memberwise** move, which behaves as follows:

- If member has a move constructor or move assignment (as appropriate), it will be invoked.
- Otherwise, the member will be copied.

Notably, this means that **pointers will be copied, not moved!**


## The key insight behind move semantics

You now have enough context to understand the key insight behind move semantics.

If we construct an object or do an assignment where the argument is an l-value, the only thing we can reasonably do is copy the l-value. We can’t assume it’s safe to alter the l-value, because it may be used again later in the program. If we have an expression “a = b” (where b is an lvalue), we wouldn’t reasonably expect b to be changed in any way.

However, if we construct an object or do an assignment where the argument is an r-value, then we know that r-value is just a temporary object of some kind. Instead of copying it (which can be expensive), we can simply transfer its resources (which is cheap) to the object we’re constructing or assigning. This is safe to do because the temporary will be destroyed at the end of the expression anyway, so we know it will never be used again!

- It is an optimization opportunity


## Move functions should always leave both objects in a valid state

- What happens if we dont set `a.m_ptr = nullptr` ? 
	- When the destructor for `a` is called, it will delete whatever `a` was pointing to. So the object eventually gets destroyed.

> When implementing move semantics, it is important to ensure the moved-from object is left in a valid state, so that it will destruct properly (without creating undefined behavior).

## Automatic l-values returned by value may be moved instead of copied

- Sometimes what variables are returned by value, even though they're l-values, the compiler `moves` them instead of `copying` since they were gonna be destroyed anyways.

## Disabling copying

- It is sometimes desirables to delete the copy constructor and copy assignment functions to ensure copies aren't made.

> - Do the full example of `DynamicArray`

## Deleting the move constructor and move assignment

- Same way we delete the copy constructor using `delete` keyword.

_NOTE_  : if we delete the copy constructor, the compiler will **not**
generate an implicit move constructor. Therefore when deleting the copy constructor, it is important to be explicit about what behavior you want from your move constructors.
#### Key insight
>The **rule of five** says that if the copy constructor, copy assignment, move constructor, move assignment, or destructor are defined or deleted, then each of those functions should be defined or deleted.

#### Issues with move semantics and `std::swap` `Advanced`

- We cannot use `std::swap()` because it demands object to be `move constructible` and `move assignable`, it means it will call the move constructor when swapping, and since we're using it in ***creating the move constructor***, it goes to infinite-recursion.
- We can use our own `swap()` function.



# 22.4 `std::move`



```cpp
template <typename T>
void mySwapCopy(T& a, T& b)
{
	T tmp { a }; // invokes copy constructor
	a = b; // invokes copy assignment
	b = tmp; // invokes copy assignment
}
```

- doubt to gpt : Why does the compiler use copy constructor and assignment by default ? 
- answer : **Because** all involved expressions (`a`, `b`, `c`) are **lvalues**, and C++ will not use move operations unless you **explicitly opt in** via `std::move`.

>Why is copy semantics slower than move semantics if the default copy constructor makes a `shallow copy` ? It is because since it is unsafe to make a shallow copy, the containers like strings, vectors do not do a `shallow copy` they do a `deep copy`.
## `std::move`

**Because** all involved expressions (`a`, `b`, `c`) are **lvalues**, and C++ will not use move operations unless you **explicitly opt in** via `std::move`.

- In C++11, std::move is a standard library function that ==casts (using static_cast) its argument into an r-value reference==, so that move semantics can be invoked. Thus, we can use std::move to cast an l-value into a type that will prefer being moved over being copied. std::move is defined in the utility header.

```cpp
template <typename T>
void mySwapMove(T& a, T& b)
{
	T tmp { std::move(a) }; // invokes move constructor
	a = std::move(b); // invokes move assignment
	b = std::move(tmp); // invokes move assignment
}
```

- First, we transfer ownership from `a` to `tmp` , `a` points to `nullptr`
- then we give ownership of `b` to `a`. `b` points to `nullptr`
- finally b gets the ownership of `tmp` and `tmp` points to `nullptr` and then its destructed.

## Moved from objects will be in a valid, but possibly indeterminate state

`std::move()` gives a hint to the compiler that the programmer doesn’t need the value of an object any more. Only use `std::move()` on persistent objects whose value you want to move, and do not make any assumptions about the value of the object beyond that point. It is okay to give a moved-from object a new value (e.g. using `operator=`) after the current value has been moved.

## Where else is std::move useful?

std::move can also be useful when sorting an array of elements. Many sorting algorithms (such as selection sort and bubble sort) work by swapping pairs of elements. In previous lessons, we’ve had to resort to copy-semantics to do the swapping. Now we can use move semantics, which is more efficient.


# 22.5 `std::unique_ptr`


-  The defining characteristic of a smart pointer is that it manages a dynamically allocated resource provided by the user of the smart pointer, and ensures the dynamically allocated object is properly cleaned up at the appropriate time (usually when the smart pointer goes out of scope).
- Because of this, smart pointers should never be dynamically allocated themselves (otherwise, there is the risk that the smart pointer may not be properly deallocated, which means the object it owns would not be deallocated, causing a memory leak).

## `std::unique_ptr`

`std::unique_ptr` is the C++11 replacement for `std::auto_ptr`. It should be used to manage any dynamically allocated object that is not shared by multiple objects. ==That is, `std::unique_ptr` should completely own the object it manages, not share that ownership with other classes==. `std::unique_ptr` lives in the `<memory>` header.

>Because std::unique_ptr is designed with move semantics in mind, copy initialization and copy assignment are disabled. If you want to transfer the contents managed by std::unique_ptr, you must use move semantics. In the program above, we accomplish this via std::move (which converts res1 into an r-value, which triggers a move assignment instead of a copy assignment).

## Accessing the managed object

- `operator*` : used to return reference to the resource being managed.
- `operator->` : used to return pointer to the resource being managed.
-  `std::unique_ptr` has a cast to `bool` that returns true if the `std::unique_ptr` is managing a resource.

### Best practice

Favor std::array, std::vector, or std::string over a smart pointer managing a fixed array, dynamic array, or C-style string.

## `std::make_unique`

This templated function constructs an object of the template type and initializes it with the arguments passed into the function.

### Best practice

Use std::make_unique() instead of creating std::unique_ptr and using new yourself.

## Passing `std::unique_ptr` to a function

- Since the copy constructor is deleted, you'll have to just `move` the resource to the parameter.
- The function takes ownership of the object, and the as soon as it ends, the parameter is deleted and so is the resource, you wouldn't want that most of the time.
- You could pass `std::unique_ptr` by `const reference` (which allows the function to use the object w/o assuming ownership), but its better to pass the resource itself.
>To get a raw pointer from `std::unique_ptr` use the `get()` member function.


## Mis-using `std::unique_ptr`

1. Avoid multiple objects managing same resource
2. Don't delete resource from underneath the `std::unique_ptr`

>Note : `std::make_unique()` prevents both of the above cases from happening inadvertently.



# 22.6 `std::shared_ptr`

>Unlike std::unique_ptr, which is designed to singly own and manage a resource, std::shared_ptr is meant to solve the case where you need multiple smart pointers co-owning a resource.

- Internally, std::shared_ptr keeps track of how many std::shared_ptr are sharing the resource. As long as at least one std::shared_ptr is pointing to the resource, the resource will not be deallocated, even if individual std::shared_ptr are destroyed. As soon as the last std::shared_ptr managing the resource goes out of scope (or is reassigned to point at something else), the resource will be deallocated.

>BEST PRACTICE : 
  Always make a copy of an existing std::shared_ptr if you need more than one std::shared_ptr pointing to the same resource.

- Creating the shared ptr from the resource's pointer will lead to the new shared pointer not knowing that there's another shared pointer pointing to the same resource and will delete it on dying.


## `std::make_shared`

- Better and more safe like make_unique.
- Faster as well
- Do use.
## Digging into `std::shared_ptr`

- Internally uses 2 pointers
	1. To the resource
	2. to a `control block` : tracks the count of pointers pointing to the resource.


# 22.7 Circular dependency issues with `std::shared_ptr` , and `std::weak_ptr`

## Circular references

A **Circular reference** (also called a **cyclical reference** or a **cycle**) is a series of references where each object references the next, and the last object references back to the first, causing a referential loop. The references do not need to be actual C++ references -- they can be pointers, unique IDs, or any other means of identifying specific objects.

In the context of shared pointers, the references will be pointers.


## So what is `std::weak_ptr` for anyway?

>`std::weak_ptr` was designed to solve the “cyclical ownership” problem described above

- A ==std::weak_ptr is an observer== -- it can observe and access the same object as a std::shared_ptr (or other std::weak_ptrs) but ==it is not considered an owner==. Remember, when a std::shared pointer goes out of scope, it only considers whether other std::shared_ptr are co-owning the object. std::weak_ptr does not count!
## Using `std::weak_ptr`

- cannot directly use it, they don't have `->` operator.
- Need to cast it to `std::shared_ptr`.
- Use the `lock()` member function to cast it.
- Now no circular reference, since it is a viewer not an owner.
- lucy can be deleted since only `shared_ptr lucy` is holding it, and same for ricky.

## Avoid dangling pointer with `std::weak_ptr`

- The same dangling pointer problem that happens with dumb pointers could occur for `weak_ptr` too, as it cannot extend the lifetime of a resource.
- But there's a method `std::weak_ptr::expired()` which helps us check if the `weak_ptr` has a valid object or not, this is implemented with the help of the `control_block` or `reference count` as weak pointer do have access to that. 


# Summary

- A smart pointer class is a composition class that is designed to manage dynamically allocated memory, and ensure that memory gets deleted when the smart pointer object goes out of scope.

- Copy semantics allow our classes to be copied. This is done primarily via the copy constructor and copy assignment operator.

- Move semantics mean a class will transfer ownership of the object rather than making a copy. This is done primarily via the move constructor and move assignment operator.

- std::auto_ptr is deprecated and should be avoided.

- An r-value reference is a reference that is designed to be initialized with an r-value. An r-value reference is created using a double ampersand. It’s fine to write functions that take r-value reference parameters, but you should almost never return an r-value reference.

- If we construct an object or do an assignment where the argument is an l-value, the only thing we can reasonably do is copy the l-value. We can’t assume it’s safe to alter the l-value, because it may be used again later in the program. If we have an expression “a = b”, we wouldn’t reasonably expect b to be changed in any way.

- However, if we construct an object or do an assignment where the argument is an r-value, then we know that r-value is just a temporary object of some kind. Instead of copying it (which can be expensive), we can simply transfer its resources (which is cheap) to the object we’re constructing or assigning. This is safe to do because the temporary will be destroyed at the end of the expression anyway, so we know it will never be used again!

- You can use the delete keyword to disable copy semantics for classes you create by deleting the copy constructor and copy assignment operator.

- std::move allows you to treat an l-value as r-value. This is useful when we want to invoke move semantics instead of copy semantics on an l-value.

- std::unique_ptr is the smart pointer class that you should probably be using. It manages a single non-shareable resource. std::make_unique() (in C++14) should be preferred to create new std::unique_ptr. std::unique_ptr disables copy semantics.

- std::shared_ptr is the smart pointer class used when you need multiple objects accessing the same resource. The resource will not be destroyed until the last std::shared_ptr managing it is destroyed. std::make_shared() should be preferred to create new std::shared_ptr. With std::shared_ptr, copy semantics should be used to create additional std::shared_ptr pointing to the same object.

- std::weak_ptr is the smart pointer class used when you need one or more objects with the ability to view and access a resource managed by a std::shared_ptr, but unlike std::shared_ptr, std::weak_ptr is not considered when determining whether the resource should be destroyed.