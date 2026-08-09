## 📄 License

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)

Copyright © 2026 **Md. Mehadi Hasan**.

This project is licensed under the [GNU General Public License v3.0](./LICENSE).

# ShiftC Compiler

A metamorphic compiler built in C using Flex and Bison.
ShiftC takes `.sc` source files and transforms the code
through lexical analysis, parsing, IR generation, and
code mutation.

## 📁 Project Structure

```
shiftC/
├── src/
│   ├── lexer.l       # Lexer rules (Flex)
│   ├── parser.y      # Grammar rules (Bison)
│   ├── ast.c         # AST implementation
│   ├── ast.h         # AST definitions
│   ├── ir.c          # IR generation
│   ├── ir.h          # IR definitions
│   ├── mutate.c      # Code mutation
│   ├── codegen.c     # Code generation
│   └── main.c        # Entry point
├── tests/
│   └── hello.sc      # Sample ShiftLang source
├── output/
├── Makefile
└── README.md
```

## 💻 Language: ShiftLang (.sc)

```
set x = 10
set y = x + 5
if (x > y) {
    print (x)
}
```

## ✨ Features

- Lexical Analysis (Flex)
- Parsing + AST Generation (Bison)
- Intermediate Representation (IR)
- Code Mutation / Transformation
- Control Flow Graph (CFG)

## ⚙️ Requirements

- GCC 15+
- Flex 2.6+
- Bison 3.8+
- Make
- Linux (Kali/Ubuntu)

## ▶️ Build & Run

```
make
./shiftc tests/hello.sc
```

## 🔄 Compiler Phases

Lexer → Parser → AST → IR → Mutate → CodeGen

## 👤 Author

**Made by MD. Mehadi Hasan**
📧 mehadi.hasan.engr@gmail.com
