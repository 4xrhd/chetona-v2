# Language Specification

## 1. Program Structure

A valid runnable program must include:

```chetona
aromvho() {
    // statements
    shomapti();
}
```

`aromvho()` is the required entrypoint.

## 2. Keywords

- `aromvho` start/main
- `shomapti` return/end
- `dhoro`, `var` variable declaration
- `shorto` if
- `natuva`, `nahole` else-if
- `onno_thay` else
- `ghurnon` while
- `jotokhon` for
- `prodorshon` print
- `grohon` input into existing variable
- `grohon_shobdo` read string
- `grohon_shonkhya` read number
- `shotto` true
- `mithya` false

## 3. Data Types

Runtime types:

- Number (`double` internally)
- String
- Boolean

## 4. Variables

Declaration:

```chetona
dhoro x = 10;
var name = "Chetona";
```

Assignment (must already exist):

```chetona
x = x + 1;
```

Assigning to an undefined variable raises runtime error.

## 5. Expressions and Operators

Symbol operators:

- Arithmetic: `+ - * / %`
- Comparison: `== != > < >= <=`

Textual operator functions:

- `shonkolon(a,b)` -> `+`
- `biyojon(a,b)` -> `-`
- `gunon(a,b)` -> `*`
- `vabhon(a,b)` -> `/`
- `mod(a,b)` -> `%`
- `shomota(a,b)` -> `==`
- `boro(a,b)` -> `>`
- `choto(a,b)` -> `<`

Operator precedence (high to low):

1. Primary values / calls / parenthesized expressions
2. `* / %`
3. `+ -`
4. `> < >= <=` and textual `boro/choto/shomota`
5. `== !=`

## 6. Control Flow

If / else-if / else:

```chetona
shorto(x > 10) {
    prodorshon("big");
} natuva(x == 10) {
    prodorshon("equal");
} onno_thay {
    prodorshon("small");
}
```

While loop:

```chetona
ghurnon(x < 5) {
    x = x + 1;
}
```

For loop syntax:

```chetona
jotokhon(dhoro i = 0; i < 10; i = i + 1) {
    prodorshon(i);
}
```

Notes:

- The initializer must be a declaration (`dhoro`/`var ... = ...;` inside the header).
- Update must be assignment form: `identifier = expression`.

## 7. Input/Output

Print:

```chetona
prodorshon("Hello");
prodorshon(123);
```

Input as expression:

```chetona
dhoro name = grohon_shobdo();
dhoro n = grohon_shonkhya();
```

Input into existing variable:

```chetona
dhoro age = 0;
grohon(age);
```

Behavior of `grohon(variable);`:

- if variable currently stores number -> reads numeric input
- otherwise -> reads string line

## 8. Comments

Supported:

```chetona
// this is a single-line comment
```

No block comment syntax implemented.
