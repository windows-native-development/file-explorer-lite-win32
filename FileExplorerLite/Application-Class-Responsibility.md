# Engineering Decision: Moving Win32 Application Logic from main.cpp to Application Class

## Context

Initially, the Win32 application logic was placed directly inside `WinMain()`.

Example:

```cpp
int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int nShowCmd)
{
    // Register Window Class

    // Create Window

    // Show Window

    // Message Loop

    return 0;
}
```

This approach works for small programs, but as the application grows, `WinMain()` becomes responsible for too many things.

The entry point should only start the application, not contain the complete application implementation.

---

# Decision

Move Win32 application initialization and lifecycle management from `WinMain()` into a dedicated `Application` class.

The new structure:

```cpp
int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int nShowCmd)
{
    Application app(hInstance);

    return app.Run(nShowCmd);
}
```

The `Application` class becomes responsible for:

- Registering the window class.
- Creating the main window.
- Showing the window.
- Running the message loop.
- Managing application lifetime.

---

# Before and After Architecture

## Before

```
Windows OS
    |
    |
    v
WinMain()
    |
    |
    +----------------+
    |                |
    v                v
RegisterClass   CreateWindowEx
    |
    |
Message Loop
```

All responsibilities were inside one function.

Problems:

- Difficult to maintain.
- Difficult to extend.
- Hard to test.
- WinMain becomes large.
- No clear ownership of application lifecycle.

---

## After

```
Windows OS
    |
    |
    v
WinMain()
    |
    |
    v
Application Object
    |
    |
    +---------------------+
    |                     |
    v                     v
RegisterWindowClass()   CreateWindowEx()
    |
    |
Message Loop
```

Responsibilities are separated.

---

# Why Create an Application Class?

## 1. Separation of Responsibilities

`WinMain()` has only one responsibility:

> Start the application.

It should not know:

- How windows are registered.
- How windows are created.
- How messages are processed.

The `Application` class owns these details.

---

## 2. Better Code Organization

Instead of having:

```cpp
WinMain()
{
    // 200+ lines of Win32 code
}
```

we now have:

```cpp
WinMain()
{
    Application app(hInstance);

    return app.Run();
}
```

The entry point becomes simple and readable.

---

## 3. Encapsulation

The application state is stored inside the class.

Example:

```cpp
class Application
{
private:

    HINSTANCE m_hInstance;

    HWND m_hMainWindow;
};
```

The application instance handle and main window handle belong to the application.

They should not be global variables.

---

# Why Store HINSTANCE Inside Application?

Windows provides the application instance handle through:

```cpp
WinMain(
    HINSTANCE hInstance,
    ...)
```

This handle is required for Win32 operations.

Examples:

Registering a window class:

```cpp
WNDCLASSEX wc{};

wc.hInstance = m_hInstance;
```

Creating a window:

```cpp
CreateWindowEx(
    ...,
    m_hInstance,
    ...
);
```

Instead of passing `HINSTANCE` everywhere:

```cpp
RegisterWindowClass(hInstance);

CreateMainWindow(hInstance);

InitializeResources(hInstance);
```

the Application object stores it once.

---

# Why Use Constructor Initialization?

Constructor:

```cpp
Application::Application(HINSTANCE hInstance)
    : m_hInstance(hInstance)
{
}
```

Purpose:

When the Application object is created:

```cpp
Application app(hInstance);
```

the instance handle is immediately stored.

Object creation flow:

```
WinMain
    |
    |
    | hInstance
    |
    v
Application Constructor
    |
    |
    v
m_hInstance
```

The Application object now owns the information required for its lifetime.

---

# Why Use Member Initializer List?

Preferred:

```cpp
Application::Application(HINSTANCE hInstance)
    : m_hInstance(hInstance)
{
}
```

Instead of:

```cpp
Application::Application(HINSTANCE hInstance)
{
    m_hInstance = hInstance;
}
```

Benefits:

- Direct initialization.
- More efficient.
- Required for const members.
- Required for reference members.
- Standard C++ practice.

---

# Why Create Application Object on Stack?

Usage:

```cpp
Application app(hInstance);
```

The Application object lifetime matches the application lifetime.

Lifecycle:

```
Create Application
        |
        |
Run Application
        |
        |
Exit Message Loop
        |
        |
Destructor Called Automatically
```

Benefits:

- Automatic cleanup.
- No memory leak risk.
- Clear ownership.
- Simpler resource management.

---

# Why Not Use new?

Avoid:

```cpp
Application* app = new Application(hInstance);

app->Run();
```

because:

- Requires manual memory management.

Example:

```cpp
delete app;
```

If forgotten:

```
Allocated memory
        |
        |
Application exits
        |
        |
Memory leak
```

For a single application object, heap allocation provides no benefit.

---

# Application Class Responsibilities

The Application class should manage application-level tasks.

Responsibilities:

## 1. Store Application Information

Example:

```cpp
HINSTANCE m_hInstance;
```

---

## 2. Register Window Class

Function:

```cpp
bool RegisterWindowClass();
```

Purpose:

Tell Windows what type of window the application creates.

---

## 3. Create Main Window

Function:

```cpp
CreateWindowEx();
```

Purpose:

Create the application's main window.

---

## 4. Run Message Loop

Function:

```cpp
int Run();
```

Purpose:

Process Windows messages.

Example:

```cpp
while(GetMessage(&msg,nullptr,0,0))
{
    TranslateMessage(&msg);

    DispatchMessage(&msg);
}
```

---

# Benefits of This Design

## Maintainability

Future features can be added without modifying WinMain.

Examples:

- Multiple windows.
- Application settings.
- Resource management.
- Initialization sequence.

---

## Scalability

The application can grow from:

```
Simple Window
```

to:

```
Application
 |
 +-- Window Manager
 |
 +-- File System Manager
 |
 +-- Command Manager
 |
 +-- UI Components
```

without redesigning the entry point.

---

## Testability

Application logic exists inside a class instead of a global function.

Classes are easier to:

- Extend.
- Replace.
- Refactor.

---

## Industry Standard Practice

Professional C++ applications avoid putting large amounts of logic inside `main()` or `WinMain()`.

Common pattern:

```
Entry Point
      |
      |
Application Object
      |
      |
Subsystems
      |
      |
Actual Application Logic
```

Examples:

- Game engines.
- Desktop applications.
- Frameworks.
- Enterprise C++ applications.

---

# Final Design Decision

The Win32 project follows this architecture:

```cpp
int WINAPI WinMain(...)
{
    Application app(hInstance);

    return app.Run(nShowCmd);
}
```

The `Application` class owns the Win32 application lifecycle.

Reasons:

1. Keeps WinMain simple.
2. Separates startup from implementation.
3. Encapsulates application state.
4. Removes global variables.
5. Improves maintainability.
6. Provides a scalable architecture for future features.