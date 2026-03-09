*This project has been created as part of the 42 curriculum by rnovotny.*

# C++ Module 06 - C++ Casts

## Description

This project is part of the 42 C++ modules series, focusing on **type casting** in C++. The module explores the four types of C++ casts and their appropriate use cases through three progressive exercises.

The project demonstrates the fundamental differences between C-style casts and C++'s safer, more explicit casting operators:

- **Exercise 00**: `ScalarConverter` - Implements type conversion between scalar types (char, int, float, double) using `static_cast`
- **Exercise 01**: `Serializer` - Demonstrates pointer-to-integer serialization using `reinterpret_cast`
- **Exercise 02**: Type identification - Uses `dynamic_cast` to identify polymorphic types at runtime

### Key Concepts Covered

- **static_cast**: Compile-time type conversion between related types
- **reinterpret_cast**: Low-level reinterpretation of bit patterns
- **dynamic_cast**: Runtime type identification for polymorphic classes
- Type safety and when to use each cast type
- Handling special floating-point values (nan, inf)
- Polymorphism and virtual functions
- RTTI (Runtime Type Information)

## Instructions

### Compilation

Each exercise can be compiled independently using the provided Makefile:

```bash
# Navigate to an exercise directory
cd ex00  # or ex01, ex02

# Compile
make

# Run
./convert <arguments>  # ex00
./serialize            # ex01
./types                # ex02
```

### Compilation Flags

All exercises compile with:
```
c++ -Wall -Wextra -Werror -std=c++98
```

### Clean Up

```bash
make clean   # Remove object files
make fclean  # Remove object files and executable
make re      # Recompile from scratch
```

## Exercise Details

### Exercise 00: Conversion of Scalar Types
**Files**: `ScalarConverter.cpp`, `ScalarConverter.hpp`, `main.cpp`

**Features**:
- Static method `convert()` that takes a string literal
- Detects type: char, int, float, or double
- Converts to all four scalar types and displays results
- Handles special values: `nan`, `nanf`, `+inf`, `-inf`, `+inff`, `-inff`
- Non-instantiable class (private constructors)

**Cast Type Used**: `static_cast`  
**Why**: Converts between related numeric types with compile-time type checking

**Usage**:
```bash
./convert 0
# char: Non displayable
# int: 0
# float: 0.0f
# double: 0.0

./convert nan
# char: impossible
# int: impossible
# float: nanf
# double: nan

./convert 42.0f
# char: '*'
# int: 42
# float: 42.0f
# double: 42.0
```

### Exercise 01: Serialization
**Files**: `Serializer.cpp`, `Serializer.hpp`, `main.cpp`

**Features**:
- Static method `serialize(Data* ptr)` converts pointer to `uintptr_t`
- Static method `deserialize(uintptr_t raw)` converts back to `Data*`
- Non-instantiable class
- Includes a `Data` structure with multiple members
- Verifies pointer equality after round-trip conversion

**Cast Type Used**: `reinterpret_cast`  
**Why**: Required for converting between unrelated types (pointers ↔ integers)

**Usage**:
```bash
./serialize
# Original Data:
#   Address: 0x7ffeeb2d6958
#   ID: 42
#   Name: Test Data
#   Value: 3.14159
#
# Serialized: 140732744263000
#
# Deserialized Data:
#   Address: 0x7ffeeb2d6958
#   ID: 42
#   Name: Test Data
#   Value: 3.14159
#
# Success: Pointers match!
```

### Exercise 02: Identify Real Type
**Files**: `Base.cpp`, `Base.hpp`, `A.hpp`, `B.hpp`, `C.hpp`, `main.cpp`

**Features**:
- `Base` class with virtual destructor
- Three empty derived classes: `A`, `B`, `C`
- `generate()` function randomly instantiates A, B, or C
- `identify(Base* p)` identifies type using pointer
- `identify(Base& p)` identifies type using reference (no pointers allowed)
- No use of `<typeinfo>` header

**Cast Type Used**: `dynamic_cast`  
**Why**: Safely downcasts polymorphic types with runtime type checking

**Implementation Notes**:
- Pointer version: Returns `NULL` if cast fails
- Reference version: Throws `std::bad_cast` if cast fails (caught with try/catch)

**Usage**:
```bash
./types
# === Test 1: Generate and identify with pointer ===
# Generated type B
# Identify by pointer: B
# Identify by reference: B
#
# === Test 2: Generate and identify with pointer ===
# Generated type C
# Identify by pointer: C
# Identify by reference: C
```

