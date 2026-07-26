# WinMain()

> **Learning Goal**
>
> Understand what `WinMain()` is, why Windows calls it, what each parameter
> means, and how it starts the life cycle of a Win32 desktop application.

---

# Real World Story

Imagine Windows is a large city.

One day you double-click your application icon.

You are **not** calling `WinMain()`.

Instead, you are submitting a request to Windows:

> "Please start my application."

Windows performs several tasks behind the scenes:

1. Loads your EXE into memory.
2. Creates a process.
3. Creates the primary thread.
4. Initializes the C/C++ runtime.
5. Collects startup information.
6. Finally, Windows calls **WinMain()**.

Think of `WinMain()` as the **front door** of your application.

Everything begins here.

---

# Application Startup Flow

```text
User

↓

Double Click EXE

↓

Windows Loader

↓

Load EXE into Memory

↓

Create Process

↓

Create Main Thread

↓

Initialize Runtime

↓

Call WinMain()

↓

Your Application Starts
```

---

# Function Signature

```cpp
int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nShowCmd
);
```

---

# Why Do We Need WinMain?

Windows needs one well-known function where it can transfer control after
loading the application.

Without `WinMain()`, Windows wouldn't know where your application's execution
should begin.

It acts as the entry point of a Win32 GUI application.

---

# Parameters

## 1. HINSTANCE hInstance

### What is it?

A handle that uniquely identifies the current application instance.

Windows creates this handle when it loads the executable into memory.

### Why is it needed?

It allows your application to access its own resources.

Examples:

- Icons
- Menus
- Dialogs
- Cursor
- Bitmap
- String Table
- Accelerator Table

### Memory Trick

Think of it as:

> **Application Identity Card**

or

> **Application Passport**

Whenever Windows asks

> "Which application owns this resource?"

You provide

```cpp
hInstance
```

---

## 2. HINSTANCE hPrevInstance

### What is it?

A handle to a previous instance of the application.

### Historical Background

This parameter existed only in 16-bit Windows.

It helped determine whether another copy of the application was already
running.

### Modern Windows

In 32-bit and 64-bit Windows

```cpp
hPrevInstance == NULL
```

Always.

Ignore it.

### Interview Point

It exists only for backward compatibility.

---

## 3. LPSTR lpCmdLine

### What is it?

Pointer to the command-line arguments passed to the application.

Example

```text
MyApp.exe File.txt
```

Then

```cpp
lpCmdLine
```

contains

```text
File.txt
```

The executable name is NOT included.

### Common Uses

- Open a file
- Load a project
- Receive automation arguments
- Debugging

### Memory Trick

Think

> Instructions from Windows.

---

## 4. int nShowCmd

### What is it?

Tells your application how Windows wants the main window to appear initially.

Common values

```cpp
SW_SHOW

SW_MINIMIZE

SW_MAXIMIZE

SW_HIDE
```

Usually passed directly to

```cpp
ShowWindow(...)
```

### Memory Trick

Think

> Initial Window Appearance

---

# Return Value

```cpp
return 0;
```

The returned integer becomes the application's exit code.

Generally

```cpp
0
```

means successful execution.

---

# Inside WinMain()

Typically the following steps happen.

```text
1. Register Window Class

↓

2. Create Window

↓

3. Show Window

↓

4. Update Window

↓

5. Start Message Loop

↓

6. Wait Until Application Ends

↓

7. Return Exit Code
```

---

# Typical WinMain Skeleton

```cpp
int WINAPI WinMain(...)
{
    // Register window class

    // Create window

    // Show window

    // Update window

    // Message loop

    return 0;
}
```

---

# Memory Story

Imagine opening a hotel.

Windows is the government.

You apply for permission.

The government

- builds the building
- assigns electricity
- assigns water
- assigns an address

Finally says

> "Everything is ready."

Now the hotel manager enters.

That manager is

```cpp
WinMain()
```

Everything before `WinMain()` is Windows' responsibility.

Everything after `WinMain()` is your responsibility.

---

# Common Interview Questions

### What is WinMain()?

The entry point of a Win32 GUI application. Windows calls it after loading the application into memory.

---

### Who calls WinMain()?

Windows Operating System.

Never call it yourself.

---

### Difference between main() and WinMain()

| main() | WinMain() |
|----------|------------|
| Console applications | GUI applications |
| CRT starts execution | Windows starts execution |
| Console window | No console window |

---

### Why is hPrevInstance always NULL?

Because it was only used in 16-bit Windows and is kept for backward compatibility.

---

### What is hInstance used for?

To identify the current application instance and load resources such as icons, menus, dialogs, cursors, and string tables.

---

# Common Mistakes

❌ Calling WinMain()

Windows calls it automatically.

---

❌ Using hPrevInstance

Ignore it in modern applications.

---

❌ Confusing hInstance with HWND

`HINSTANCE`

Represents the application.

`HWND`

Represents a window.

---

# Summary

WinMain is the starting point of every Win32 GUI application.

Windows loads the application into memory, prepares everything required to run
it, and then calls WinMain.

WinMain is responsible for creating the application's main window, displaying
it, and starting the message loop that keeps the application running.

---

# Remember Forever

```
User

↓

Double Click EXE

↓

Windows Loads Application

↓

Windows Calls WinMain()

↓

Register Window Class

↓

Create Window

↓

Show Window

↓

Message Loop

↓

Application Runs
```

## One-Line Memory Trick

> **"Windows prepares the stage, then hands the microphone to `WinMain()`. From that moment, your application is in control until it exits."**