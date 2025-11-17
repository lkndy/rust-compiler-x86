# Design and Implementation Document

**Project:** CS3402 – Rust Subset Compiler in C++ (x86-64)
**Base:** Lab12 C-compiler skeleton (scanner/parser/AST/visitors)

---

## 1. Objectives and Scope

The objective is to implement, in C++, a compiler that translates a small, statically-typed subset of the Rust language to x86-64 assembly (AT&T syntax, SysV calling convention), reusing and extending the provided Lab12 C-language compiler skeleton.

The compiler must:

1. Implement the **base functionality** required by the course:

   * Variable declaration.
   * Arithmetic and relational expressions.
   * `if` and `while` statements.
   * Function definition and invocation.
2. Support the **additional implementation**:

   * Numeric types: `i32` (signed int), `u32` (unsigned int), `i64` (long int), `f32` (float).
3. Support the **two extensions**:

   * **Type aliases** (Rust-style `type Alias = ExistingType;`, equivalent to C `typedef`).
   * **Conditional (ternary) expressions** `cond ? e1 : e2` (C-style, added to the Rust subset as an extra operator).
4. Generate **fully functional x86-64 assembly**, compatible with `gcc`/`clang` and the C standard library (for `printf`/I/O).

The starting point is the Lab12 solution, which currently implements a C-like language with:

* `scanner.{h,cpp}`, `token.{h,cpp}`
* `parser.{h,cpp}` (recursive descent)
* `ast.{h,cpp}` + `visitor.{h,cpp}`
* `environment.h` (generic scoped environment)
* `main.cpp` + test inputs/outputs

The core task is to **adapt this architecture to a Rust-style syntax and type system**, and **extend it** with the requested features.

---

## 2. Target Language Specification (Rust Subset)

### 2.1 Lexical Structure

**Character set:** ASCII subset.

**Identifiers**

* Regex: `[a-zA-Z_][a-zA-Z0-9_]*`
* Case-sensitive.

**Keywords** (non-exhaustive, enough for the subset):

```text
fn, let, mut, if, else, while, return
i32, u32, i64, f32, bool
true, false
type   // for type aliases
```

**Operators and punctuation**

* Arithmetic: `+`, `-`, `*`, `/`, `%`
* Relational: `==`, `!=`, `<`, `<=`, `>`, `>=`
* Logical: `&&`, `||`, `!`
* Assignment: `=`
* Conditional (extension): `?`, `:`
* Delimiters: `(` `)` `{` `}` `,` `;` `->`

**Numeric literals**

To keep the implementation simple:

* **Integer literal**: `[0-9]+`

  * Default internal representation: 64-bit signed (`int64_t`).
  * During type checking, it may be used as `i32`, `u32`, or `i64` if it fits.
* **Float literal**: `[0-9]+\.[0-9]*` or `[0-9]*\.[0-9]+`

  * Internal representation: `float` or `double` (we will use `double` in the compiler and downcast to `float` at codegen if needed).

No suffixes (`u`, `f32`, etc.) are supported to keep the scanner and parser simple.

**Comments**

* Line comment: `// ...` until end of line.

### 2.2 Types

We define the following **primitive types**:

```text
i32  // 32-bit signed integer
u32  // 32-bit unsigned integer
i64  // 64-bit signed integer (long int)
f32  // 32-bit floating point
bool // boolean
```

Plus **type aliases**:

```rust
type MyInt = i64;
type Coord = f32;
```

Semantics:

* A type alias is **transparent**: `MyInt` is exactly the same as `i64` at runtime; it does not introduce a new distinct type.
* Aliases can only refer to already defined types (primitive or other aliases).
* Cycles are rejected (e.g., `type A = B; type B = A;`).

Internal representation in the compiler:

```cpp
enum class TypeKind { I32, U32, I64, F32, BOOL };

struct Type {
    TypeKind kind;
    // for alias resolution (optional):
    // std::string aliasName; 
    // Type* underlying; 
};
```

Aliases are resolved in the **symbol table**: a mapping `std::string -> Type*`.

### 2.3 Grammar (informal EBNF)

**Program and functions**

