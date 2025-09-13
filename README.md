# 🧮 Calculator Interpreter Project

## 📚 About

This project is a **calculator interpreter** developed for the university subject **Compilers and Interpreters**. It demonstrates the fundamental concepts of compiler construction by implementing a simple language for arithmetic expressions.

## 🛠️ Components

- **Lexer (`calc.lex`)**  
  Defines rules to tokenize input (numbers, operators, identifiers). Processed by Lex/Flex.

- **Parser (`calc.y`)**  
  Specifies the grammar for valid expressions and statements. Processed by Yacc/Bison, which generates the parser code (`calc.tab.c`, `calc.tab.h`).

- **Bison Integration**  
  The interpreter uses Bison to perform syntax analysis. Functions like `initBison()` and `finBison()` are used to initialize and finalize the Bison parser. The main parsing loop is invoked with `yyparse()`.

- **Symbol Table & Data Structures**  
  - `ts.c`, `tabla_hash_encadenamiento.c`: Symbol table for variable storage.
  - `pila.c`, `lista.c`: Stack and list utilities.

- **Calculator Logic**  
  - `calculadora.c`, `main.c`: Core logic for evaluating expressions and managing interpreter commands.

- **Headers**  
  - `.h` files declare functions and data structures.

- **Build System**  
  - `makefile` automates compilation.

- **Test Input**  
  - `input.txt` contains sample expressions.

## ⚙️ How It Works

1. **Reads input** (arithmetic expressions or statements).
2. **Tokenizes** the input using the lexer (Flex).
3. **Parses** tokens according to the grammar using the Bison-generated parser.
4. **Evaluates** expressions, supporting variables and assignments.
5. **Manages a symbol table** for variable storage.
6. **Outputs results** or errors.

## 🎓 Educational Purpose

This project is a practical exercise in compiler theory, covering:
- Lexical analysis (Flex)
- Syntax analysis (Bison)
- Semantic actions (evaluation)
- Symbol table management

It provides hands-on experience with the tools and techniques used in building interpreters and compilers.

## 🚀 Getting Started

1. Run `make` to build the project.
2. Execute the resulting program, providing input via `input.txt` or interactively.

---

*Developed for the Compilers and Interpreters course.*