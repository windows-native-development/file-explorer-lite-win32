# static in C++ — Class Data Members

## 1. Problem

Consider this class:

```cpp
class Menu
{
private:
    UINT IDM_FILE_EXIT = 1001;
};
```

If we create multiple `Menu` objects:

```cpp
Menu menu1;
Menu menu2;
Menu menu3;
```

each object has its own copy of:

```text
IDM_FILE_EXIT
```

Conceptually:

```text
menu1
 └── IDM_FILE_EXIT = 1001

menu2
 └── IDM_FILE_EXIT = 1001

menu3
 └── IDM_FILE_EXIT = 1001
```

But a menu command ID does not represent state belonging to one particular `Menu` object.

It belongs conceptually to the `Menu` class.

---

## 2. What Does `static` Mean Inside a Class?

When `static` is used for a class data member, the member belongs to the class rather than to individual objects.

```cpp
class Menu
{
private:
    static UINT IDM_FILE_EXIT;
};
```

There is one class-level member instead of one member per object.

Conceptually:

```text
             Menu class
                 |
                 v
        IDM_FILE_EXIT = 1001
```

Multiple `Menu` objects refer to the same static member.

---

## 3. Normal Member vs Static Member

### Normal Member

```cpp
class Menu
{
private:
    UINT value;
};
```

Each object has its own value:

```text
Menu object 1
    └── value

Menu object 2
    └── value

Menu object 3
    └── value
```

### Static Member

```cpp
class Menu
{
private:
    static UINT value;
};
```

The class has one shared member:

```text
Menu
 |
 └── static value
```

---

## 4. Why Use `static` for the Menu ID?

Our command ID is:

```cpp
IDM_FILE_EXIT
```

It describes a command belonging to the menu system.

It does not represent state that belongs to an individual `Menu` object.

Therefore:

```cpp
static
```

is appropriate.

We conceptually want:

```text
Menu
 |
 └── IDM_FILE_EXIT
```

rather than:

```text
Menu object 1
 └── IDM_FILE_EXIT

Menu object 2
 └── IDM_FILE_EXIT
```

---

## 5. `static` Does Not Mean Constant

This is important.

`static` and `constexpr` solve different problems.

### `static`

Answers:

> Who owns this member?

Answer:

> The class.

### `constexpr`

Answers:

> Is this value a compile-time constant?

Answer:

> Yes.

Therefore:

```cpp
static constexpr UINT IDM_FILE_EXIT = 1001;
```

contains two separate concepts:

```text
static
  ↓
belongs to the class

constexpr
  ↓
compile-time constant
```

---

## 6. Example

```cpp
class Menu
{
private:
    static constexpr int ExitCommandId = 1001;
};
```

This means:

1. `static` → class-level member
2. `constexpr` → compile-time constant
3. `int` → integer type
4. `ExitCommandId` → meaningful name
5. `1001` → actual value

---

## 7. Why We Use It in File Explorer Lite

Our menu class contains:

```cpp
static constexpr UINT IDM_FILE_EXIT = 1001;
```

The command ID belongs conceptually to the menu definition, not to the runtime state of an individual `Menu` object.

---

## 8. Key Takeaway

For a class member:

```cpp
static
```

means:

> The member belongs to the class rather than each individual object.

For example:

```cpp
static constexpr UINT IDM_FILE_EXIT = 1001;
```

uses `static` because the command identifier is associated with the `Menu` class.