```ebnf
Program       ::= { TypeAliasDec | GlobalVarDec | FunDec }

TypeAliasDec  ::= "type" Ident "=" Type ";"        // extension

GlobalVarDec  ::= "let" ["mut"] Ident ":" Type ";"

FunDec        ::= "fn" Ident "(" [ParamList] ")" ["->" Type] Block

ParamList     ::= Param { "," Param }
Param         ::= Ident ":" Type

Type          ::= "i32" | "u32" | "i64" | "f32" | "bool" | Ident
```

**Blocks, statements, expressions**

```ebnf
Block         ::= "{" { VarDec | Stm } "}"

VarDec        ::= "let" ["mut"] Ident ":" Type ["=" Exp] ";"

Stm           ::= ExprStm
                | IfStm
                | WhileStm
                | ReturnStm
                | Block

ExprStm       ::= Exp ";"

IfStm         ::= "if" "(" Exp ")" Block ["else" Block]

WhileStm      ::= "while" "(" Exp ")" Block

ReturnStm     ::= "return" [Exp] ";"
```

**Expressions (precedence from lowest to highest)**

We extend the existing C-like expression hierarchy in the Lab12 parser:

```ebnf
Exp           ::= CondExp

CondExp       ::= OrExp [ "?" Exp ":" Exp ]  // ternary extension

OrExp         ::= AndExp { "||" AndExp }

AndExp        ::= EqExp { "&&" EqExp }

EqExp         ::= RelExp { ("==" | "!=") RelExp }

RelExp        ::= AddExp { ("<" | "<=" | ">" | ">=") AddExp }

AddExp        ::= MulExp { ("+" | "-") MulExp }

MulExp        ::= UnaryExp { ("*" | "/" | "%") UnaryExp }

UnaryExp      ::= ("-" | "!") UnaryExp | Primary

Primary       ::= "(" Exp ")"
                | Ident
                | Ident "(" [ArgList] ")"  // function call
                | IntLiteral
                | FloatLiteral
                | "true"
                | "false"

ArgList       ::= Exp { "," Exp }
```

The existing parser already has a hierarchy `parseCE`, `parseBE`, `parseE`, `parseT`, `parseF`. We will:

* Map `parseCE` to `CondExp`,
* Use `parseBE` and others to implement the rest of the precedence levels.

---

## 3. Compiler Architecture

The overall architecture remains **modular and visitor-based**, aligned with the project specification and the Lab12 base:

1. **Front-end**

   * **Scanner** (`scanner.{h,cpp}`): converts the source string into a stream of tokens (`Token`).
   * **Parser** (`parser.{h,cpp}`): recursive descent that consumes tokens and builds the AST (`ast.{h,cpp}`).
   * **AST**: Node classes representing expressions, statements, declarations, program, etc.
   * **Symbol Tables** (`environment.h`): scoped environments for variables, functions, and type aliases.

2. **Middle-end**

   * **Semantic analysis & type checking** (`visitor.{h,cpp}`):

     * Checks declaration-before-use,
     * Enforces type rules (numeric operations, boolean conditions),
     * Resolves type aliases.
   * **Simple optimizations** (visitors):

     * **Constant Folding & Simplification** (expression-level).
     * **Peephole optimization** over generated assembly, or an AST-level “dead branch” elimination for constant ternaries.

3. **Back-end**

   * **Code generation visitor**: `CodeGenVisitor`:

     * Walks the AST and emits x86-64 assembly, using AT&T syntax, printing through `printf` (as in the base project).
     * Implements calling convention, stack frame management, expression evaluation, and control flow.

4. **Driver**

   * `main.cpp`: reads input file, instantiates `Scanner` and `Parser`, obtains `Program*`, runs semantic analysis + optimization visitors, and finally CodeGen to write a `.s` file.

---

## 4. Detailed Component Design

### 4.1 Tokens and Scanner

#### 4.1.1 Token representation

Extend `Token::Type` enum to cover Rust keywords, operators, and literals:

