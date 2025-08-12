
# 21.1 Intro to operator overloading

Using function overloading to overload operators is called **operator overloading**.

## Resolving overloaded operators

- If _all_ of the operands are fundamental data types, the compiler will call a built-in routine if one exists. If one does not exist, the compiler will produce a compiler error.
- If _any_ of the operands are program-defined types (e.g. one of your classes, or an enum type), the compiler will use the function overload resolution algorithm

##  What are the limitations on operator overloading

1. Any of the operators can be overloaded except, ternary, sizeof, scope(::), member selector (.), pointer member selector, typeid, and the casting operators.l
2. We can only overload pre-existing operators.
3. **Atleast one** of the operands in an overloaded operator must be a user-defined type.
4. Not possible to change the number of operands an operator supports.
5. All  operators keep their default precedence and  associativity.
### Best practices
- When overloading operators, it’s best to keep the function of the operators as close to the original intent of the operators as possible.
- If the meaning of an overloaded operator is not clear and intuitive, use a named function instead.
- Finally, overloaded operators should return values in the way that is consistent with the original operators. Operators that do not modify their operands (e.g. arithmetic operators) should generally return results by value.
- Operators that modify their leftmost operand (e.g. pre-increment, any of the assignment operators) should generally return the leftmost operand by reference.

# 21.2 Overloading the arithmetic operators using friend functions

- Just re-implement the examples. very lite

# 21.3 Overloading operators using normal functions

## Best practice

- Prefer overloading operators as normal functions instead of friends if it’s possible to do so without adding additional functions.

# 21.4 Overloading IO operators

- Check the examples.

## Guarding against partial extraction

- The problem of partial extraction is : suppose for our point class, for input i provide, (4.0b,5,6).
- The 4.0 will be read, then  because of the b, the extraction fails to extract it, so m_y is copy assigned the value 0.0 and input stream is set to failure mode, so the value for m_z remains same as the old value.

So how might we avoid this? One way is to make our operations transactional. A **transactional operation** must either completely succeed or completely fail -- no partial successes or failures are allowed. This is sometimes known as “all or nothing”. If a failure occurs at any point during the transaction, prior changes made by the operation must be undone.

- Do the examples.

# 21.5 Overloading operators using member functions

Overloading operators using a member function is very similar to overloading operators using a friend function. When overloading an operator using a member function:

- The overloaded operator must be added as a member function of the left operand.
- The left operand becomes the implicit *this object
- All other operands become function parameters.

When to use what ? 

- **Not everything can be overloaded as a friend function**
	-  Like (=),([]),(->) operators. You must overload them as member functions.
- **Not everything can be overloaded as a member function**
	-  Like the (I/O) operators. Since the overloaded operator must be added as the member of the **left** operand. And we cannot modify the STL.

**Rule of thumb** : 

- If you’re overloading assignment (=), subscript ([]), function call (()), or member selection (->), do so as a member function.
- If you’re overloading a unary operator, do so as a member function.
- If you’re overloading a binary operator that does not modify its left operand (e.g. operator+), do so as a normal function (preferred) or friend function.
- If you’re overloading a binary operator that modifies its left operand, but you can’t add members to the class definition of the left operand (e.g. operator<<, which has a left operand of type ostream), do so as a normal function (preferred) or friend function.
- If you’re overloading a binary operator that modifies its left operand (e.g. operator+=), and you can modify the definition of the left operand, do so as a member function.

# 21.9 Overloading subscript operator

`int& operator[](int index)`

- Why is the return type a reference ? 
- any value on the left hand side of an assignment statement must be an l-value (which is a variable that has an actual memory address). Because the result of operator[] can be used on the left hand side of an assignment (e.g. `list[2] = 3`), the return value of operator[] must be an l-value. As it turns out, references are always l-values, because you can only take a reference of variables that have memory addresses. So by returning a reference, the compiler is satisfied that we are returning an l-value.



# 21.12 Overloading the  assignment operator

The **copy assignment operator** (operator=) is used to copy values from one object to another _already existing object_.

## Copy assignment vs Copy constructor

The purpose of the copy constructor and the copy assignment operator are almost equivalent -- both copy one object to another. However, the copy constructor initializes new objects, whereas the assignment operator replaces the contents of existing objects.

The difference between the copy constructor and the copy assignment operator causes a lot of confusion for new programmers, but it’s really not all that difficult. Summarizing:

- If a new object has to be created before the copying can occur, the copy constructor is used (note: this includes passing or returning objects by value).
- If a new object does not have to be created before the copying can occur, the assignment operator is used.

## Self assignment problem : 

- Self assigning an object to itself causes problems when it is dynamically allocating memory.
- For example, if we have a class MyString, which allocates space for string on construction, and releases memory on destructor, in its assignment operator, if we code it as follows : 
```cpp
MyString& MyString::operator= (const MyString& str)
{

	// if data exists in the current string, delete it
	if (m_data) delete[] m_data;

	m_length = str.m_length;
	m_data = nullptr;

	// allocate a new array of the appropriate length
	if (m_length)
		m_data = new char[static_cast<std::size_t>(str.m_length)];

	std::copy_n(str.m_data, m_length, m_data); // copies m_length elements of str.m_data into m_data

	// return the existing object so we can chain this operator
	return *this;
}
```

- since, we're deleting `m_data` and both `m_data` and `str.m_data` are the same things, it causes  the string to be deleted before copying.

## Detecting and handling self-assignment

- By checking `this == &str`, we're checking for self-assignment, and in those cases we wont move forward with the implementation.

## The implicit copy assignment operator

Unlike other operators, the compiler will provide an implicit public copy assignment operator for your class if you do not provide a user-defined one. This assignment operator does memberwise assignment (which is essentially the same as the memberwise initialization that default copy constructors do).

`**Note**` that if your class has const members, the compiler will instead define the implicit `operator=` as deleted. This is because const members can’t be assigned, so the compiler will assume your class should not be assignable.


# 21.13 Shallow v/s.  Deep Copying

## Shallow Copying : 

Because C++ does not know much about your class, the default copy constructor and default assignment operators it provides use a copying method known as a memberwise copy (also known as a **shallow copy**). This means that C++ copies each member of the class individually (using the assignment operator for overloaded operator=, and direct initialization for the copy constructor). When classes are simple (e.g. do not contain any dynamically allocated memory), this works very well.


```md
Note that because these default versions work just fine for copying this class, there’s really no reason to write our own version of these functions in this case.

However, when designing classes that handle dynamically allocated memory, memberwise (shallow) copying can get us in a lot of trouble! This is because shallow copies of a pointer just copy the address of the pointer -- it does not allocate any memory or copy the contents being pointed to!
```


## Deep Copying : 

One answer to this problem is to do a deep copy on any non-null pointers being copied. A **deep copy** allocates memory for the copy and then copies the actual value, so that the copy lives in distinct memory from the source. This way, the copy and source are distinct and will not affect each other in any way. Doing deep copies requires that we write our own copy constructors and overloaded assignment operators.


## Rule of Three :

If a class requires a user-defined destructor, copy constructor, or copy assignment operator, then it probably requires all three. This is why. If we’re user-defining any of these functions, it’s probably because we’re dealing with dynamic memory allocation. We need the copy constructor and copy assignment to handle deep copies, and the destructor to deallocate memory.

## Summary : 

- The default copy constructor and default assignment operators do shallow copies, which is fine for classes that contain no dynamically allocated variables.
- Classes with dynamically allocated variables need to have a copy constructor and assignment operator that do a deep copy.
- Favor using classes in the standard library over doing your own memory management.