# Requirements

Everything needed to build and run **ShiftC** on your machine.

## Operating System
- Linux (developed & tested on Kali/Ubuntu)
- Other Linux distros should work as long as the tools below are available
- Not tested on Windows or macOS

## Build Tools
| Tool | Minimum Version | Purpose |
|---|---|---|
| GCC | 15+ | Compiles ShiftC itself and the generated `output.c` |
| Flex | 2.6+ | Generates the lexer from `src/lexer.l` |
| Bison | 3.8+ | Generates the parser from `src/parser.y` |
| Make | any recent | Runs the build via `Makefile` |

## Check what you have
```bash
gcc --version
flex --version
bison --version
make --version
```

## Install (Debian / Ubuntu / Kali)
```bash
sudo apt update
sudo apt install build-essential flex bison
```

`build-essential` pulls in `gcc` and `make`. If your distro's repo has an
older GCC than 15, install a newer one via your distro's toolchain PPA or
build from source — ShiftC's generated code doesn't use bleeding-edge C
features, but GCC 15+ is what the project has been validated against.

## Runtime
- No extra runtime dependencies. Programs compiled from generated
  `output.c` are plain C binaries and run with just `libc`.
- `main.c` launches the compiled program's output inside a `konsole`
  terminal (`system("konsole -e bash -c '...'")`). This assumes `konsole`
  is installed and on your `PATH`. If you're not on KDE / don't have
  `konsole`, either install it or swap that line in `src/main.c` for
  your terminal emulator of choice (e.g. `xterm`, `gnome-terminal`), or
  uncomment the plain `system("./output/program")` call instead.

## Build & Run
```bash
make
./shiftc tests/hello.sc
```

## Optional
- A terminal emulator other than `konsole`, if you modify `main.c` as
  noted above.
- `git` if you're cloning the repo rather than downloading a source
  archive.