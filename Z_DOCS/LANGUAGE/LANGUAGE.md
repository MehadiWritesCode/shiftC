# ShiftLang — What It Is and How It Works

## What is ShiftLang?

ShiftLang is a small programming language. You write code in a file
with the `.sc` extension. When you run that file through ShiftC, it
turns your code into real C code, and then builds it into a program
you can run.

So think of ShiftLang like a "friendly" language on top of C. You write
simple, easy code, and ShiftC does the hard work of turning it into C.

## Why does ShiftLang exist?

- To learn how compilers work (lexer → parser → AST → code generation).
- To practice building a language from scratch using Flex and Bison.
- To see how one language (ShiftLang) can turn into another language (C)
  step by step.
- ShiftC also adds some code "mutation" — it changes variable names and
  adds extra junk code when it generates the final C file. This is a fun
  extra feature, not something normal compilers do.

## How does it work? (Step by step)

1. **You write a `.sc` file** — normal text, using ShiftLang keywords
   like `set`, `print`, `if`, `while`.
2. **Lexer reads the file** — it breaks your code into small pieces
   called tokens (like `set`, `x`, `=`, `10`).
3. **Parser checks the grammar** — it makes sure the tokens are in the
   right order and builds a tree (called AST) that represents your code.
4. **Semantic check** — the program checks for basic mistakes, like
   using a variable you never created, or dividing by zero.
5. **Mutation step** — variable names get changed to random new names,
   and some extra junk code gets added. This does not change what your
   program does, it just makes the C code look different.
6. **Code generation** — real C code is written into `output/output.c`.
7. **Build** — `gcc` compiles that C file into a real program.
8. **Run** — the program runs and shows you the output.

## What can you write in ShiftLang?

- Store numbers in variables (`set x = 10`)
- Do math (`+`, `-`, `*`, `/`, `%`)
- Compare things (`==`, `!=`, `>`, `<`, `>=`, `<=`)
- Use logic (`&&`, `||`, `!`)
- Print numbers and text (`print (x)`, `print ("hello")`)
- Take input from the user (`input x`)
- Make decisions (`if`, `else`)
- Repeat things (`while`, `for`)
- Stop or skip a loop (`break`, `continue`)
- Add comments to explain your code (`//` and `/* */`)

## What ShiftLang can NOT do

- No functions (you can't make your own reusable blocks of code yet).
- No arrays or lists.
- No decimal numbers, only whole numbers (integers).
- No `else if` — you have to put an `if` inside the `else` instead.
- You can't just write `x = 5`, you always need `set` before it.

## A simple example

```
set x = 10
set y = x + 5

if (x > y) {
    print ("x is bigger")
} else {
    print ("y is bigger")
}
```

This means:
- Create `x` and give it the value 10.
- Create `y` and give it the value of `x + 5`, so `y` is 15.
- Check if `x` is bigger than `y`. If yes, print one message.
  If no, print another message.

## How to try it yourself

```bash
make
./shiftc tests/hello.sc
```

This will build your `.sc` file, turn it into C code, compile it, and
run it for you in a new terminal window.

## Where to learn more

- `SHIFTLANG.md` — full syntax and rules, more technical detail.
- `REQUIREMENTS.md` — what tools you need installed to build this project.
- `tests/` folder — example `.sc` files you can read and run to learn.