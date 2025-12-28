# Zyrox Template

A template for using [Zyrox Obfuscator](https://github.com/PeterHackz/Zyrox) in a CMake project. (x86, Linux)

This is just a demo, and the code is dummy for test purposes.

It is intended to help anyone who wants to use Zyrox, but is unsure how to set it up with CMake or deal with build systems.

## Prerequisites

install llvm:

```shell
sudo apt update
sudo apt install llvm-18 llvm-18-dev clang-18
```

## Usage

clone the repo:

```shell
git clone --recurse-submodules https://github.com/PeterHackz/zyrox-template.git
cd zyrox-template
```

initialize cmake:

```shell
cmake -S . -B build -DCMAKE_C_COMPILER=/usr/bin/clang -DCMAKE_CXX_COMPILER=/usr/bin/clang++
```

compile the project:

```shell
cmake --build build
```

yep, that simple :)

The obfuscated output will be in `template` executable.

You can run it with:

```shell
chmod 755 template
./template
```

# Contacts

-   Discord: `@s.b`
-   Email: `mail@peterr.dev` or `me@peterr.dev`
-   [Discord Server](https://discord.peterr.dev)
