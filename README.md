<p align=center><img width="260" src="design/elo-icon-text-bw.png"></p>
<h4 align=center><strong><em>Building software intuitively</em></strong></h4>

**Elo** is a compiled systems programming language designed to stay out of your way. It gives you the performance and control of a low-level language without the friction that usually comes with it. A clean syntax, a focused standard library, and a memory model that works for you and not against you.

```elo
fn main() {
    print('Elo, world!')
}
```

Visit our website at [elo-lang.github.io](https://elo-lang.github.io/)

## Highlights

- **Lexical Memory Management**: automatic, deterministic memory management with no runtime overhead and no compiler wrestling
- **Clean, expressive syntax**: Designed to be readable and writable with as little friction as possible
- **Efficient compilation**: [TCC](https://bellard.org/tcc/) backend for fast iteration, [Clang/LLVM](https://clang.llvm.org/) for high-performance, optimized releases
- **interoperability & compatibility with C**: Work with C libraries with almost no noise

## Documentation
Since this project is still a work in progress, we are still working on how the language will look and feel to the user. For now, we have a simple **design documentation** (design docs) meant to showcase what we expect to have implemented for Elo.

Elo is still a work in progress. The design documentation describes what the language is intended to look and feel like. Think of it as a spec rather than a manual. A lot of it reflects real, working behavior, but most parts are still being implemented and decided on. Read it with that in mind.

Read the [design docs](./design/README.md).

### Building from source-code

#### Compiler build instructions
Read them [here](./rt/BUILD.md).

#### Runtime library build instructions
Read them [here](./rt/README.md).

### Pre-built releases
Elo programming language does not offer pre-built releases yet.
Stay tuned for more soon.

---

> Copyright(C) 2026 Igor Ferreira, Marcio Dantas

> Licensed under [MIT License](https://choosealicense.com/licenses/mit/). Read [LICENSE](./LICENSE) for more information.
