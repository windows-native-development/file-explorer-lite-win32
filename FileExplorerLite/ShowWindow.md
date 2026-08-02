# ShowWindow() — Making a Window Visible

## What is `ShowWindow()`?

`ShowWindow()` is a Win32 API function that **changes the visibility and initial display state of a window**.

Creating a window with `CreateWindowEx()` does **not** automatically mean the user can see it.

`CreateWindowEx()` creates the window object inside Windows.

`ShowWindow()` tells Windows:

> "Display this window on the screen."

---

# Real-Life Analogy

Imagine you buy a brand-new television.

The television has been:

* Manufactured
* Packed
* Delivered to your home

However, it is still inside its box.

No one can see or use it.

```
CreateWindowEx()
        │
        ▼
Window Created

(Not Visible Yet)
```

Now you remove the television from its box and place it in your living room.

Everyone can now see it.

```
ShowWindow()
        │
        ▼
Window Becomes Visible
```

This is exactly what `ShowWindow()` does.

It does **not** create the window.

It simply changes the window's display state.

---

# Function Prototype

```cpp
BOOL ShowWindow(
    HWND hWnd,
    int nCmdShow
);
```

---

# Parameters

## 1. hWnd

```cpp
HWND hWnd
```

This is the handle of the window that you want to show.

It is usually returned by `CreateWindowEx()`.

Example:

```cpp
HWND hwnd = CreateWindowEx(...);

ShowWindow(hwnd, nShowCmd);
```

---

## 2. nCmdShow

This tells Windows **how** the window should appear.

Examples include:

* Normal
* Maximized
* Minimized
* Hidden

In most Win32 programs, the value received by `WinMain()` is passed directly:

```cpp
ShowWindow(hwnd, nShowCmd);
```

---

# Where does `nShowCmd` come from?

Look at the `WinMain` function.

```cpp
int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nShowCmd
)
```

Notice the last parameter.

Windows itself provides this value when launching your application.

It tells your application how the window should initially appear.

For example:

* Open normally
* Start minimized
* Start maximized

Instead of deciding yourself, you usually forward this value to `ShowWindow()`.

---

# What does ShowWindow() do internally?

Conceptually, Windows performs something similar to this:

```
Application
      │
      ▼
ShowWindow(hwnd, nShowCmd)
      │
      ▼
USER32.dll
      │
      ▼
Locate Internal Window Object
      │
      ▼
Update Visibility State
      │
      ▼
Notify Desktop Window Manager
      │
      ▼
Window Becomes Visible
```

Notice that:

* No new window is created.
* No memory is allocated for another window.
* Windows simply changes the existing window's state.

---

# Before and After ShowWindow()

Before:

```
Window Exists

Visible : No
```

After:

```
Window Exists

Visible : Yes
```

The window object is the same.

Only its visibility changes.

---

# Does ShowWindow() create a new window?

No.

This is a very common misconception.

```
CreateWindowEx()
        │
        ▼
Creates Window Object

ShowWindow()
        │
        ▼
Changes Display State
```

Think of it this way:

```
CreateWindowEx() → Build the house

ShowWindow() → Open the front door
```

The house already exists.

You are simply allowing people to see and enter it.

---

# Common Display States

Some commonly used values for `nCmdShow` are:

| Constant         | Meaning                                     |
| ---------------- | ------------------------------------------- |
| `SW_SHOW`        | Displays the window.                        |
| `SW_HIDE`        | Hides the window.                           |
| `SW_MINIMIZE`    | Minimizes the window.                       |
| `SW_MAXIMIZE`    | Maximizes the window.                       |
| `SW_RESTORE`     | Restores a minimized or maximized window.   |
| `SW_SHOWDEFAULT` | Uses the startup state provided by Windows. |

Most applications simply pass the `nShowCmd` value received in `WinMain()`.

---

# Return Value

```cpp
BOOL result = ShowWindow(hwnd, nShowCmd);
```

The return value indicates the **previous visibility state** of the window.

* Non-zero → The window was previously visible.
* Zero → The window was previously hidden.

In most applications, the return value is ignored because the goal is simply to display the window.

---

# Important Points

* `CreateWindowEx()` creates the window.
* `ShowWindow()` makes the existing window visible.
* `ShowWindow()` does not allocate another window.
* Windows already knows about the window through its `HWND`.
* The function only changes the window's display state.

---

# Complete Flow So Far

```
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
```

At this point, the window has been created and instructed to become visible.

The next step in the Win32 lifecycle is `UpdateWindow()`, which requests the first paint of the window.
