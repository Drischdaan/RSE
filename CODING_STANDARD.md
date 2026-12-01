# Coding Standard

RSE's coding standard is built on top of [Unreal Engine's Coding Standard](https://dev.epicgames.com/documentation/unreal-engine/epic-cplusplus-coding-standard-for-unreal-engine).

The following parts of Unreal's standard do **not** apply to RSE:
- The `U` and `A` prefixes for `UObject` and `AActor` types. RSE has no object system.
- `TCHAR` and the `TEXT()` macro.

## Files

- Headers use `.hpp` and source files use `.cpp`.
- A file is named after the main type it declares: `FObjectPool` lives in `ObjectPool.hpp`.
- Include order, each group separated by a blank line:
  1. The matching header (in `.cpp` files)
  2. Other RSE headers
  3. Third-party headers
  4. Allowed standard library headers

## Class Organization

Classes should be organized in a unified way to make them easier to read. The following order is recommended:
- Private constants, classes and structs
- Public constants, classes and structs
- Constructors, destructors and assignment operators
- Public API
- Protected API
- Private API
- Static API (public, protected and private)
- Static members
- Protected members
- Private members

Plain data structs don't need these sections. They list their members, and the functions that operate on them live next to them as free functions.

Example of a plain data struct:
```c++
struct FLogBuffer
{
  static constexpr uint32 MaxEntries = 256;

  FString Entries[MaxEntries];
  uint32 EntryCount = 0;
  bool8 bIsEnabled = true;
};

EXAMPLE_API void AppendLogEntry(FLogBuffer& Buffer, FStringView Message);
EXAMPLE_API bool8 IsLogBufferFull(const FLogBuffer& Buffer);
```

Example of a class:
```c++
class EXAMPLE_API FExampleClass
{
private: // Private constants, classes and structs
  struct FTestStruct
  {
    bool8 bIsATest = false;
  };

public: // Public constants, classes and structs
  static constexpr uint32 MaxItems = 256;

public: // Constructors, destructors and assignment operators
  FExampleClass() = default;
  ~FExampleClass() = default;

  FExampleClass(const FExampleClass&) = default;
  FExampleClass& operator=(const FExampleClass&) = default;
  FExampleClass(FExampleClass&&) = default;
  FExampleClass& operator=(FExampleClass&&) = default;

public: // Public API
  void PrintHelloWorld() const;

  [[nodiscard]] bool8 IsEmpty() const;
  [[nodiscard]] uint32 GetItemCount() const;

protected: // Protected API shared with child classes
  void LogMessage(FStringView Message) const;

private: // Private API used only by the class itself
  [[nodiscard]] FString FormatMessage(FStringView Message) const;

public: // Static API
  [[nodiscard]] static FExampleClass CreateInstance();

private: // Static members
  static uint32 InstanceCount;

protected: // Protected members shared with child classes
  bool8 bCanLog = false;

private: // Private members
  uint32 ItemCount = 0;
  uint32 MaxLogBufferSize = MaxItems * 2;
};
```

## Naming Conventions

RSE uses PascalCase (also called UpperCamelCase) for all names, with these exceptions:
- Core types are lowercase: `int32`, `bool8` (see [Types](#types-1)).
- Macros are UPPER_SNAKE_CASE and prefixed with `RSE_`: `RSE_ASSERT`. Generated export macros follow the `<MODULE>_API` pattern: `CORE_API`.
- File names follow the type they declare (see [Files](#files)).

RSE does not wrap engine types in namespaces, because the type prefixes already prevent name clashes. Implementation details that must be visible in a header go into `namespace RSE::Private`.

### Types

- Templated classes are prefixed with `T`: `class TObjectPool`
- Interfaces and abstract classes are prefixed with `I`: `class IWindowProvider`
- Enums are prefixed with `E`: `enum class EBackend`
- Concepts are prefixed with `C`: `concept CIsShareable`
- All other classes and structs are prefixed with `F`: `class FEngine`

### Templates

- Type template parameters are prefixed with `T`: `template<typename TObject>`
- Non-type template parameters use plain PascalCase: `template<uint32 Capacity>`

### Enums

- Always use `enum class` and give it an explicit underlying type: `enum class EBackend : uint8`

### Variables

- Boolean variables are prefixed with `b` and read as a statement: `bool8 bIsRegistered = false;`
- All other variables use plain PascalCase: `uint32 DeviceCount = 0;`

### Functions

- Functions that return something describe the returned value:
  ```c++
  bool8 IsEmpty() const;
  bool8 CanBeShared() const;

  uint32 GetLength() const;

  FString GetWindowName() const;
  ```
- Use these prefixes consistently:
  - `Get` returns a value that always exists and is cheap to access.
  - `Find` or `TryGet` may fail and must make the failure visible to the caller, for example by returning a null pointer or a `bool8`.
  - `Create` or `Make` constructs something new.
- All other functions use plain PascalCase: `void RegisterDefaultNames()`

## Types

The engine provides its own typedefs for all standard types, for portability and style reasons. The core types are:

| Type | Meaning |
| --- | --- |
| `int8`, `int16`, `int32`, `int64` | Signed integers of the given bit width |
| `uint8`, `uint16`, `uint32`, `uint64` | Unsigned integers of the given bit width |
| `size64` | Sizes, counts and indices of memory (equivalent to `size_t`) |
| `float32`, `float64` | Floating point numbers |
| `bool8` | A boolean (equivalent to `bool`) |
| `byte8` | A raw byte of memory, not a number. Use `uint8` for small numbers |

## Language Features

- **Exceptions and RTTI are disabled.** Don't use `try`, `throw`, `dynamic_cast` or `typeid`. Report recoverable errors through return values, and use asserts for programming errors.
- **`const`:** Mark everything `const` that can be: methods, parameters passed by reference and local variables.
- **Parameters:** Pass small types (numbers, pointers, `FStringView`, spans) by value and larger types by `const&`.
- **`auto`:** Only use it when the type is obvious from the same line, such as with casts or iterators, or when it can't be named, such as with lambdas.
- **`[[nodiscard]]`:** Use it on functions whose return value must not be ignored, such as error results and `Create` functions.
- **`constexpr`:** Prefer `constexpr` over macros for constants.
- **`final`:** Mark classes and virtual overrides `final` unless they are meant to be derived from.
- **Member initialization:** Initialize members where they are declared, not in constructor bodies.
- **Special members:** Follow the rule of zero. If a class must define one of the destructor, copy or move operations, it declares all five, even if only as `= default` or `= delete`.
- **Ownership:** Raw pointers never own memory. Ownership is expressed through engine containers and owning types.

## Standard Library

The engine provides its own containers, strings and utilities. This keeps compile times low, allocations under engine control and debug builds fast. Only the following standard library headers are allowed:

- `<type_traits>`
- `<concepts>`
- `<utility>`
- `<initializer_list>`
- `<atomic>`
- `<limits>`
- `<cstring>`

If you need a header that isn't on this list, discuss it before adding it.
