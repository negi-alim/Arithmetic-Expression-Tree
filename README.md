# Arithmetic Expression Tree

A C++ program that constructs a **binary expression tree** from an arithmetic expression and displays its structure using **Preorder Traversal**.

## Features

- Builds a binary expression tree from an arithmetic expression.
- Supports the basic arithmetic operators:
  - Addition (`+`)
  - Subtraction (`-`)
  - Multiplication (`*`)
  - Division (`/`)
- Handles operator precedence correctly.
- Supports parentheses, including nested parentheses.
- Uses dynamically allocated nodes to construct the tree.
- Validates allowed characters and matching parentheses.
- Releases dynamically allocated memory after execution.

## How It Works

The program processes the input expression and identifies operators according to their precedence.

1. Removes surrounding parentheses when they enclose the entire expression.
2. Searches for addition and subtraction operators outside parentheses.
3. If no such operator exists, searches for multiplication and division.
4. Splits the expression into left and right subexpressions.
5. Creates child nodes and continues processing until the tree is constructed.

The resulting expression tree is displayed using **Preorder Traversal** (Root, Left, Right).

## Example

**Input:**

```text
(a+b)*(c+d)/e
```

**Output:**

```text
Expression Tree (Preorder Traversal):
/,*,+,a,b,+,c,d,e,
```

**Expression Tree Structure:**

```text
          /
         / \
        *   e
       / \
      +   +
     / \ / \
    a  b c  d
```

## Input Limitations

- Maximum input length: 19 characters.
- Only alphanumeric characters, arithmetic operators, and parentheses are accepted.
- Parentheses must be properly matched.
- Unary operators (such as `-a`) are not supported.
- The program performs basic input validation; it does not implement a complete arithmetic expression parser.

## Compilation and Execution

Compile using a C++ compiler with C++11 support:

```bash
g++ -std=c++11 Arithmetic-Expression-Tree.cpp -o ArithmeticExpressionTree
```

Run on Linux or macOS:

```bash
./ArithmeticExpressionTree
```

On Windows:

```bash
ArithmeticExpressionTree.exe
```

## Concepts Practiced

- Binary Trees
- Expression Trees
- Pointers and Dynamic Memory Allocation
- Recursion
- String Manipulation
- Operator Precedence
- Tree Traversal
- Input Validation

## Author

**Negar Alimohammadian**

[LinkedIn](https://www.linkedin.com/in/negar-alimohammadian-90a4b732b/)