```cpp
class Token {
public:
    enum class Type {
        // punctuation
        LEFT_PAREN, RIGHT_PAREN,
        LEFT_BRACE, RIGHT_BRACE,
        COMMA, SEMICOLON, ARROW,

        // operators
        PLUS, MINUS, STAR, SLASH, PERCENT,
        EQUAL, EQUAL_EQUAL, BANG, BANG_EQUAL,
        LESS, LESS_EQUAL, GREATER, GREATER_EQUAL,
        AND_AND, OR_OR,
        QUESTION, COLON,

        // literals & identifiers
        IDENT, INT_LITERAL, FLOAT_LITERAL,

        // keywords
        FN, LET, MUT, IF, ELSE, WHILE, RETURN,
        I32, U32, I64, F32, BOOL,
        TRUE, FALSE,
        TYPE,        // type alias

        END_OF_FILE,
        // ...
    };

    Type type;
    std::string lexeme;
    long long intValue;  // for INT_LITERAL
    double floatValue;   // for FLOAT_LITERAL
    // ...
};
```

#### 4.1.2 Scanner logic

`Scanner::nextToken()` will:

1. Skip whitespace and comments (`//` until end of line).
2. Recognize multi-character operators first (`==`, `!=`, `<=`, `>=`, `&&`, `||`, `->`).
3. Recognize numeric literals:

   * If it sees digits followed by `.` → `FLOAT_LITERAL`.
   * If it sees only digits → `INT_LITERAL` (parse into `long long`).
4. Recognize identifiers and keywords:

   * Read `[a-zA-Z_][a-zA-Z0-9_]*`.
   * Use a keyword map to map to `Token::Type::FN`, `LET`, `I32`, etc., or `IDENT`.

No significant structural changes to `scanner.cpp` are needed; only the set of tokens and keywords changes.

---

### 4.2 AST Extensions

We reuse the existing `Exp`, `Stm`, `VarDec`, `FunDec`, `Program` classes and extend them with:

1. **Type representation**:

```cpp
enum class TypeKind { I32, U32, I64, F32, BOOL };

class TypeNode {
public:
    std::string name;    // original name (e.g. "i32", "MyAlias")
    TypeKind kind;       // resolved primitive kind
    TypeNode(const std::string& n) : name(n), kind(TypeKind::I32) {}
    int accept(Visitor* v);
};
```

2. **Type alias declaration node**:

```cpp
class TypeAliasDec {
public:
    std::string aliasName;
    TypeNode* underlying;
    TypeAliasDec(const std::string& a, TypeNode* u)
        : aliasName(a), underlying(u) {}
    int accept(Visitor* v);
};
```

3. **Conditional expression node**:

```cpp
class CondExp : public Exp {
public:
    Exp* condition;
    Exp* thenExp;
    Exp* elseExp;

    CondExp(Exp* c, Exp* t, Exp* e)
        : condition(c), thenExp(t), elseExp(e) {}

    int accept(Visitor* visitor) override;
    ~CondExp();
};
```

4. **Extended Program node**:

```cpp
class Program {
public:
    std::list<TypeAliasDec*> typeAliases;
    std::list<VarDec*>       globalVars;
    std::list<FunDec*>       functions;
    int accept(Visitor* visitor);
};
```

5. **VarDec and FunDec updated to hold `TypeNode*`**:

```cpp
class VarDec {
public:
    std::string name;
    bool isMutable;
    TypeNode* type;
    Exp* init;   // optional
    // ...
};

class FunDec {
public:
    std::string name;
    std::vector<VarDec*> params;
    TypeNode* returnType; // may be null for void/implicit unit
    Body* body;
    // ...
};
```

The `Visitor` interface in `visitor.h` must be extended with:

```cpp
class Visitor {
public:
    virtual int visit(TypeAliasDec* d) = 0;
    virtual int visit(TypeNode* t) = 0;
    virtual int visit(CondExp* e) = 0;
    // plus existing visit methods ...
};
```

---

### 4.3 Parser

The parser remains recursive descent, using methods like `parseProgram`, `parseFunDec`, `parseBody`, `parseStm`, and expression methods.

#### 4.3.1 Top-level parsing

```cpp
Program* Parser::parseProgram() {
    auto prog = new Program();

    while (!isAtEnd()) {
        if (match(Token::Type::TYPE)) {
            prog->typeAliases.push_back(parseTypeAlias());
        } else if (check(Token::Type::FN)) {
            prog->functions.push_back(parseFunDec());
        } else if (check(Token::Type::LET)) {
            prog->globalVars.push_back(parseVarDec());
        } else {
            // error: unexpected construct at top level
        }
    }
    return prog;
}
```

