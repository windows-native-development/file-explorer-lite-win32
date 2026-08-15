# constexpr in C++

## 1. Problem

In many situations, a program needs values that should never change.

Examples include:

* Menu command IDs
* Array sizes
* Configuration constants
* Mathematical constants
* Compile-time settings

We need a way to tell the compiler that a value is a constant and can be known at compile time.

---

## 2. What is `constexpr`?

`constexpr` is a C++ keyword used to declare a value that can be evaluated at compile time.

```cpp
constexpr int MaxItems = 100;
```

The value is fixed and cannot be modified:

```cpp
MaxItems = 200; // Error
```

---

## 3. Why Use `constexpr`?

### 3.1 Prevents Modification

```cpp
constexpr int MaxItems = 100;

// MaxItems = 200; // Error
```

The value cannot be changed.

### 3.2 Communicates Intent

When another developer sees:

```cpp
constexpr int MaxItems = 100;
```

it clearly communicates:

> `MaxItems` is intended to be a compile-time constant.

---

## 4. `const` vs `constexpr`

### `const`

```cpp
const int value = 100;
```

`const` means the object cannot be modified after initialization.

The value does not necessarily have to be known at compile time.

Example:

```cpp
int input = GetValue();

const int value = input;
```

The value becomes constant after initialization, but it came from runtime data.

### `constexpr`

```cpp
constexpr int value = 100;
```

`constexpr` means the value is intended to be usable as a compile-time constant.

---

## 5. Example

```cpp
constexpr int WindowWidth = 800;
constexpr int WindowHeight = 600;
```

These values are fixed and known during compilation.

---

## 6. `constexpr` in the Win32 Menu

In the File Explorer Lite project:

```cpp
static constexpr UINT IDM_FILE_EXIT = 1001;
```

The `constexpr` part means that the menu command ID is a fixed compile-time constant.

We do not want the Exit command ID to change while the application is running.

---

## 7. Menu Command Example

```cpp
static constexpr UINT IDM_FILE_EXIT = 1001;
```

Conceptually:

```text
IDM_FILE_EXIT
      |
      v
    1001
      |
      v
Win32 command identifier
```

Later, when `WM_COMMAND` is received:

```cpp
if (commandId == IDM_FILE_EXIT)
{
    // Handle Exit
}
```

This is clearer than:

```cpp
if (commandId == 1001)
{
    // Handle Exit
}
```

because `IDM_FILE_EXIT` explains what the number represents.

---

## 8. Key Takeaway

`constexpr` means:

> A value is intended to be a compile-time constant and cannot be modified.

In our project:

```cpp
constexpr UINT IDM_FILE_EXIT = 1001;
```

means:

> `IDM_FILE_EXIT` is a fixed compile-time menu command identifier.
