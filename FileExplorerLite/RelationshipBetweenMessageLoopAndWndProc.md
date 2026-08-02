# How the Message Loop and WndProc Work Together

## Introduction

A common question when learning Win32 is:

> **If I never call `WndProc()` myself, then who calls it?**

The answer is:

**Windows calls your `WndProc()` through the Message Loop.**

Your application never directly invokes `WndProc()`.

Instead, Windows and the message loop work together to deliver messages to it.

---

# The Big Picture

Until now, we have learned:

```text
RegisterClassEx()
        │
        ▼
Registers WndProc with Windows

CreateWindowEx()
        │
        ▼
Creates a Window

ShowWindow()
        │
        ▼
Makes Window Visible

UpdateWindow()
        │
        ▼
Requests First Paint

Message Loop
        │
        ▼
???

WndProc()
```

The missing connection is:

**How do messages reach `WndProc()`?**

---

# Where does Windows get the address of WndProc?

During registration, we wrote:

```cpp
wc.lpfnWndProc = WndProc;
```

Then we called:

```cpp
RegisterClassEx(&wc);
```

Windows stores the address of your window procedure inside its internal window class table.

Conceptually:

```text
MainWindowClass

Window Procedure
-------------------------
0x00007FF712341000
        │
        ▼
WndProc()
```

Every window created from this class will use this stored function.

---

# What happens when the user clicks the mouse?

Suppose the user clicks inside your window.

Windows detects the hardware event.

```text
Mouse Click
```

Windows converts it into a message.

```text
WM_LBUTTONDOWN
```

This message is placed into your application's message queue.

```text
Message Queue

-----------------------
WM_MOUSEMOVE
WM_LBUTTONDOWN
WM_PAINT
WM_SIZE
-----------------------
```

Nothing has reached `WndProc()` yet.

The message is simply waiting in the queue.

---

# The Message Loop Takes Over

Your application is continuously running:

```cpp
MSG msg{};

while (GetMessage(&msg, nullptr, 0, 0))
{
    TranslateMessage(&msg);
    DispatchMessage(&msg);
}
```

### Step 1

`GetMessage()`

removes the first message from the queue.

Example:

```text
Queue

WM_LBUTTONDOWN

        │
        ▼

MSG msg
```

---

### Step 2

`TranslateMessage()`

If necessary, it translates keyboard messages into character messages.

For mouse messages, nothing changes.

---

### Step 3

`DispatchMessage()`

This is the most important step.

It looks at:

```text
MSG

↓

Which window?

↓

HWND
```

Using the `HWND`, Windows finds the internal window object.

That window object contains:

* Window Class
* Window Procedure

Conceptually:

```text
HWND

        │
        ▼

Internal Window Object

        │
        ▼

Window Class

        │
        ▼

WndProc Address
```

Now Windows knows exactly which function should receive the message.

---

# Windows Calls Your WndProc()

Internally, Windows performs something conceptually similar to:

```cpp
WndProc(
    hwnd,
    WM_LBUTTONDOWN,
    wParam,
    lParam
);
```

Notice something important.

**You never wrote this function call.**

Windows performs it on your behalf.

---

# Complete Journey of a Message

```text
User Clicks Mouse
        │
        ▼
Windows Detects Click
        │
        ▼
Creates WM_LBUTTONDOWN
        │
        ▼
Places Message into Queue
        │
        ▼
GetMessage()
        │
        ▼
TranslateMessage()
        │
        ▼
DispatchMessage()
        │
        ▼
Windows Finds WndProc
        │
        ▼
Calls WndProc()
        │
        ▼
Your Code Executes
```

---

# Think of DispatchMessage() as a Delivery Driver

Imagine a courier company.

Customers place parcels into a warehouse.

```text
Warehouse

Package A
Package B
Package C
```

The warehouse is like the **message queue**.

The courier arrives.

He picks up one package.

```text
GetMessage()
```

He reads the delivery address.

```text
DispatchMessage()
```

He delivers it to the correct house.

```text
WndProc()
```

Your house receives the parcel.

Similarly:

* Windows creates messages.
* The message loop retrieves them.
* `DispatchMessage()` delivers them.
* `WndProc()` receives and processes them.

---

# Why Doesn't Windows Call WndProc Directly?

Imagine your application receives hundreds of events every second.

For example:

* Mouse movement
* Keyboard input
* Window resize
* Paint requests
* Timer events

If Windows interrupted your application immediately for every event, your code would become difficult to manage.

Instead, Windows stores events in a queue.

Your application processes them **one at a time**, in the order they are received.

This design makes event processing orderly, predictable, and efficient.

---

# Relationship Between the Components

```text
                    Windows

        Mouse
        Keyboard
        Resize
        Paint
             │
             ▼
      Create Messages
             │
             ▼
      Message Queue
             │
             ▼
      GetMessage()
             │
             ▼
    TranslateMessage()
             │
             ▼
    DispatchMessage()
             │
             ▼
 Finds WndProc using HWND
             │
             ▼
         WndProc()
             │
             ▼
     Your Application Code
```

---

# Responsibilities

| Component            | Responsibility                                                  |
| -------------------- | --------------------------------------------------------------- |
| Windows              | Detects events and creates messages.                            |
| Message Queue        | Stores pending messages.                                        |
| `GetMessage()`       | Retrieves the next message.                                     |
| `TranslateMessage()` | Converts keyboard messages into character messages when needed. |
| `DispatchMessage()`  | Delivers the message to the correct window procedure.           |
| `WndProc()`          | Processes the message and performs the application's response.  |

---

# Key Takeaways

* Windows never expects you to call `WndProc()` directly.
* During `RegisterClassEx()`, Windows stores the address of your `WndProc()`.
* Windows converts user and system events into messages.
* Messages are placed into the application's message queue.
* The message loop retrieves one message at a time.
* `DispatchMessage()` uses the `HWND` in the `MSG` structure to find the correct window.
* Windows then calls the registered `WndProc()` with that message.
* `WndProc()` is where your application's event-handling logic is executed.
