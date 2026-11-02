## Memory management

### Introduction
As one of our main "selling-points" of Elo, we are introducing a new memory management system as an attempt to minimize the DX harms that fully manual or high fidelity management models cause on programming languages, while keeping *acceptable* memory safety for trivial use.

The objective of Elo regarding memory safety is not to be a fully safe programming language. And this decision is intentional in order to preserve a good DX and provide liberty to the user. As described in its philosophy, Elo is supposed to _stay out of your way_ as much as possible.

Elo features a memory management model called **LMM**. It stands for _Lexical Memory Management_.

### Problems with existing approaches

**Garbage collection** solves memory safety completely. But introduces an
unnecessary overhead and non-deterministic collection times, affecting
performance and language runtime.

**Rust's ownership model** is powerful but too rigid. Enforcing strict ownership rules, even in cases where the programmer’s intent poses no real safety risk, creates constant friction with the compiler.

**Manual memory management** gives full control but offers no safety net,
leading to potentially unsafe scenarios.



---

LMM is our attempt at creating a middle ground. A system that provides safety in the places
that actually need to be safe. But offers **control** and almost **zero friction** for when
you want to get "off-grid".

### Model Description

LMM is a system that entirely takes care of the memory safety around of what we
call the _trivial use_ of the language. Nothing more, nothing less.

Trivial use means writing Elo without reaching for unsafe territory. No FFI calls, no raw pointer arithmetic, no intentional tricks to hide allocations from the compiler. In other words: the standard, everyday use of the language as it was purely designed to be used.

Within that boundary, LMM provides complete, automatic memory safety with almost zero friction. The user barely thinks about allocation or deallocation. The compiler handles everything.

This is why calling Elo a “memory-safe language” would be misleading. The goal was never to provide full safety, but **useful safety**: strong guarantees where they matter most, and no guardrails where they would only _get in the way_ of a specific intent.

---

LMM works by restricting use of dynamic memory to a fixed set of built-in dynamic types. Because the compiler knows every possible source of dynamic memory allocation, it can track every allocation statically, without any runtime bookkeeping.

The built-in dynamic types are:

| Name   | Type syntax | Initialization syntax | Description               |
|--------|-------------|-----------------------|---------------------------|
| List   | `[T]`       | `[a, b, c, ...]`      | Growable array            |
| Map    | `[K:V]`     | `[k: v, k: v, ...]`   | Growable dynamic hash-map |
| String | `string`    | `"lorem ipsum"` *     | Dynamic string            |

> \* Do not confuse double quotes (`"`) and single quotes (`'`). In Elo, double-quoted strings are dynamic `string` types and single-quoted strings are static `str` string literals.

This is similar to how scripting languages like Lua or JavaScript treat types like
`table` or `Object` as "first-class" primitives, allowing the runtime to track them.
The difference is that Elo does this at compile time with almost zero runtime overhead.

The model is built around one central rule: **a dynamic value's _lifetime_ is, by default, always tied to the scope that it was created in, and it ends automatically when that scope exits**.

When the default rule isn’t enough (for example, when a dynamic value needs to outlive the scope it was created in), the language provides simple tools to manage the lifetime of the values: `give`, which extends a lifetime to match the adequate context it is in at zero cost; and `clone`, which produces an independent deep copy with its own lifetime, also extended by the surrounding context. Outside of these two cases, memory management is entirely invisible to the user.

Next, we define the specifics of the model.

### 1. Automatic deallocation

When a dynamic instance goes out of scope, the compiler automatically inserts
the deallocation.

```
fn main() {
    let xs = [1, 2, 3] // dynamic value created here
    print(xs[0])
} // xs is automatically deleted
```

This also applies to structs that contain dynamic fields, as they are themselves
considered dynamic types.

```
struct Person { name: string, age: int }
//                    ^^^^^^ dynamic field makes Person a dynamic type

fn main() {
    let p = Person { name: "John", age: 30 }
    print(p.age)
} // p.name (string) is deleted here
```

### 2. Shallow copies and references

Any assignment or valid use of part of a dynamic value's memory creates a **reference** dynamic value. Both values refer to the same underlying allocation.

```
fn main() {
    let a = "Hello"
    let b = a        // b is a reference value, same memory as a
    let s = a[1..4]  // s is a reference value, same memory as a
} // a is freed here, b and s were just references to it
```

Pointers to dynamic instances follow the same rule — they reference the original
memory and are never responsible for freeing it:

```
fn add_and_print(xs: *mut [int], number: int) {
    xs.push(number)
    print(number)
}

fn main() {
    var xs = [1, 2, 3]
    add_and_print(&xs, 10)
} // xs is freed here
```

### 3. Lifetime management

By default, a dynamic value’s lifetime is entirely managed by the compiler.
It begins at creation and ends at scope exit.
But there are cases where the default rules are not enough.

#### 3.1. Extending lifetimes with `give` operator

If a dynamic value needs to outlive the scope it was created in, use `give`.
The `give` operator extends the value’s lifetime to match the lifetime of whatever
it is being assigned to:

```
fn main() {
    var result = "hello"
    if condition {
        let s = "goodbye"
        result = give s // s's lifetime is extended to match result's scope
    }
    print(result)
} // s and the original "hello" string are deleted here
```

Without `give`, this is a compilation error.

`give` has zero runtime cost. It is purely a compile-time instruction: no data is moved or copied, only the lifetime record is updated.


#### 3.2. Deep copies with `clone` operator

When you need a fully independent dynamic value, one that can be mutated and/or
outlive the original without affecting it, use `clone` operator.

```
fn main() {
    let a = "Elo"
    let b = clone a   // b owns independent memory
    a.push(' world!')
    
    print(a)  // "Elo world!"
    print(b)  // "Elo"
}
```

```
fn main() {
    var result = "hello" // creates a string
    if condition {
        let s = "Hello world"
        result = clone s   // s is cloned and its clone's lifetime is extended as well
    }
    print(result)
} // s and the original "hello" string are deleted here
```

Without `clone`, this is a compilation error.

Unlike `give`, `clone` has a runtime cost. It not only works as a compilation flag, but also executes a runtime operation to deep-copy the underlying allocation and create a new value.

#### 3.3. Returning dynamic values

Returning a dynamic instance from a function naturally extends its lifetime to
the caller's scope. `give` operator syntax is not needed when returning from a function.

```
fn get_array(): [int] {
    let a = [1, 2, 3]
    ret a   // a's lifetime is extended to the caller
}
 
fn main() {
    let x = get_array() // get_array() is considered a dynamic value creation
                        // because of its dynamic return type.
                        // That means it has an "owned" lifetime in *this* scope
} // x is deleted here
```

In contrast to that, you will need to use `give`/`clone` in case you want to extend the lifetime of
a dynamic value without using the function return.

```
fn get_array(x: *mut [int]) {
    let a = [1, 2, 3]
    *x = give a; // needed to create a lifetime extension via mutable parameter
}
```
