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


============================================================================================================================================


# DefWindowProc() — Windows' Default Window Procedure

## Introduction

Every Win32 window has a **Window Procedure (`WndProc`)**.

`WndProc` is responsible for processing all messages sent to a window.

However, your application **does not need to handle every possible Windows message**.

Windows itself already knows how to perform many common operations such as:

* Moving a window
* Resizing a window
* Minimizing
* Maximizing
* Closing
* Activating
* Drawing the non-client area (title bar, borders, scroll bars)

Instead of forcing every application to implement these behaviors from scratch, Windows provides a function called **`DefWindowProc()`**.

It performs the **default processing** for any message that your application does not explicitly handle.

---

# Why is DefWindowProc() Required?

Imagine you create a new window.

The user immediately tries to:

* Drag the title bar
* Resize the window
* Click the minimize button
* Click the maximize button
* Move the mouse
* Press keyboard shortcuts

Did you write code for all of those operations?

Usually, **no**.

Yet the window still behaves like a normal Windows window.

Why?

Because Windows processes those messages using `DefWindowProc()`.

---

# Real-Life Analogy

Imagine you own a restaurant.

Customers ask for many different things.

Some requests require the restaurant owner personally.

Examples:

* Refund request
* Special food preparation
* VIP reservation

But most requests are routine:

* Water
* Spoon
* Menu card
* Bill

The waiter already knows how to handle these standard requests.

The owner doesn't need to be involved.

```text id="u8pf4a"
Customer Request
        │
        ▼
Restaurant Owner

Can you handle it?
        │
   ┌────┴────┐
   │         │
 Yes         No
   │         │
   ▼         ▼
Handle     Waiter Handles
Yourself   (Default Process)
```

Your `WndProc()` is the restaurant owner.

`DefWindowProc()` is the experienced waiter who automatically handles all standard requests.

---

# Function Prototype

```cpp id="8hpk0y"
LRESULT DefWindowProc(
    HWND   hWnd,
    UINT   Msg,
    WPARAM wParam,
    LPARAM lParam
);
```

Notice that the parameters are exactly the same as your `WndProc()`.

This allows Windows to continue processing the message seamlessly.

---

# Typical WndProc Structure

Most Win32 applications follow this pattern:

```cpp id="z6m1fh"
LRESULT CALLBACK WndProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (msg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    case WM_PAINT:
        // Paint window
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}
```

Notice the last line.

If your code does not process the message, it is forwarded to `DefWindowProc()`.

---

# What Happens Internally?

Suppose the user clicks the maximize button.

Windows creates:

```text id="qyrqci"
WM_SYSCOMMAND

SC_MAXIMIZE
```

The message arrives in your `WndProc()`.

```text id="s4pc8y"
WndProc()

↓

switch(msg)
```

Your switch statement checks every case.

```text id="06j7mz"
WM_PAINT ?

No

↓

WM_DESTROY ?

No

↓

WM_SIZE ?

No
```

Your application does not handle this message.

Instead of ignoring it:

```cpp id="fbwj4i"
return DefWindowProc(
    hwnd,
    msg,
    wParam,
    lParam);
```

Windows then performs the default maximize operation.

---

# Internal Flow

Conceptually:

```text id="z9svjp"
Windows Creates Message
        │
        ▼
Message Loop
        │
        ▼
DispatchMessage()
        │
        ▼
WndProc()
        │
        ▼
Does Application Handle It?
        │
   ┌────┴────┐
   │         │
 Yes         No
   │         │
   ▼         ▼
Your Code  DefWindowProc()
                │
                ▼
      Windows Default Behavior
```

---

# What Happens if You Don't Call DefWindowProc()?

Suppose you write:

```cpp id="e8t2fh"
LRESULT CALLBACK WndProc(...)
{
    return 0;
}
```

Every single message is ignored.

The window may:

* Not move
* Not resize
* Not minimize
* Not maximize
* Not close correctly
* Not redraw properly
* Behave unexpectedly

Your application has prevented Windows from performing its normal behavior.

---

# Why Doesn't Windows Handle Everything Automatically?

Windows gives applications complete control.

Sometimes developers want custom behavior.

For example:

* A borderless window
* A custom title bar
* A game window
* A media player
* A kiosk application

In these cases, the application may intentionally replace the default behavior for specific messages.

For every other message, Windows can still provide its standard implementation through `DefWindowProc()`.

---

# Does DefWindowProc() Handle Every Message?

No.

It only performs the default behavior **for messages that have a defined default action**.

Some messages require your application to provide an implementation.

For example:

```text id="vjlwmr"
WM_CREATE

↓

Initialize Application
```

Windows cannot know how your application should initialize itself.

Similarly:

```text id="n6bjlwm"
WM_COMMAND

↓

User Clicked Save
```

Only your application knows what "Save" means.

Those messages must be handled by your code.

---

# Which Messages Are Commonly Handled by Applications?

Applications typically handle messages such as:

* `WM_CREATE`
* `WM_PAINT`
* `WM_SIZE`
* `WM_COMMAND`
* `WM_TIMER`
* `WM_DESTROY`
* `WM_KEYDOWN`
* `WM_CHAR`
* `WM_MOUSEMOVE`

All remaining messages are usually forwarded to `DefWindowProc()`.

---

# Why Return the Result?

Notice:

```cpp id="x50hwm"
return DefWindowProc(
    hwnd,
    msg,
    wParam,
    lParam);
```

`DefWindowProc()` returns an `LRESULT`.

Some Windows messages expect a return value.

Examples include:

* Whether the message was processed
* The result of a calculation
* Status information
* Default processing outcome

Returning the result allows Windows to continue its internal message handling correctly.

---

# Complete Message Journey

```text id="dtb4mv"
User Action
        │
        ▼
Windows Creates Message
        │
        ▼
Message Queue
        │
        ▼
GetMessage()
        │
        ▼
DispatchMessage()
        │
        ▼
WndProc()
        │
        ▼
Application Handles Message?
        │
   ┌────┴────┐
   │         │
 Yes         No
   │         │
   ▼         ▼
Return 0   DefWindowProc()
                │
                ▼
      Windows Performs Default Action
```

---

# Best Practices

✔ Handle only the messages your application needs.

✔ Return immediately after processing a message.

```cpp id="jlwmc8"
case WM_DESTROY:
    PostQuitMessage(0);
    return 0;
```

✔ Forward all unhandled messages to `DefWindowProc()`.

```cpp id="npf44n"
return DefWindowProc(
    hwnd,
    msg,
    wParam,
    lParam);
```

This preserves the standard Windows behavior users expect.

---

# Key Takeaways

* `DefWindowProc()` is the default window procedure provided by Windows.
* It processes messages that your application does not explicitly handle.
* It implements standard window behaviors such as moving, resizing, minimizing, maximizing, and other system-managed operations.
* Your `WndProc()` should handle only the messages relevant to your application.
* Unhandled messages should be forwarded to `DefWindowProc()`.
* Omitting `DefWindowProc()` for unhandled messages can cause the window to lose standard Windows behavior.
* `DefWindowProc()` returns an `LRESULT`, and that return value should be returned from your `WndProc()`.
