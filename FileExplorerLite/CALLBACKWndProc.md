# CALLBACK WndProc

> **Learning Goal**
>
> Understand what `WndProc` is, why Windows requires it, how Windows communicates
> with your application, and the purpose of each parameter.

---

# What is WndProc?

`WndProc` (Window Procedure) is a callback function that Windows automatically
calls whenever a message (event) is sent to a window.

Unlike normal functions, your application never calls `WndProc` directly.
Windows calls it whenever something happens to the window.

Examples include:

- Creating a window
- Painting the window
- Resizing
- Keyboard input
- Mouse input
- Closing the window

It acts as the central message handler for the window.

---

# Why Does Windows Need WndProc?

Windows is an **event-driven operating system**.

Instead of continuously asking your application if something happened,
Windows waits for an event and then notifies your application.

Since Windows cannot decide how every application should respond, it forwards
each event to the application's `WndProc`.

Your application decides what action to take.

---

# Story (Remember Forever)

Imagine Windows is a hotel.

- **Windows** is the Receptionist.
- **WndProc** is the Hotel Manager.

Whenever a guest arrives, the receptionist never makes decisions.

Instead, the receptionist walks to the manager and says:

> "Manager, something happened."

The manager then decides what should happen next.

Windows behaves exactly the same way.

Whenever an event occurs, Windows delivers the information to `WndProc`,
and `WndProc` decides how the application should respond.

---

# Function Signature

```cpp
LRESULT CALLBACK WndProc(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
);
```

---

# Understanding Each Parameter

## HWND hwnd

Represents the window that received the message.

Think of it as the identity of the window.

Ask yourself:

> **Which window is this message for?**

Examples:

- Main Window
- Settings Window
- About Dialog

Without `hwnd`, Windows would not know which window should process the event.

---

## UINT message

Specifies **what happened**.

This is the message identifier sent by Windows.

Examples:

```text
WM_CREATE
WM_PAINT
WM_SIZE
WM_COMMAND
WM_CLOSE
WM_DESTROY
```

Every message represents a different event.

---

## WPARAM wParam

Contains additional message-specific information.

Usually stores short or summary information related to the message.

Examples:

- Virtual key code
- Button ID
- Menu ID
- Resize state

The meaning of `wParam` depends on the message being processed.

---

## LPARAM lParam

Contains detailed information related to the message.

Examples include:

- Mouse coordinates
- Window width and height
- Pointer to additional data
- Control handle

Like `wParam`, its meaning depends on the current message.

---

# Message Flow

```text
User Action

        │
        ▼

Windows Detects Event

        │
        ▼

Windows Creates a Message

        │
        ▼

Windows Calls WndProc()

        │
        ▼

Application Processes the Message

        │
        ▼

Returns Result to Windows
```

---

# Why is WndProc a Callback?

A callback is a function whose address is provided to another system, allowing
that system to call it later when required.

During window class registration, you provide the address of `WndProc`.

```cpp
wc.lpfnWndProc = WndProc;
```

Later, whenever an event occurs, Windows automatically calls this function.

Your code never calls it directly.

---

# Why Doesn't Windows Handle Everything?

Every application behaves differently.

For example:

- Pressing **Enter** in Notepad creates a new line.
- Pressing **Enter** in Calculator performs a calculation.
- Pressing **Enter** in a game may make the character jump.

Windows cannot determine the correct behavior for every application.

Instead, it simply reports the event and lets the application decide.

---

# Return Value

```cpp
LRESULT
```

Represents the result of processing the message.

If your application does not handle a message, it should pass the message to
`DefWindowProc()`.

```cpp
return DefWindowProc(hwnd, message, wParam, lParam);
```

This allows Windows to perform the default processing.

---

# Common Messages

| Message | Purpose |
|----------|---------|
| WM_CREATE | Window is being created |
| WM_PAINT | Window needs repainting |
| WM_SIZE | Window size changed |
| WM_COMMAND | Menu or control notification |
| WM_CLOSE | User requested window close |
| WM_DESTROY | Window is being destroyed |

---

# Common Interview Questions

### What is WndProc?

`WndProc` is the callback function that processes messages sent to a Win32 window.

---

### Who calls WndProc?

Windows Operating System.

---

### Why is it called a callback?

Because Windows calls it whenever a window message occurs.

---

### What does HWND represent?

The handle that identifies the window receiving the message.

---

### What is stored in message?

The type of event that occurred.

---

### What is the difference between wParam and lParam?

- `wParam` contains additional message-specific information.
- `lParam` contains detailed message-specific data.

Their meanings depend on the current message.

---

### Why should DefWindowProc() be called?

To allow Windows to perform the default processing for messages that your
application does not handle.

---

# Common Mistakes

❌ Calling `WndProc()` directly.

Windows calls it automatically.

---

❌ Returning without calling `DefWindowProc()` for unhandled messages.

This can prevent Windows from performing expected default behavior.

---

❌ Assuming `wParam` and `lParam` always contain the same type of data.

Their meanings change depending on the message.

---

# Summary

`WndProc` is the communication point between Windows and your application.

Whenever an event occurs, Windows creates a message and calls `WndProc`.

Your application examines the message, decides how to respond, and returns the
result to Windows.

---

# Remember Forever

```
Windows

↓

Something Happens

↓

Create Message

↓

Call WndProc

↓

Application Decides

↓

Return Result

↓

Windows Continues
```

## Memory Trick

```
HWND    → Which window?

Message → What happened?

WPARAM  → Quick details

LPARAM  → Detailed data

WndProc → Window Manager

Windows → Receptionist
```