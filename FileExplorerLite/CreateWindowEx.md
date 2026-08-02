# CreateWindowEx() — Creating a Window Instance

## Introduction

After registering a window class using `RegisterClassEx()`, Windows knows **how** your window should behave.

However, **no actual window exists yet**.

To create a real window on the desktop, you must call **`CreateWindowEx()`**.

It creates an **instance** of the registered window class and returns a handle (`HWND`) that uniquely identifies the newly created window.

---

# Why is CreateWindowEx() Required?

Let's review the startup sequence.

```text
Fill WNDCLASSEX
        │
        ▼
RegisterClassEx()
```

At this point, Windows knows about your window class:

* Window Procedure (`WndProc`)
* Class Name
* Icons
* Cursor
* Background Brush
* Styles

But there is still **no window**.

Think of a window class as a **blueprint**.

A blueprint describes how a house should be built.

It is **not** the house itself.

To build the actual house, construction must begin.

That is exactly what `CreateWindowEx()` does.

```text
Window Class
(Blueprint)
        │
        ▼
CreateWindowEx()
        │
        ▼
Actual Window
```

---

# Real-Life Analogy

Imagine a car manufacturer.

First, the company designs a new car model.

The blueprint contains:

* Engine
* Doors
* Seats
* Wheels
* Dashboard

This is similar to `WNDCLASSEX`.

The company registers this design with the government.

This is similar to `RegisterClassEx()`.

However, customers still cannot drive the car because **no physical car has been manufactured**.

When the factory builds a car from that blueprint, a real car now exists.

```text
Blueprint
        │
        ▼
Register Design
        │
        ▼
Manufacture Car
```

Likewise:

```text
WNDCLASSEX
        │
        ▼
RegisterClassEx()
        │
        ▼
CreateWindowEx()
```

---

# Function Prototype

```cpp
HWND CreateWindowEx(
    DWORD     dwExStyle,
    LPCWSTR   lpClassName,
    LPCWSTR   lpWindowName,
    DWORD     dwStyle,
    int       X,
    int       Y,
    int       nWidth,
    int       nHeight,
    HWND      hWndParent,
    HMENU     hMenu,
    HINSTANCE hInstance,
    LPVOID    lpParam
);
```

---

# Return Value

```cpp
HWND hwnd = CreateWindowEx(...);
```

Returns:

* Valid `HWND` → Window created successfully.
* `NULL` → Window creation failed.

Example:

```cpp
HWND hwnd = CreateWindowEx(...);

if (hwnd == nullptr)
{
    return -1;
}
```

If creation fails, `GetLastError()` can be used to obtain additional error information.

---

# What is HWND?

`HWND` stands for:

> **Handle to a Window**

It is **not the window itself**.

Instead, it is an identifier that Windows uses to locate the internal window object.

Think of it like a hotel room number.

The room number is not the room.

It simply tells the hotel which room you are referring to.

Similarly:

```text
HWND
   │
   ▼
Internal Window Object
```

---

# What Happens Internally?

When you call:

```cpp
HWND hwnd = CreateWindowEx(...);
```

Windows performs several internal steps.

Conceptually:

```text
CreateWindowEx()
        │
        ▼
Locate Registered Class
        │
        ▼
Allocate Internal Window Object
        │
        ▼
Copy Class Information
        │
        ▼
Assign Window Handle (HWND)
        │
        ▼
Associate WndProc
        │
        ▼
Return HWND
```

---

# Step 1 — Find the Registered Window Class

Windows searches its internal window class table.

```text
MainWindowClass

        │
        ▼

Found?
```

If the class is not found:

```text
ERROR_CLASS_DOES_NOT_EXIST
```

The window cannot be created.

---

# Step 2 — Allocate an Internal Window Object

Once the class is found, Windows allocates memory for a new window object.

Conceptually:

```text
Internal Window Object

+------------------------+
| HWND                   |
| Position               |
| Size                   |
| Window Styles          |
| Visibility             |
| Parent Window          |
| Window Procedure       |
+------------------------+
```

This object is managed entirely by Windows.

Applications never access it directly.

---

# Step 3 — Associate the Window with the Registered Class

The new window inherits information from the registered class.

For example:

* Window Procedure
* Cursor
* Icon
* Background Brush
* Class Styles

This means every window created from the same class behaves consistently.

---

# Step 4 — Generate a Window Handle

Windows creates a unique `HWND`.

```text
Internal Window Object
        │
        ▼
Generate HWND
        │
        ▼
Return to Application
```

From this point onward, your application refers to the window using this handle.

---

# Is the Window Visible After CreateWindowEx()?

No.

A common misconception is that creating a window automatically displays it.

It does not.

After `CreateWindowEx()`:

```text
Window Exists

Visible: No
```

The next step is:

```cpp
ShowWindow(hwnd, nShowCmd);
```

which changes the window's visibility.

---

# Relationship with RegisterClassEx()

These two functions work together.

```text
RegisterClassEx()
        │
Registers Window Class
        │
        ▼
CreateWindowEx()
        │
Creates Window Instance
```

One registered class can be used to create many windows.

```text
MainWindowClass
        │
        ├────────► Window #1
        │
        ├────────► Window #2
        │
        ├────────► Window #3
        │
        └────────► Window #4
```

---

# Does CreateWindowEx() Call WndProc()?

Yes.

During the creation process, Windows sends several creation-related messages to the registered window procedure.

Some important messages include:

* `WM_NCCREATE`
* `WM_NCCALCSIZE`
* `WM_CREATE`

These messages allow your application to initialize the window before it becomes visible.

The detailed message sequence will be covered in a later chapter.

---

# Where is the Window Stored?

The created window is **not stored inside your application**.

It is stored in an internal data structure managed by the Windows USER subsystem.

Conceptually:

```text
Your Application
        │
        ▼
CreateWindowEx()
        │
        ▼
USER32.dll
        │
        ▼
Windows USER Subsystem
        │
        ▼
Internal Window Object
```

Your application interacts with this object through the `HWND`.

---

# Complete Startup Flow

```text
Program Starts
        │
        ▼
Fill WNDCLASSEX
        │
        ▼
RegisterClassEx()
        │
        ▼
CreateWindowEx()
        │
        ▼
ShowWindow()
        │
        ▼
UpdateWindow()
        │
        ▼
Message Loop
```

---

# Key Takeaways

* `CreateWindowEx()` creates an actual window instance from a previously registered window class.
* It searches the internal window class table for the specified class name.
* Windows allocates an internal window object and associates it with the registered class.
* The function returns an `HWND`, which uniquely identifies the created window.
* Creating a window does **not** make it visible.
* The window becomes visible only after calling `ShowWindow()`.
* During creation, Windows sends initialization messages such as `WM_NCCREATE` and `WM_CREATE` to the registered `WndProc()`.
* One registered window class can be used to create many window instances.