#### 4.3.2 Type alias

```cpp
TypeAliasDec* Parser::parseTypeAlias() {
    // already consumed "type"
    Token* nameTok = consume(Token::Type::IDENT, "Expected alias name");
    consume(Token::Type::EQUAL, "Expected '=' after alias name");
    TypeNode* underlying = parseType();
    consume(Token::Type::SEMICOLON, "Expected ';' after type alias");
    return new TypeAliasDec(nameTok->lexeme, underlying);
}
```

`parseType()` will accept `i32`, `u32`, `i64`, `f32`, `bool`, or identifiers (aliases).

#### 4.3.3 Expressions with ternary operator

We refine the expression parsing hierarchy:

```cpp
Exp* Parser::parseExp() {
    return parseCondExp();
}

Exp* Parser::parseCondExp() {
    Exp* expr = parseOrExp();
    if (match(Token::Type::QUESTION)) {
        Exp* thenExp = parseExp();
        consume(Token::Type::COLON, "Expected ':' in conditional expression");
        Exp* elseExp = parseCondExp();
        expr = new CondExp(expr, thenExp, elseExp);
    }
    return expr;
}
```

`parseOrExp`, `parseAndExp`, `parseEqExp`, etc., follow the usual pattern (reusing or adapting the existing `parseBE`, `parseE`, `parseT`, `parseF`).

---

### 4.4 Symbol Tables and Type System

We reuse `Environment<T>` from `environment.h`:

```cpp
template <typename T>
class Environment {
    std::vector<std::unordered_map<std::string, T>> ribs;
    // ...
};
```

We instantiate:

* `Environment<Type*> typeEnv;` for alias names → types.
* `Environment<VarInfo> varEnv;` for local/global variables.
* `Environment<FunInfo> funEnv;` for functions.

Where:

```cpp
struct VarInfo {
    Type* type;
    int   offset;   // stack offset
    bool  isMutable;
};

struct FunInfo {
    Type* returnType;
    std::vector<Type*> paramTypes;
    std::string label; // assembly label
};
```

Type aliases are stored in `typeEnv` at the top-most scope.

Type resolution:

1. Parse-phase: `TypeNode` stores only the name.
2. Type-check phase: we resolve `TypeNode` to a primitive `Type`:

   * If name is primitive (`"i32"`, `"u32"`, etc.) → map to `TypeKind`.
   * Else, look up alias in `typeEnv`; follow chains until a primitive is obtained; detect cycles.

---

### 4.5 Semantic Analysis and Type Checking

We implement a `TypeCheckVisitor`:

* It traverses the AST and:

  * Registers type aliases (`visit(TypeAliasDec*)`).
  * Registers functions and variables (filling `funEnv`, `varEnv`).
  * Enforces type rules.

#### 4.5.1 Type rules (sketch)

* Arithmetic `+`, `-`, `*`, `/`, `%`:

  * Allowed on `i32`, `u32`, `i64`, `f32`.
  * For `%`, only integer types.
  * Result type:

    * If one operand is `f32`, result is `f32`.
    * Else if one is `i64`, result is `i64`.
    * Else if one is `u32` and the other is `i32`, we can either:

      * Disallow (simpler), or
      * Require explicit casts.
        For the project, the simplest safe design is to **require same type on both operands** and only allow implicit **widening** `i32 → i64`.
* Relational operators:

  * Require same type (or allowed promotion `i32 → i64`).
  * Result type: `bool`.
* Logical operators `&&`, `||`, `!`:

  * Operands must be `bool`.
* `if` and `while` conditions:

  * Must be `bool`.
* Assignments:

  * Variable type must match expression type (up to allowed promotions; e.g., `i32` to `i64`).
  * No assignment to immutable (`let` without `mut`) variables after initialization.
* Function calls:

  * Number of arguments must match parameters.
  * Each argument type must match the corresponding parameter type, considering allowed promotions.
* Return statements:

  * Expression type must match function return type, or be `void` if no expression.

#### 4.5.2 Conditional expression typing

For `CondExp`:

```text
cond ? e1 : e2
```

