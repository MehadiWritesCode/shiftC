# ShiftC — Requirements

## System Requirements

- OS      : Linux (Kali Linux / Ubuntu)
- GCC     : version 15+
- Flex    : version 2.6+
- Bison   : version 3.8+
- Make    : any version
- VS Code : recommended editor

## Install Dependencies

sudo apt update
sudo apt install gcc flex bison make -y

## Verify Installation

gcc --version
flex --version
bison --version
make --version

## Build Project

make

## Run Compiler

./shiftc tests/hello.sc

## Clean Build

make clean