## C++ Cast Types Summary

| Cast Type | Use Case | Safety | Example from Project |
|-----------|----------|--------|---------------------|
| `static_cast` | Related type conversions | Medium - compile-time checked | ex00: int → float |
| `reinterpret_cast` | Low-level bit reinterpretation | Low - no safety checks | ex01: Data* → uintptr_t |
| `dynamic_cast` | Polymorphic type identification | High - runtime checked | ex02: Base* → A* |
| `const_cast` | Remove/add const | N/A - not used in this module | - |

## Project Structure

```
CPP/06/
├── README.md
├── ex00/
│   ├── ScalarConverter.{cpp,hpp}
│   ├── main.cpp
│   └── Makefile
├── ex01/
│   ├── Serializer.{cpp,hpp}
│   ├── main.cpp
│   └── Makefile
└── ex02/
    ├── Base.{cpp,hpp}
    ├── A.hpp
    ├── B.hpp
    ├── C.hpp
    ├── main.cpp
    └── Makefile
```

## Technical Choices

### Why Separate Cast Types?

C++ provides four distinct cast operators instead of C-style casts `(type)value` because:

1. **Explicit Intent**: Each cast type clearly communicates what conversion is happening
2. **Compile-Time Safety**: Easier for compiler to catch errors
3. **Searchability**: Easy to find all casts in code (grep for `_cast`)
4. **Restrictions**: Each cast has specific limitations preventing misuse

### Cast Selection Rules

- **Use `static_cast`** when:
  - Converting between numeric types
  - Upcasting in inheritance hierarchy
  - Converting void* to typed pointer
  
- **Use `reinterpret_cast`** when:
  - Converting pointers to integers
  - Working with raw memory
  - Hardware-level programming
  
- **Use `dynamic_cast`** when:
  - Need runtime type checking
  - Safely downcasting polymorphic types
  - Implementing visitor pattern

- **Avoid C-style casts** because:
  - They try multiple cast types until one succeeds
  - No compile-time safety
  - Hard to search and audit

## Resources

### Official Documentation
- [C++ Type Conversions](https://en.cppreference.com/w/cpp/language/expressions#Conversions)
- [static_cast](https://en.cppreference.com/w/cpp/language/static_cast)
- [reinterpret_cast](https://en.cppreference.com/w/cpp/language/reinterpret_cast)
- [dynamic_cast](https://en.cppreference.com/w/cpp/language/dynamic_cast)
- [const_cast](https://en.cppreference.com/w/cpp/language/const_cast)

### Tutorials and Articles
- [C++ Casting Operators Explained](https://www.geeksforgeeks.org/casting-operators-in-cpp/)
- [When to Use Which Cast](https://stackoverflow.com/questions/332030/when-should-static-cast-dynamic-cast-const-cast-and-reinterpret-cast-be-used)
- [Understanding C++ Casts](https://www.cprogramming.com/tutorial/lesson11.html)
- [Floating Point Special Values](https://en.cppreference.com/w/cpp/numeric/math/NAN)

### AI Usage

AI assistance was used for the following tasks in this project:

- **Initial implementation**: AI generated the basic class structures for all three exercises, including the non-instantiable class pattern (private constructors)

- **Testing**: AI generated comprehensive test cases including:
  - Edge cases for scalar converter (boundary values, special floats)
  - Verification of deep copying in serialization
  - Multiple random type generations to demonstrate polymorphism

- **Documentation**: Assisted in creating:
  - Usage examples and expected outputs
  - This README file structure and content

All AI-generated code was thoroughly reviewed, tested, and modified to ensure correctness and compliance with 42 project requirements. The implementations were studied to understand the underlying concepts of C++ type casting.

## Notes

- All classes follow the Orthodox Canonical Form where applicable
- Non-instantiable classes use private constructors to prevent instantiation
- The code adheres to C++98 standard (no C++11 features like `nullptr`)
- No external libraries are used beyond the standard library
- Memory management is handled properly (no leaks in dynamic cast tests)
- Exception safety is maintained throughout

### Why This Module Matters

Understanding C++ casts is crucial because:
- They make code safer and more maintainable than C-style casts
- They reveal the programmer's intent clearly
- They help catch type errors at compile time
- They're essential for working with polymorphic hierarchies
- Modern C++ best practices strongly recommend using them

---

*Project completed as part of the 42 Common Core curriculum.*
