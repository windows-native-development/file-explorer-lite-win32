# Introducing MainWindow

## Overview

As the project grows, keeping all Win32-related code inside the `Application` class quickly becomes difficult to maintain. Initially, the `Application` class was responsible for both managing the application lifecycle and creating the native Win32 window.

To improve the architecture, a dedicated `MainWindow` (or `Window`) class is introduced.

This refactoring separates the responsibilities of the application from the responsibilities of the native window, resulting in a cleaner, more maintainable, and scalable design.

---

# Before Refactoring

Initially, the project structure looked like this:

```text
WinMain
   │
   ▼
Application
   │
   ├── RegisterWindowClass()
   ├── CreateWindowEx()
   ├── ShowWindow()
   ├── UpdateWindow()
   ├── WndProc()
   ├── Message Loop
   └── Shutdown
```

The `Application` class was responsible for:

- Managing the application lifecycle.
- Registering the window class.
- Creating the native window.
- Displaying the window.
- Processing window messages.
- Running the message loop.

Although this works for a small project, it mixes multiple responsibilities into a single class.

---

# Problems with the Previous Design

The original design had several drawbacks.

## Multiple Responsibilities

The `Application` class handled unrelated tasks.

For example:

- Application startup
- Native window creation
- Window message handling
- Window registration
- Application shutdown

A single class should not be responsible for all of these.

---

## Difficult to Maintain

As more features are added:

- Menu Bar
- Toolbar
- Status Bar
- TreeView
- ListView
- File Explorer logic

the `Application` class would continue to grow, making it difficult to understand and maintain.

---

## Poor Separation

The application lifecycle and native window management represent two different concerns.

Keeping them together increases coupling between unrelated functionality.

---

# After Refactoring

The responsibilities are divided into two classes.

```text
WinMain
   │
   ▼
Application
   │
   ├── Owns HINSTANCE
   ├── Creates MainWindow
   ├── Runs Message Loop
   └── Shuts Down
           │
           ▼
      MainWindow
           │
           ├── RegisterWindowClass()
           ├── CreateWindowEx()
           ├── WndProc()
           ├── ShowWindow()
           ├── UpdateWindow()
           └── Owns HWND
```

---

# Responsibilities of Application

The `Application` class now focuses only on the application lifecycle.

Its responsibilities are:

- Store the application instance (`HINSTANCE`)
- Create the main window
- Start the message loop
- Shut down the application

It no longer knows how the native window is created.

Conceptually, the application simply says:

```cpp
MainWindow.Create();
MainWindow.Show();
```

The implementation details remain hidden inside the `MainWindow` class.

---

# Responsibilities of MainWindow

The `MainWindow` class is responsible for everything related to the native Win32 window.

This includes:

- Registering the window class
- Creating the native window
- Owning the window handle (`HWND`)
- Processing window messages
- Showing and updating the window

Every operation that directly interacts with the Win32 API belongs here.

---

# What Did We Achieve?

Introducing the `MainWindow` class provides several architectural improvements.

## 1. Single Responsibility Principle (SRP)

Each class now has one primary responsibility.

### Application

Responsible for:

- Starting the application
- Running the message loop
- Shutting down

### MainWindow

Responsible for:

- Creating and managing the native window

Each class now has only one reason to change.

---

## 2. Separation of Concerns

Two different concerns are separated.

### Application Concern

Managing the application's lifetime.

### Window Concern

Managing the native Win32 window.

This makes the architecture easier to understand.

---

## 3. Encapsulation

The `Application` class no longer needs to know how a window is created.

Instead of calling multiple Win32 APIs directly:

```cpp
RegisterClassEx(...);

CreateWindowEx(...);

ShowWindow(...);

UpdateWindow(...);
```

the application simply calls:

```cpp
window.Create();
window.Show();
```

The implementation details are hidden inside the `MainWindow` class.

---

## 4. Reduced Coupling

Previously, the `Application` class directly depended on numerous Win32 APIs.

Now it only communicates with the `MainWindow` interface.

This reduces coupling between the application logic and the Win32 implementation.

---

## 5. Better Abstraction

The architecture now expresses **what** the application wants to do instead of **how** it is done.

Instead of exposing low-level API calls, the application uses high-level operations:

```cpp
window.Create();
window.Show();
```

The implementation can change without affecting the rest of the application.

---

## 6. Improved Maintainability

All native window-related code now exists in one place.

Future modifications such as:

- Custom icons
- DPI awareness
- Dark mode
- Custom cursors
- Window resizing

can be implemented inside `MainWindow` without modifying the `Application` class.

---

## 7. Better Scalability

As the project grows, additional components can be added naturally.

```text
Application
│
├── MainWindow
├── MenuBar
├── Toolbar
├── StatusBar
├── ExplorerPane
├── NavigationPane
├── FileSystem
└── Settings
```

The architecture remains organized because each component has a well-defined responsibility.

---

# Final Architecture

```text
WinMain
   │
   ▼
Application
   │
   ├── Owns HINSTANCE
   ├── Creates MainWindow
   ├── Runs Message Loop
   └── Shuts Down
           │
           ▼
      MainWindow
           │
           ├── RegisterWindowClass()
           ├── CreateWindowEx()
           ├── WndProc()
           ├── ShowWindow()
           ├── UpdateWindow()
           └── Owns HWND
```

---

# Benefits

- Cleaner architecture
- Better separation of responsibilities
- Easier maintenance
- Easier debugging
- Lower coupling
- Better encapsulation
- Improved scalability
- Easier future expansion
- Follows modern object-oriented design principles

---

# Conclusion

Introducing the `MainWindow` class is an important architectural milestone in the project.

Rather than allowing the `Application` class to become responsible for every aspect of the program, responsibilities are clearly divided between application management and window management.

This design creates a solid foundation for implementing the user interface, including menus, toolbars, status bars, TreeView, ListView, and the remaining File Explorer functionality while keeping the codebase clean, modular, and easy to extend.