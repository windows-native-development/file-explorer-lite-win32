# UpdateWindow() — Requesting the First Paint

## What is `UpdateWindow()`?

`UpdateWindow()` is a Win32 API function that **asks Windows to paint a window immediately if it needs repainting**.

It does **not** create the window.

It does **not** make the window visible.

Its only responsibility is to request the first paint operation.

---

# Why do we need `UpdateWindow()`?

At first glance, it seems like `ShowWindow()` should be enough.

```cpp
ShowWindow(hwnd, nShowCmd);
```

After all, the window is now visible.

So why call another function?

The answer is that **making a window visible and drawing its contents are two different operations**.

---

# Real-Life Analogy

Imagine you buy a new whiteboard for your office.

### Step 1

You hang the whiteboard on the wall.

Everyone can now see it.

This is similar to:

```cpp
ShowWindow()
```

The object exists and is visible.

---

### Step 2

Now you write something on the whiteboard.

Only after writing does it become useful.

This is similar to:

```cpp
UpdateWindow()
```

It tells Windows:

> "Draw the contents of this window now."

---

# ShowWindow() vs UpdateWindow()

Think of them as two separate responsibilities.

```text
CreateWindowEx()
        │
        ▼
Window Created

        │
        ▼
ShowWindow()
        │
        ▼
Window Becomes Visible

        │
        ▼
UpdateWindow()
        │
        ▼
Window Gets Painted
```

Notice that **visibility** and **painting** are independent concepts.

---

# What happens without UpdateWindow()?

When you call:

```cpp
ShowWindow(hwnd, nShowCmd);
```

Windows marks the window as visible.

However, Windows does **not necessarily paint it immediately**.

Instead, it schedules a paint operation for later by placing a **paint request** in the window's message queue.

Eventually, Windows sends a `WM_PAINT` message to your window procedure.

This deferred painting improves system performance because multiple paint requests can be combined.

---

# What does UpdateWindow() do?

When you call:

```cpp
UpdateWindow(hwnd);
```

Windows checks:

> "Does this window need painting?"

If the answer is **Yes**, Windows immediately sends a `WM_PAINT` message to your window procedure.

If the window is already up to date, `UpdateWindow()` does nothing.

---

# Internal Flow

Conceptually, Windows performs something like this:

```text
UpdateWindow(hwnd)
        │
        ▼
Does the window need repainting?
        │
   ┌────┴────┐
   │         │
  Yes        No
   │         │
   ▼         ▼
Send       Do Nothing
WM_PAINT
```

---

# Why doesn't ShowWindow() paint the window immediately?

Windows separates these responsibilities on purpose.

**ShowWindow()**

Responsible for:

* Showing the window
* Hiding the window
* Minimizing
* Maximizing
* Restoring

It is **not** responsible for drawing.

---

**UpdateWindow()**

Responsible for:

* Checking whether painting is required
* Sending `WM_PAINT` immediately if necessary

It is **not** responsible for changing visibility.

Keeping these tasks separate makes the window manager more efficient and flexible.

---

# What is `WM_PAINT`?

`WM_PAINT` is a message sent by Windows to tell your application:

> "Your client area needs to be redrawn."

Your `WndProc()` receives this message and performs the actual drawing.

Conceptually:

```text
UpdateWindow()
        │
        ▼
WM_PAINT
        │
        ▼
WndProc()
        │
        ▼
Draw Window Contents
```

At this stage, you don't need to know how `WM_PAINT` works internally. That will be covered later when learning the message loop and painting.

---

# Function Prototype

```cpp
BOOL UpdateWindow(
    HWND hWnd
);
```

---

# Parameter

```cpp
HWND hWnd
```

The handle of the window that may need repainting.

---

# Return Value

Returns a nonzero value if the function succeeds.

Returns zero if the function fails.

Unlike many Win32 APIs, there is usually no need to check the return value in typical applications.

---

# Do modern Win32 applications always call UpdateWindow()?

Many classic Win32 applications call:

```cpp
ShowWindow(hwnd, nShowCmd);
UpdateWindow(hwnd);
```

This ensures the first `WM_PAINT` message is processed immediately.

Even if `UpdateWindow()` is omitted, Windows will usually repaint the window eventually through its normal message processing.

Calling `UpdateWindow()` simply requests that the initial paint happen without waiting for the normal scheduling.

---

# Complete Startup Flow

```text
Program Starts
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
Window is Visible
        │
        ▼
First Paint Requested
```

---

# Key Takeaways

* `ShowWindow()` makes the window visible.
* `UpdateWindow()` requests the first paint immediately if the window needs repainting.
* Visibility and painting are two separate responsibilities.
* `UpdateWindow()` does **not** draw the window itself.
* `UpdateWindow()` may cause Windows to send a `WM_PAINT` message to your `WndProc()`.
* If the window does not need repainting, `UpdateWindow()` simply returns without doing anything.
