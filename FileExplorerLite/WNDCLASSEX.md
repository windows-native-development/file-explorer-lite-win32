# WNDCLASSEX – Registering a Window Blueprint in Win32

## Introduction

Before Windows can create a window, it must know **what kind of window** you want to create.

This information is stored in a structure called **`WNDCLASSEX`**.

Think of `WNDCLASSEX` as a **blueprint** or **registration form** that describes the behavior and appearance of every window created from that class.

> **Important:** `WNDCLASSEX` does **not** create a window.
>
> It only describes a **window class** that Windows will later use when `CreateWindowEx()` is called.

---

# A Real-Life Analogy

Imagine you want to build a new apartment building.

Before construction begins, you must submit a registration form to the city office.

The form contains information such as:

* Who owns the building?
* What is the building's name?
* Who should receive complaints?
* What logo should appear on the building?
* What should visitors see when they enter?

Only after the city approves this registration can construction begin.

The same process happens in Win32.

```
Application Starts
        │
        ▼
Fill WNDCLASSEX Structure
        │
        ▼
RegisterClassEx()
        │
        ▼
Windows Stores the Window Class
        │
        ▼
CreateWindowEx()
        │
        ▼
Actual Window is Created
```

---

# What is a Window Class?

A **window class** is a template that describes how a group of windows should behave.

It defines things such as:

* Which function receives messages
* Default cursor
* Default icon
* Background color
* Window styles
* Class name

Every window created from the same class shares these properties.

---

# WNDCLASSEX Structure

```cpp
WNDCLASSEX wc{};
```

The structure contains several members.

Some are required, while others are optional.

---

# Required Members

## 1. cbSize

```cpp
wc.cbSize = sizeof(WNDCLASSEX);
```

### Purpose

Windows must know which version and size of the structure your application is using.

Since Windows has evolved over many years, different versions of this structure have existed.

Providing the structure size allows Windows to interpret the data correctly.

### Is it required?

✅ Yes

Without it, `RegisterClassEx()` fails.

---

## 2. lpfnWndProc

```cpp
wc.lpfnWndProc = WndProc;
```

### Purpose

Every window receives messages from Windows.

Examples include:

* Mouse movement
* Mouse clicks
* Keyboard input
* Painting
* Resizing
* Closing

Windows needs to know **which function should process these messages**.

That function is called the **Window Procedure** (`WndProc`).

Whenever something happens to the window, Windows calls this function automatically.

### Is it required?

✅ Yes

Without a Window Procedure, Windows has nowhere to send messages.

---

## 3. hInstance

```cpp
wc.hInstance = hInstance;
```

### Purpose

This identifies **which executable or DLL owns the window class**.

Windows uses this handle whenever it needs to access application resources such as:

* Icons
* Menus
* Dialogs
* String resources

### Is it required?

✅ Yes

Every registered window class must belong to a module.

---

## 4. lpszClassName

```cpp
wc.lpszClassName = L"MyWindowClass";
```

### Purpose

Every window class must have a unique name.

Later, when `CreateWindowEx()` is called, Windows searches for this name.

```
CreateWindowEx(
    ...
    L"MyWindowClass",
    ...
);
```

Windows looks up the registered class using this name.

If no class with this name exists, window creation fails.

### Is it required?

✅ Yes

---

# Optional Members

## style

```cpp
wc.style = CS_HREDRAW | CS_VREDRAW;
```

Specifies additional behavior for the window class.

For example:

* Redraw when width changes
* Redraw when height changes
* Support double-click messages

Common styles include:

* `CS_HREDRAW`
* `CS_VREDRAW`
* `CS_DBLCLKS`

These styles improve how Windows manages the window but are not mandatory.

---

## hIcon

```cpp
wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
```

Specifies the large icon displayed for the application.

Examples:

* Title bar
* Taskbar
* Alt+Tab

If omitted, Windows uses a default icon.

---

## hIconSm

```cpp
wc.hIconSm = LoadIcon(nullptr, IDI_APPLICATION);
```

Specifies the small version of the application icon.

Used in places where a smaller icon is required.

---

## hCursor

```cpp
wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
```

Specifies which cursor appears when the mouse enters the client area.

Examples include:

* Arrow
* Hand
* Crosshair
* Wait cursor

---

## hbrBackground

```cpp
wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
```

Specifies the default background brush.

If the application does not paint the background itself, Windows fills the client area using this brush.

---

## lpszMenuName

```cpp
wc.lpszMenuName = nullptr;
```

Specifies the name of a menu resource.

If your application has no menu, simply use:

```cpp
nullptr
```

---

## cbClsExtra

```cpp
wc.cbClsExtra = 0;
```

Specifies extra bytes allocated for the **window class**.

This is rarely used in modern Win32 applications.

---

## cbWndExtra

```cpp
wc.cbWndExtra = 0;
```

Specifies extra bytes allocated for **each window instance**.

Also rarely needed because modern applications typically store data using APIs such as `SetWindowLongPtr()`.

---

# Complete Example

```cpp
WNDCLASSEX wc{};

wc.cbSize = sizeof(WNDCLASSEX);

wc.style = CS_HREDRAW | CS_VREDRAW;

wc.lpfnWndProc = WndProc;

wc.cbClsExtra = 0;
wc.cbWndExtra = 0;

wc.hInstance = hInstance;

wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);

wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

wc.lpszMenuName = nullptr;

wc.lpszClassName = L"MyWindowClass";

wc.hIconSm = LoadIcon(nullptr, IDI_APPLICATION);
```

---

# Required vs Optional Members

| Member          | Required | Purpose                                           |
| --------------- | -------- | ------------------------------------------------- |
| `cbSize`        | ✅        | Specifies the size of the structure.              |
| `lpfnWndProc`   | ✅        | Function that receives window messages.           |
| `hInstance`     | ✅        | Identifies the module that owns the class.        |
| `lpszClassName` | ✅        | Name used to register and later locate the class. |
| `style`         | Optional | Controls additional class behavior.               |
| `hIcon`         | Optional | Large application icon.                           |
| `hIconSm`       | Optional | Small application icon.                           |
| `hCursor`       | Optional | Mouse cursor displayed over the window.           |
| `hbrBackground` | Optional | Default background brush.                         |
| `lpszMenuName`  | Optional | Menu resource name.                               |
| `cbClsExtra`    | Optional | Extra bytes for the class.                        |
| `cbWndExtra`    | Optional | Extra bytes for each window instance.             |

---

# Key Takeaways

* `WNDCLASSEX` describes a **window class**, not an actual window.
* It acts as a **blueprint** that Windows stores before any window can be created.
* Every window created from the same class shares the properties defined in `WNDCLASSEX`.
* The four essential members are:

  * `cbSize`
  * `lpfnWndProc`
  * `hInstance`
  * `lpszClassName`
* After filling the structure, the next step is to register it using `RegisterClassEx()`.
* Only after successful registration can `CreateWindowEx()` create a window from that class.

---

# What You'll Learn Next

The next step in the Win32 window creation process is **`RegisterClassEx()`**.

In that topic you'll learn:

* Why registration is necessary
* What Windows stores internally during registration
* What an `ATOM` is and why `RegisterClassEx()` returns it
* What happens if registration fails
* How `CreateWindowEx()` finds your registered window class
