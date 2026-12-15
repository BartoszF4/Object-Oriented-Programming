# Object-Oriented Programming (C++)

This repository contains assignments and projects developed during the 3rd-semester Object-Oriented Programming course. The coursework bridges the gap between procedural memory management in C and advanced object-oriented paradigms in C++.

## Repository Structure

### 📁 [Lab 01 - Dynamic Stack (C)](./Lab-01-Dynamic-Stack-C)
Although the course focuses on C++, the introductory assignment serves as a rigorous recap of C memory management. 
- **Implementation (`Stack.c`, `Stack.h`)**: A dynamically allocating integer stack. The stack intelligently scales its capacity using `malloc` and `realloc` with a predefined growth factor rather than expanding cell-by-cell.
- **Testing Suite (`TestStack.c`)**: A comprehensive, custom test suite verifying LIFO behavior, proper capacity scaling, extreme value preservation, and safe failure handling when memory allocation bounds are exceeded.
- **Memory Safety**: Designed to be entirely leak-free, verified using `valgrind`.

### 📁 [Lab 02 - Dynamic Stack (C++)](./Lab-02-Dynamic-Stack-CPP)
This assignment refactors the procedural C stack from Lab 01 into a proper Object-Oriented C++ class architecture, serving as a transition into C++ paradigms.
- **OOP Refactoring (`Stack.cpp`, `Stack.h`)**: Encapsulates the stack state (elements array, size, capacity) into private member variables. Procedural `init()` and `destroy()` functions are replaced by a C++ `Constructor` and `Destructor` for automatic resource acquisition and release.
- **Memory Management**: Retains the underlying `malloc`/`realloc`/`free` allocation strategy to explicitly demonstrate low-level memory handling within a C++ class context (prior to the introduction of `new` and `delete` operators).
- **Testing Suite (`TestStack.cpp`)**: Extends the testing suite from Lab 01 using C++ syntax (`std::cout`, references) and introduces more exhaustive edge-case testing, including partial popping order verification and loop-based boundary testing up to specified limits.

### 📁 [Lab 03 - Copy Semantics & Debugging](./Lab-03-Copy-Semantics-CPP)
This module introduces the "Rule of Three" (Destructor, Copy Constructor, Copy Assignment Operator) to ensure safe deep-copy semantics and prevent dangling pointers or memory leaks during object duplication.
- **Copy Constructor**: Implements a deep copy of the stack elements. Optimized to allocate memory matching exactly the `size` of the source stack, rather than its full allocated `capacity`, to minimize memory footprint.
- **Copy Assignment Operator (`operator=`)**: Implements safe state assignment. Checks for self-assignment (`this == &other`) and reuses existing heap allocations when the target capacity is sufficient, strictly avoiding unnecessary `free()` and `malloc()` calls.
- **Advanced Test Suite (`TestStack.cpp`)**: Comprehensive tests for edge cases: assigning larger to smaller stacks, smaller to larger, handling empty stacks, and verifying self-assignment immunity.
- **GDB Debugging (`DebugDemo.cpp`)**: Analyzes the implicit invocation of copy constructors and assignment operators when passing objects by value versus by reference.

### 📁 [Lab 04 - Complex Numbers & Operator Overloading](./Lab-04-Complex-Numbers)
This module explores C++ operator overloading and constant correctness by implementing a mathematical `Complex` number class from scratch.
- **Mathematical Operations**: Implements compound assignment operators (`+=`, `-=`, `*=`, `/=`) as member functions, and standard binary arithmetic operations (`+`, `-`, `*`, `/`) as non-member functions to support symmetric operations (e.g., `a + 7.2` and `7.2 + a`).
- **Stream & Comparison Overloads**: Custom global overloads for the stream insertion operator (`<<`) and equality/inequality operators (`==`, `!=`).
- **Polar Coordinates**: Includes member functions to calculate and return the amplitude (magnitude) and phase (angle in radians) using the standard `<cmath>` library.
- **Strict Unit Testing (`TestComplex.cpp`)**: Features an exhaustive custom testing suite. It verifies standard arithmetic, constant object interoperability, floating-point precision equivalence, self-assignment, and complex chained mutations such as `(a += b) += c` versus `a += b += c`.

