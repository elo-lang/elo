# Typing & Semanthics

---

## Typing

### Categorization and casting

#### Categories
Types in Elo are categorized into 2 main categories and their corresponding subcategories:

1. **Compound types**
- pointer: `*T`, `*mut T`
- sequence: `{T}`, `{T; n}`
- sum type: `T?`, `O!E`
- dynamic: `[T]`, `[K:V]`, `string`
- function: `fn(A, ...): R`

1. **Primitive types**
- signed integer: `int` `i8` `i16` `i32` `i64`
- unsigned integer: `uint` `u8` `u16` `u32` `u64`
- floating-point: `float` `f32` `f64`
- textual: `char` `str`
- logic: `bool`

#### Type casting

#### Explicit type casting Rules
Explicit type cast is allowed when casting:

1. Any integer into any integer
3. Any integer into any floating-point and vice-versa
3. Any integer into bool and vice-versa
3. Any floating-point into bool
4. `char` into `u8`

The implicit type casting are also included here.

#### Automatic type inference (implicit type casting)

Elo's type-checker is meant to automatically infer implicit casts between types that are safe to cast automatically.

Elo performs implicit casting only when the value identity is guaranteed to be preserved

Automatic cast is done when casting:

1. Unsigned with size X into signed with size >=2X
1. Unsigned with size X into unsigned with size >=X
1. Signed of size X into a floating-point with
   size >=X
1. Signed with size X into signed with size >=X
1. Unsigned of size X into any floating-point with
   size >=2X
1. `char` into `u32`
1. `u8` into `char`
1. `*mut T` into `*T`

Otherwise, you must use explicit cast or the cast is just not possible.

To make an explicit cast in Elo, use the `as` keyword:
```
foo as i32
bar as str
baz as u8
```


Automatic casting examples:
```
struct Person {
  name: str, age: i64
}

let x: u32 = 50
let p = Person { name: 'bob', age: x }; // auto cast rule #1
//                                 ^
```

```
struct Vector2 { x, y: f64 }

let x: u16 = 69
let y: u16 = 420
let v2 = Vector2 { x: x, y: y } // auto cast rule #3
//                    ^     ^
```

## Errors as values in Elo
Elo provides a couple different **sum types** (a.k.a. container types) that are supposed to help the user manage values in the language more concisely.

Elo recommends the user to adopt a system of **value-based error handling** (often called "errors as values") as the error handling paradigm.

Here's a simple table comparing the sum types
syntax between different programming languages and the
syntax we're willing to implement in Elo.

Legend:
- `O`: Type on success
- `E`: Type on failure
- `T`: Any type

| Description          | Zig       | Swift              | Rust           | Elo   |
|----------------------|-----------|--------------------|----------------|-------|
| Optional type        | `?T`      | `optional<T>`      | `Option<T>`    | `T?`  |
| success/fail wrapper | `E!O` **  | `throws(E) -> O`   | `Result<O, E>` | `O!E` |

> ** In Zig you can't put types that are different from `anyerror`, which is inherently different from the concept in other languages including Elo.

### Usage

### Optional value
Optional values (`T?`) allow **nullable** values in Elo programming language.

Optional values are explicitly expressed using `some` and `none` keyword expressions.

- Create a variable that contains an optional type:
```
let o: int? = 10;
```
> The value `10` in this variable is not an `int`. Actually it is an `int?`. But the optional value is inferred because of the type annotation.

- You can explicitly specify if the value is present by using the keyword `some` if needed:
```
let o: int? = some 10;
```

- To specify the absence of the optional value, use the keyword `none`:
```
let o: int? = none;
```

- Passing an optional value into something that expects the inner type will not work:
```
fn foo(a: int) { ... }

let x: int? = 10;
foo(x) // error
```

### Result value
Result state values (`O!E`) are used to describe a value that means the result of an operation that can fail or not.

Normally, you would use this type as the return of a function that may fail.

```
fn is_10(i: int): int!str {
    if i == 10 {
        ret i
    } else {
        ret 'sorry, i is not 10'
    }
}
```

The compiler automatically detects which type you are returning and assigns it to the designated variant of the result state.

If the type after `ret`/`return` is the one specified by the OK variant of the result state, it assigns it to the OK variant and returns. The same for the error variant. Otherwise it is an error.

If success-variant type and error-variant type are the same, you will need to specify the variant using the keywords `ok` and `fail`.

```
fn is_10(i: int): int!int {
    if i == 10 {
        ret ok i
    } else {
        ret fail 10
    }
}
```

### Handling

#### `try` operator
`try` keyword acts upon an expression of type `T?` or `O!E` and tries to extract the present/success value from the sum type value.

`try` operator can have 3 different in case of failure (finding an error/absent value):
1. Crashes the program.
1. Short-circuits execution, by returning the error/absent value from the current function (only if return type is compatible).
1. Uses the default value specified by `else` keyword right after it.

```
fn may_fail_1(): int!str { ... }
fn may_fail_2(): int!str {
    let x = try may_fail_1()
    // short circuits in case of fail, because return type is compatible with the error variant.
}

fn not_so_sure(): int? {
    let value = try may_fail_2();
    // Crashes in case of fail, return type is not compatible
}

fn main() {
    let x = try not_so_sure() else 0;
    // Expression is 0 in case of failure because of else guard
}
```

#### Pattern matching

Pattern matching is the complete way of handling sum types in Elo programming language.

```
fn may_fail(): int?str { ... }
fn not_so_sure(): int? { ... }

fn main() {
    let x = not_so_sure();
    let y = may_fail();
    
    match x {
        some value {
            print("Value is present and it it \(value)")
        }
        some 10 {
            print("Value is exactly 10")
        }
        else => print("Something else")
    }
    
    match y {
        ok o => print("Value if ok: \(o)")
        err e => print("Value if err: \(e)")
        else => print('Something else')
    }
}

```

Read more about pattern matching in Elo [here](./patmatching.md).

