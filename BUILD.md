# Elo programming language compiler and build tool
This is a console application. For now, it is implemented in [**Rust**](https://rust-lang.org/).
You need to use [**cargo**](https://doc.rust-lang.org/stable/cargo/) to build the project.

Don't worry, this project won't take long to compile. Rust is only a initial implementation for a working prototype.

Elo will feature [self-hosted compiler](https://en.wikipedia.org/wiki/Self-hosting_(compilers)) soon.

## Build instructions

### Dependencies
This compiler depends on:
- `libtcc` ([TCC](https://bellard.org/tcc/))
- [Clang](https://clang.llvm.org/) and/or [MSVC](https://visualstudio.microsoft.com/vs/features/cplusplus/) (Visual Studio, Visual C/C++) compilers insalled in the system and a linker

### Build
Use cargo to build the project for release.
```
cargo b -r
```

This will generate the final exetutable at `target/release/elo` (or `target\release\elo.exe`)

---

> Copyright(C) 2026 Igor Ferreira, Marcio Dantas 

> Licensed under [MIT License](https://choosealicense.com/licenses/mit/). Read [LICENSE](../LICENSE) for more information.