### 📁 [Lab 05 - Polynomial & Sparse Storage](./Lab-05-Polynomial)
This module builds on operator overloading from Lab 04 and applies it to a `Poly` class representing a polynomial, designed to work with a given test program.
- **Sparse Storage (`Poly.cpp`, `Poly.h`)**: Only non-zero coefficients are kept, in a `std::map<unsigned, double>` keyed by exponent. A polynomial like `x^1000 + 6x^350 + 15` occupies 3 entries instead of 1001. Setting a coefficient to zero erases its entry, so results such as `p1 - p1` collapse to an empty polynomial.
- **Element Access via Proxy**: `p[i] = value` and `double c = p[i]` both work on a non-const polynomial. A nested `CoefficientProxy` class distinguishes reads from writes, so a missing coefficient reads as `0` without being inserted into the map. A separate `const` overload of `operator[]` supports const objects.
- **Arithmetic Operators**: Compound assignment (`+=`, `-=`, `*=`) as member functions, and binary `+`, `-`, `*` as non-member functions. A non-explicit `Poly(double)` constructor enables mixed expressions such as `p1 + 2.4` and `5.3 - p1`. Self-subtraction (`p -= p`) is handled safely.
- **Evaluation & Output**: `operator()(double x)` evaluates the polynomial at a point. The stream insertion operator prints terms from the highest exponent down, with correct signs and without redundant parts (`x` instead of `1x^1`, no `0x^2`), and prints `0` for the zero polynomial.
- **Pass-by-Value Safety**: Because the class holds only a `std::map`, the compiler-generated copy constructor, copy assignment and destructor perform correct deep copies (Rule of Zero), so passing a `Poly` by value is safe. The binary operators rely on this by taking their left operand by value.
- **Testing (`TestPoly.cpp`)**: Provided test program covering coefficient access on const and non-const objects, addition, subtraction, multiplication with scalars and polynomials, and evaluation at a point. Verified with `valgrind` (no leaks).

### 📁 [Lab 06 - Matrix & Reference Counting](./Lab-06-Matrix)
This module implements a two-dimensional `Matrix` class backed by reference counting (Copy-on-Write), custom exception handling, and contiguous dynamic memory allocation without STL containers.
- **Reference Counting & Copy-on-Write (`Matrix.cpp`, `Matrix.h`)**: Uses an internal `SharedData` control block storing the matrix buffer, dimensions, and active reference counter. Copy construction and copy assignment share underlying memory in $O(1)$ time, while mutating operations call `detach()` to clone data only when `referenceCount > 1`.
- **Contiguous 2D Memory Allocation**: Allocates a row pointer array (`new double*[rows]`) paired with a single contiguous data block (`new double[rows * columns]()`), providing fast cache-friendly access and clean deallocation via `delete[]`.
- **Read/Write Element Access via Proxy**: Overloads `operator()(row, col)` using a nested `ElementReference` proxy class for non-const matrices alongside a `const` overload, ensuring that reading elements from a shared matrix never triggers unnecessary data copying.
- **Arithmetic, Comparison & Stream I/O**: Implements `+`, `-`, `*`, `+=`, `-=`, `*=`, `==`, `!=`, formatted stream output (`<<`), and exception-safe stream input (`>>`) supporting file and string streams.
- **Custom Exception Hierarchy (`MatrixExceptions.h`)**: Defines a base `MatrixException` deriving from `std::runtime_error` with dedicated subclasses (`InvalidDimensionsException`, `IndexOutOfRangeException`, `SizeMismatchException`, `MultiplicationMismatchException`, and `ReadFailureException`).
- **Comprehensive Unit Testing (`TestMatrix.cpp`)**: Verifies reference count increments/releases, copy-on-write isolation, self-operations (`m += m`, `m -= m`, `m *= m`), rectangular matrix multiplication, file stream reading, and every custom exception path.

### 📁 [Lab 07 - Template Map & Associative Container](./Lab-07-Template-Map)
This module introduces C++ class templates by implementing a header-only generic associative container `Map<Key, Value>` from scratch without relying on STL containers.
- **Generic Singly-Linked List Storage (`Map.h`)**: Stores key-value pairs in dynamically allocated `Node` structures. Implements deep-copy semantics via a copy constructor, destructor, and exception-safe copy assignment operator using the copy-and-swap idiom.
- **Duplicate Prevention & Pointer Lookup**: `add(key, value)` returns `false` and preserves the existing record when a duplicate key is inserted, while `find(key)` returns a mutable pointer (`Value*`) to the stored entry or `nullptr` if the key does not exist.
- **Domain Models (`Employee`, `Book`)**: Demonstrates container reusability across two distinct domains: an employee registry keyed by numeric ID (`Map<unsigned int, Employee>`) and a library catalog keyed by book title (`Map<std::string, Book>`) featuring a scoped `Book::Status` enum (`onBookshelf` / `borrowed`).
- **Testing & Edge Cases (`TestMap.cpp`)**: Verifies copy construction, assignment, in-place entry updates via `find()`, duplicate key rejection, missing key queries on empty and populated containers, and library book status transitions.

---

## Compilation & Execution
You can compile the Lab projects using standard GNU compilers with strict warning flags. For example, to compile Lab 07:

```bash
g++ -g -Wall -pedantic Book.cpp Employee.cpp TestMap.cpp -o map_test
./map_test
```
