# Elo programming language runtime
This is the implementation of the underlying
software that will run with the compiled Elo program you create.
It manages program initialization, memory and special types.

## Structure
  - **`src`**: Runtime implementation source-code, meant to be pre-compiled to a library file somewhere in your compiler installation.
  - **`include`**: Base runtime headers, also meant to be located in the compiler's installation. Crucial for the C backend generation of Elo's compiler.

## Build instructions

### Dependencies
- C standard library

### Build
Compile `nob.c` with any modern C compiler and run the build.
```console
$ gcc -o nob nob.c
$ ./nob
```

This will create the static libraries for all supported platforms inside `bin` directory.

---

> Copyright(C) 2026 Igor Ferreira, Marcio Dantas 

> Licensed under [MIT License](https://choosealicense.com/licenses/mit/). Read [LICENSE](../LICENSE) for more information.
