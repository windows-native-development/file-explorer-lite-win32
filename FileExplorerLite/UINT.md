# Integer Types in Win32

## 1. Problem

Win32 APIs use many Windows-specific integer types.

Examples include:

```cpp
UINT
DWORD
WORD
BYTE
WPARAM
LPARAM
```

For someone coming from standard C++, these names can initially be confusing.

Many of these types are Windows-defined types used to make Win32 API interfaces consistent and meaningful.

---

## 2. Standard C++ Integer Types

C++ provides basic integer types such as:

```cpp
int
unsigned int
short
unsigned short
long
unsigned long
```

Example:

```cpp
int value = 10;
```

An unsigned integer cannot represent negative values.

```cpp
unsigned int value = 10;
```

---

## 3. What is `UINT`?

`UINT` is a Windows-defined type representing an unsigned integer used throughout the Win32 API.

Example:

```cpp
UINT commandId = 1001;
```

Conceptually:

```text
UINT
 ↓
Windows unsigned integer type
```

---

## 4. Why Does Win32 Use `UINT`?

Win32 APIs use a collection of Windows-specific types.

These types make API declarations more meaningful.

Compare:

```cpp
unsigned int commandId;
```

with:

```cpp
UINT commandId;
```

In Win32 code, `UINT` immediately communicates that the value is being used in a Windows API context.

---

## 5. Common Win32 Integer Types

### `UINT`

Unsigned integer type.

Example:

```cpp
UINT commandId = 1001;
```

Commonly used for:

* Identifiers
* Counts
* Flags
* Dimensions
* Command IDs

---

### `DWORD`

A Windows unsigned integer type commonly used for 32-bit values.

Example:

```cpp
DWORD style = 0;
```

Commonly encountered with:

* Window styles
* Process information
* File information
* Flags

---

### `WORD`

A 16-bit unsigned integer type.

Example:

```cpp
WORD value = 10;
```

---

### `BYTE`

An 8-bit unsigned integer type.

Example:

```cpp
BYTE value = 255;
```

---

## 6. Why We Use `UINT` for Menu Command IDs

Our File Explorer Lite project defines:

```cpp
static constexpr UINT IDM_FILE_EXIT = 1001;
```

Here:

```text
UINT
 ↓
type of the command ID

IDM_FILE_EXIT
 ↓
meaningful command name

1001
 ↓
numeric command identifier
```

Later, Windows can provide the command identifier through a window message.

Conceptually:

```text
User clicks Exit
       |
       v
Windows generates WM_COMMAND
       |
       v
Command ID = 1001
       |
       v
MainWindow identifies IDM_FILE_EXIT
```

---

## 7. Why Not Just Use `int`?

We could represent the number using an `int`, but Win32 APIs define their interfaces using Windows-specific types.

When working with Win32 APIs, it is better to follow the type expected by the API.

For example:

```cpp
UINT commandId;
```

is appropriate for a Win32 command identifier.

---

## 8. Important Win32 Types to Learn Later

As the project grows, you will encounter:

```text
UINT
DWORD
WORD
BYTE
WPARAM
LPARAM
LRESULT
HRESULT
HANDLE
HWND
HMENU
HINSTANCE
```

These should be learned as they appear during Win32 development rather than memorized all at once.

---

## 9. `UINT` in Our Menu Code

Our current code uses:

```cpp
static constexpr UINT IDM_FILE_EXIT = 1001;
```

Each part has a specific purpose:

```text
static
  ↓
class-level member

constexpr
  ↓
compile-time constant

UINT
  ↓
Win32 unsigned integer type

IDM_FILE_EXIT
  ↓
meaningful command identifier

1001
  ↓
numeric command ID
```

---

## 10. Key Takeaway

`UINT` is a Windows-defined unsigned integer type used throughout Win32 APIs.

In our project:

```cpp
static constexpr UINT IDM_FILE_EXIT = 1001;
```

means:

> `IDM_FILE_EXIT` is a class-level, compile-time constant whose type is a Win32 unsigned integer and whose numeric command ID is `1001`.
