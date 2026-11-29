# Arbitrary Precision Calculator

## Overview

The Arbitrary Precision Calculator (APC) is a C-based command-line application designed to perform arithmetic operations on integers of virtually unlimited size.

Unlike traditional calculators that rely on built-in data types such as `int`, `long`, or `long long`, this project represents numbers using a Doubly Linked List, enabling calculations on extremely large integers without overflow limitations.

The project demonstrates the implementation of core arithmetic algorithms and data structure concepts from scratch without using any external Big Integer libraries.

---

## Problem Statement

Built-in numeric data types have fixed storage limits.

For example:

```c
long long num = 9223372036854775807;
```

Any value exceeding this limit causes overflow.

This project solves that problem by storing each digit of a number in a node of a Doubly Linked List and performing arithmetic manually, similar to how calculations are performed on paper.

---

## Features

### Addition
- Handles large positive integers
- Supports negative operands
- Implements carry propagation

Example:

```text
999999999999999999
+
1

Result:
1000000000000000000
```

---

### Subtraction
- Borrow handling
- Leading zero removal
- Sign determination

Example:

```text
1000000000000
-
999999999999

Result:
1
```

---

### Multiplication
- Digit-by-digit multiplication
- Carry propagation
- Positional shifting
- Partial product accumulation

Example:

```text
123456789
x
987654321

Result:
121932631112635269
```

---

### Division
- Division by zero detection
- Quotient generation
- Repeated subtraction approach

Example:

```text
1000 / 10

Result:
100
```

---

### Sign Handling

Supports:

```text
+12345
-12345
```

Operations supported:

```text
+ + +
+ + -
- + +
- + -
```

---

## Data Structures Used

### Doubly Linked List

Each digit of a number is stored in a node.

Example:

Number:

```text
123456
```

Stored as:

```text
Head
 ↓

+---+---+    +---+---+    +---+---+
| 1 | o----->| 2 | o----->| 3 | o-----> ...
+---+---+    +---+---+    +---+---+

Tail
```

### Benefits

- Dynamic memory allocation
- No size limitation
- Easy backward traversal
- Efficient arithmetic operations

---

## Project Structure

```text
Arbitrary-Precision-Calculator
│
├── main.c
├── apc.c
├── apc.h
├── add.c
├── sub.c
├── mul.c
├── div.c
└── README.md
```

### File Description

| File | Purpose |
|--------|----------|
| main.c | Program execution and operator handling |
| apc.h | Structure definitions and function declarations |
| apc.c | Linked list utility functions |
| add.c | Addition implementation |
| sub.c | Subtraction implementation |
| mul.c | Multiplication implementation |
| div.c | Division implementation |

---

## Algorithms Used

### Addition Algorithm

1. Traverse both numbers from right to left.
2. Add corresponding digits.
3. Store carry.
4. Insert result digit at beginning.

### Subtraction Algorithm

1. Compare operands.
2. Perform digit-wise subtraction.
3. Borrow when required.
4. Remove leading zeros.

### Multiplication Algorithm

1. Multiply each digit of operand 1 with operand 2.
2. Generate partial products.
3. Apply positional shifts.
4. Add all partial products.

### Division Algorithm

1. Compare dividend and divisor.
2. Perform repeated subtraction.
3. Count successful subtractions.
4. Generate quotient.

---

## Compilation

Compile all source files:

```bash
gcc main.c apc.c add.c sub.c mul.c div.c -o apc
```

---

## Execution

Syntax:

```bash
./apc <operand1> <operator> <operand2>
```

Examples:

### Addition

```bash
./apc 999999999999999999 + 1
```

### Subtraction

```bash
./apc 1000000000000 - 999999999999
```

### Multiplication

```bash
./apc 12345678 x 87654321
```

### Division

```bash
./apc 1000000 / 100
```

---

## Sample Output

### Example 1

```bash
$ ./apc 123456789123456789 + 987654321987654321

1111111111111111110
```

### Example 2

```bash
$ ./apc 999999999999999999 x 99

98999999999999999901
```

---

## Error Handling

The project handles:

- Invalid command-line arguments
- Invalid operators
- Division by zero
- Empty operands
- Non-numeric input
- Memory allocation failures

---

## Concepts Demonstrated

- Data Structures
- Doubly Linked Lists
- Dynamic Memory Allocation
- Big Integer Arithmetic
- Command Line Processing
- Modular Programming
- Algorithm Design
- Memory Management
- Pointer Manipulation

---

## Learning Outcomes

Through this project, the following concepts were explored:

- Designing custom numeric representations
- Implementing arithmetic algorithms manually
- Working with linked data structures
- Managing dynamic memory efficiently
- Building modular C applications

---

## Future Enhancements

- Modulus (%) operation
- Exponentiation
- Square Root
- Expression Evaluation
- Floating Point Support
- Scientific Calculator Features
- Performance Optimizations

---

## Author

**Balla Harsha Vardhan**

C Programmer | Data Structures & Algorithms Enthusiast

---

## License

This project is intended for educational and learning purposes.
