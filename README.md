<p align="center"><img src="./assets/icon.png" width="128"></p>
[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)

# ShiftC Compiler

A metamorphic compiler built in C using Flex and Bison.
ShiftC takes `.sc` source files and transforms the code through lexical analysis, parsing, IR generation, and code mutation.

**Author:** MD. Mehadi Hasan 📧 mehadi.hasan.engr@gmail.com

## 📚 Quick Docs

| Folder | Covers |
|---|---|
| [`Z_DOCS/CORE`](./Z_DOCS/CORE) | How the compiler itself works (Lexer, Parser, AST, IR, Codegen, Mutate, Main, Makefile) |
| [`Z_DOCS/LANGUAGE`](./Z_DOCS/LANGUAGE) | How to use ShiftLang (.sc) — syntax, overview, requirements |
| [`Z_DOCS/THEORY`](./Z_DOCS/THEORY) | Background on Flex, Bison, and generated files |

Full breakdown with links to every doc is further down in the [📚 Documentation](#-documentation) section.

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
│   ├── mutate.h      # Mutation definitions
│   ├── codegen.c     # Code generation
│   ├── codegen.h     # Codegen definitions
│   └── main.c        # Entry point
├── tests/            # Sample ShiftLang source files
├── output/
├── Z_DOCS/           # Full documentation (see below)
│   ├── CORE/
│   ├── LANGUAGE/
│   └── THEORY/
├── Makefile
├── LICENSE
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

## 🖼️ Input & Output Example

**Input (`.sc` file):**

![ShiftLang input example](./assets/input.png)

**Output (parsing → AST → semantic check → generated C → program run):**

![ShiftC output example](./assets/output.png)

**Program Run (user typing input while the compiled program runs):**

![ShiftC runtime input example](./assets/runtime_input.png)


## ✨ Features

- Lexical Analysis (Flex)
- Parsing + AST Generation (Bison)
- Intermediate Representation (IR) with semantic checks
- Code Mutation / Transformation
- C Code Generation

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

## 📚 Documentation

Full docs live in [`Z_DOCS/`](./Z_DOCS), split into three folders.
Use this table for fast lookup:

### 🧠 CORE — how the compiler itself works
| Doc | Covers |
|---|---|
| [`LEXER.md`](./Z_DOCS/CORE/LEXER.md) | `src/lexer.l` — tokenizing `.sc` source |
| [`PARSER.md`](./Z_DOCS/CORE/PARSER.md) | `src/parser.y` — grammar rules & AST building |
| [`AST.md`](./Z_DOCS/CORE/AST.md) | `ast.h` / `ast.c` — tree structure & node types |
| [`IR.md`](./Z_DOCS/CORE/IR.md) | `ir.c` — semantic checks & symbol table |
| [`CODE_GEN.md`](./Z_DOCS/CORE/CODE_GEN.md) | `codegen.c` — AST → generated C code |
| [`MUTATE.md`](./Z_DOCS/CORE/MUTATE.md) | `mutate.c` — variable renaming & junk code |
| [`MAIN.md`](./Z_DOCS/CORE/MAIN.md) | `main.c` — the full pipeline entry point |
| [`MAKEFILE.md`](./Z_DOCS/CORE/MAKEFILE.md) | Build targets & build order |

### 💻 LANGUAGE — using ShiftLang (.sc)
| Doc | Covers |
|---|---|
| [`LANGUAGE.md`](./Z_DOCS/LANGUAGE/LANGUAGE.md) | What ShiftLang is, why it exists, easy overview |
| [`SYNTAX_REFERENCE.md`](./Z_DOCS/LANGUAGE/SYNTAX_REFERENCE.md) | Full syntax & semantics rules |
| [`REQUIREMENTS.md`](./Z_DOCS/LANGUAGE/REQUIREMENTS.md) | Tools needed to build & run |

### 📖 THEORY — background on the tools used
| Doc | Covers |
|---|---|
| [`FLEX.md`](./Z_DOCS/THEORY/FLEX.md) | Flex/lexer theory & examples |
| [`BISON.md`](./Z_DOCS/THEORY/BISON.md) | Bison/parser theory & examples |
| [`GENERATED_FILES.md`](./Z_DOCS/THEORY/GENERATED_FILES.md) | What `lex.yy.c` / `parser.tab.*` are |

## 📄 License

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)

Copyright © 2026 **Md. Mehadi Hasan**.

This project is licensed under the [GNU General Public License v3.0](./LICENSE).

## 👤 Author

**Made by MD. Mehadi Hasan**
📧 mehadi.hasan.engr@gmail.com