* `cond` must be `bool`.
* `e1` and `e2` must have compatible types.
* Result type:

  * If `e1` and `e2` have the same type → that type.
  * Else allow a small set of promotions (e.g., `i32` and `i64` → `i64`, `i32` and `f32` → `f32`).
  * If no rule applies → type error.

---

### 4.6 Code Generation (x86-64, AT&T)

We implement `CodeGenVisitor` which produces `.s` files similar to the Lab12 outputs.

#### 4.6.1 Conventions

* **Calling convention:** System V AMD64.
* **Assembly syntax:** AT&T (as in the base project).
* **Text/data segments:**

```asm
.data
print_i64_fmt: .string "%ld \n"
print_i32_fmt: .string "%d \n"
print_f32_fmt: .string "%f \n"
print_bool_fmt: .string "%d \n"   # 0/1

.text
.globl main
```

(You can reuse `print_fmt` from Lab12 and extend it if necessary.)

#### 4.6.2 Stack frame layout

For each function:

* Prologue:

```asm
pushq %rbp
movq %rsp, %rbp
subq $N, %rsp   # reserve space for locals
```

* Epilogue:

```asm
movq %rbp, %rsp
popq %rbp
ret
```

Locals and temporaries are assigned fixed offsets from `%rbp`:

* Each scalar is stored in 8 bytes (to simplify alignment). We can interpret the stored bits differently depending on type:

  * `i64` / `u32` / `i32`: integer value in the low-order bits.
  * `f32`: store as 4 bytes inside the 8-byte slot (we can still use `movss` to/from `%xmm` registers).

#### 4.6.3 Expression evaluation model

For integers (i32/u32/i64):

* Evaluate subexpressions into registers (`%rax`, `%rcx`, `%rdx`).
* Use a simple evaluation stack for complex expressions:

  * Push intermediate results to the stack with `pushq %rax`.
  * Pop into another register when required.

For `f32`:

* Use `%xmm0`, `%xmm1`, `%xmm2` for evaluation.
* Load from memory with `movss`.
* Perform operations with `addss`, `subss`, `mulss`, `divss`.
* When storing to local variables, use `movss` to `[rbp-offset]`.

The `CodeGenVisitor` will implement `visit` methods for all expression and statement nodes:

* `visit(BinaryExp*)`: emit arithmetic/relational instructions based on the operand and result type.
* `visit(CondExp*)`: see below.
* `visit(AssignStm*)`: evaluate RHS, store to `[rbp-offset]`.
* `visit(IfStm*)`, `visit(WhileStm*)`: emit labels and jumps.

#### 4.6.4 Conditional expression codegen

For `CondExp`:

```cpp
int CodeGenVisitor::visit(CondExp* e) {
    std::string elseLabel = newLabel("else");
    std::string endLabel  = newLabel("end_cond");

    // Evaluate condition into %rax as 0/1
    e->condition->accept(this); // result in %rax (0 or 1)

    // Jump to else if condition == 0
    out << "cmpq $0, %rax\n";
    out << "je " << elseLabel << "\n";

    // thenExp
    e->thenExp->accept(this);   // result in %rax / %xmm0
    // If result type is float, ensure consistent register usage
    out << "jmp " << endLabel << "\n";

    // elseExp
    out << elseLabel << ":\n";
    e->elseExp->accept(this);   // result in %rax / %xmm0

    out << endLabel << ":\n";
    // final result is already in the correct register
    return 0;
}
```

The type of the expression determines which register is used (`%rax` for integer/bool, `%xmm0` for `f32`).

#### 4.6.5 Type aliases in codegen

Type aliases have **no effect at codegen**: they are resolved during type checking, so all `VarInfo::type` and `FunInfo::returnType` are primitive `TypeKind`. `CodeGenVisitor` only sees primitive types.

---

### 4.7 Optimizations

Two optimization tools (as per the project spec):

1. **Constant folding & algebraic simplification (AST-level)**

   * Implement `ConstFoldVisitor`:

     * For `BinaryExp` whose children are constant literals → evaluate at compile time and replace by `NumExp`/`FloatExp`.
     * For relational and logical operators on constants → compute `true`/`false`.
     * For `CondExp` with constant condition:

       * `true ? e1 : e2` → replace with `e1`.
       * `false ? e1 : e2` → replace with `e2`.

2. **Peephole optimization (assembly-level)**

   After code generation, run a simple pass over the emitted instruction list (string vector):

   * Remove redundant moves:

     ```asm
     movq %rax, %rax      # eliminate
     movq %rax, -8(%rbp)
     movq -8(%rbp), %rax  # if no use in between, compress
     ```

   * Simplify trivial push/pop patterns:

     ```asm
     pushq %rax
     popq %rax            # delete both if no intervening use
     ```

   These optimizations are modest but sufficient to satisfy the “two optimizations” requirement.

---

## 5. Error Handling

Errors will be reported with:

* Source position (line/column) from the scanner.
* Descriptive message.

Main categories:

1. **Lexical errors:** unknown character, malformed number.
2. **Syntax errors:** unexpected tokens, missing symbols (`;`, `}`, etc.).
3. **Semantic errors:**

   * Undeclared variable/function.
   * Redeclaration in the same scope.
   * Unknown type or alias.
   * Type mismatch, invalid operations.
   * Invalid return type.
   * Cyclic type aliases.

On the first fatal error, the compiler can stop, or attempt simple recovery (skip tokens until a safe point like `;` or `}`) to report multiple errors.

---

## 6. Testing Strategy

We will create a structured test suite:

1. **Base functionality:**

   * Variable declarations, arithmetic/relational expressions, `if`, `while`, simple functions (per the project examples but in Rust syntax).

2. **Numeric type tests:**

   * Declarations and assignments for all numeric types.
   * Arithmetic operations within each type.
   * Mixed-type assignments and promotions (allowed and disallowed cases).
   * Overflow edge cases (at least conceptually; no UB enforcement).

3. **Type alias tests:**

   * Simple alias for primitive types, usage in variables and functions.
   * Chains of aliases.
   * Invalid alias (undefined underlying type, cycles).

4. **Ternary expression tests:**

   * Basic `cond ? a : b` with all types.
   * Nested ternaries.
   * Combination with `if` and `while`.
   * Compile-time constant condition to exercise constant folding.

5. **Optimization tests:**

   * Inputs specifically crafted to show:

     * Constant folding of arithmetic/relational/conditional expressions.
     * Peephole elimination of redundant instructions (manual inspection of `.s`).

Each test has:

* `.rs`-like source file (our subset).
* Expected behavior (printed output).
* Optionally, an expected/annotated `.s` to check structure.

---

## 7. Implementation Plan and Milestones

1. **Phase 1 – Language and Front-end**

   * Adapt `Token`, `scanner.cpp` for Rust keywords and operators.
   * Adapt `parser.cpp` grammar to the Rust subset (without aliases/ternary).
   * Implement/adjust AST nodes for Rust syntax.
   * Ensure base examples compile and generate assembly equivalent (or analogous) to the provided Lab12 outputs.

2. **Phase 2 – Type System and Semantic Analysis**

   * Introduce `TypeNode`, `Type`, and `TypeKind`.
   * Implement `TypeCheckVisitor`, symbol tables, and type rules for the base subset.
   * Validate through type-error test cases.

3. **Phase 3 – Additional Numeric Types**

   * Extend type checker with `i32`, `u32`, `i64`, `f32`.
   * Adapt codegen to handle all numeric types.
   * Add tests for numeric operations and interactions.

4. **Phase 4 – Extensions**

   * Implement type aliases:

     * `TypeAliasDec` AST.
     * Parsing, symbol-table integration, alias resolution.
   * Implement ternary expressions:

     * `CondExp` AST, parsing, type rules, and codegen.
   * Test correctness and interaction with numeric types.

5. **Phase 5 – Optimizations**

   * Implement `ConstFoldVisitor` and integrate into the compilation pipeline before codegen.
   * Implement peephole optimization over emitted assembly.
   * Add dedicated optimization test cases.

6. **Phase 6 – Documentation and Presentation**

   * Finalize this design in the report.
   * Document class diagrams for AST, visitors, and environments.
   * Prepare slides highlighting:

     * Language subset and examples.
     * Extensions (type aliases, ternary).
     * Internal architecture (scanner/parser/AST/visitors).
     * Optimizations with before/after examples of generated assembly.
