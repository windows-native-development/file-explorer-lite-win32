# C++ Header and Source File Pattern

## 1. Overview

A common C++ project structure separates a class into two files:

```text
ClassName.h
ClassName.cpp
```

The header file describes the class interface.

The source file contains the implementation of that interface.

This separation is one of the fundamental patterns used in C++ projects, especially in larger applications and libraries.

The basic relationship is:

```text
ClassName.h
    │
    │ declares
    ▼
  Class
    ▲
    │ implements
    │
ClassName.cpp
```

---

# 2. Why Separate `.h` and `.cpp`?

The primary reason is to separate:

> **What a class provides** from **how the class works internally**.

The header describes what other parts of the program are allowed to use.

The source file describes how those operations are implemented.

This provides:

* Clear interfaces
* Encapsulation
* Separation of responsibilities
* Easier maintenance
* Better code organization
* Reduced coupling
* Faster incremental compilation in larger projects
* Reusability
* Easier navigation through a codebase

---

# 3. The Header File

A header file normally contains the **declaration** of a class.

Example:

```cpp
#pragma once

class Calculator
{
public:
    Calculator();

    int Add(int a, int b);
};
```

The header tells other code:

> A class named `Calculator` exists and provides these public operations.

It does not necessarily contain the implementation of those operations.

Conceptually:

```text
Calculator.h
    │
    ├── Class name
    ├── Public interface
    ├── Private members
    └── Type information
```

---

# 4. The Source File

The source file contains the **definitions** or implementations of the class members declared in the header.

Example:

```cpp
#include "Calculator.h"

Calculator::Calculator()
{
}

int Calculator::Add(int a, int b)
{
    return a + b;
}
```

The source file tells the compiler:

> This is how the functions declared by `Calculator` actually work.

Conceptually:

```text
Calculator.cpp
    │
    ├── Constructor implementation
    └── Function implementation
```

---

# 5. Declaration vs Definition

Understanding this distinction is essential.

## Declaration

A declaration tells the compiler that something exists.

```cpp
int Add(int a, int b);
```

This says:

> There is a function named `Add` that accepts two integers and returns an integer.

It does not provide the function body.

---

## Definition

A definition provides the implementation.

```cpp
int Calculator::Add(int a, int b)
{
    return a + b;
}
```

This says:

> Here is the actual implementation of `Add`.

Therefore:

```text
Declaration
    ↓
What exists?

Definition
    ↓
How does it work?
```

---

# 6. Why Put the Declaration in the Header?

Other source files need to know how to use a class.

For example:

```cpp
#include "Calculator.h"

Calculator calculator;

int result = calculator.Add(10, 20);
```

The compiler needs to know:

* `Calculator` exists
* `Add()` exists
* `Add()` accepts two integers
* `Add()` returns an integer

The header provides this information.

The user of the class does not need to know how `Add()` is implemented.

---

# 7. Why Put the Implementation in the `.cpp` File?

The implementation can be kept separate from the public interface.

For example:

```cpp
int Calculator::Add(int a, int b)
{
    return a + b;
}
```

Another part of the application only needs to know:

```cpp
int Add(int a, int b);
```

It does not need to know the internal implementation.

This creates a clear boundary:

```text
              Class Interface
                    │
                    ▼
              ┌─────────────┐
              │   Header    │
              └─────────────┘
                    │
                    │ hides implementation details
                    ▼
              ┌─────────────┐
              │    Source   │
              │    File     │
              └─────────────┘
```

---

# 8. Encapsulation

Separating the interface from the implementation supports **encapsulation**.

Encapsulation means that a class controls how its internal implementation and state are accessed.

Example:

```cpp
class Calculator
{
public:
    int Add(int a, int b);

private:
    int m_internalValue;
};
```

Other classes can use:

```cpp
calculator.Add(10, 20);
```

but they cannot directly access:

```cpp
calculator.m_internalValue;
```

because it is private.

The header exposes the intended interface while keeping implementation details controlled.

---

# 9. Public Interface

A class's public section represents what other parts of the application are allowed to use.

Example:

```cpp
class FileManager
{
public:
    bool Open();
    void Close();
};
```

Another class can use:

```cpp
FileManager manager;

manager.Open();
manager.Close();
```

The calling code does not need to know how `Open()` or `Close()` work internally.

This is an important design principle:

> Depend on the interface, not the implementation.

---

# 10. Private Implementation

The implementation can contain details that should not be exposed to users of the class.

Example:

```cpp
#include "FileManager.h"

bool FileManager::Open()
{
    // Internal implementation
    // ...
    
    return true;
}

void FileManager::Close()
{
    // Internal implementation
    // ...
}
```

The caller only sees the public interface declared in the header.

---

# 11. The `ClassName::` Scope Resolution Operator

When a member function is implemented outside the class definition, the class name is followed by `::`.

Example:

```cpp
int Calculator::Add(int a, int b)
{
    return a + b;
}
```

The:

```cpp
Calculator::
```

means:

> This function belongs to the `Calculator` class.

Without it:

```cpp
int Add(int a, int b)
{
    return a + b;
}
```

would represent a different free function rather than the member function of `Calculator`.

---

# 12. Why Include the Header in the `.cpp` File?

The source file normally includes its corresponding header:

```cpp
#include "Calculator.h"
```

This allows the source file to see the class declaration before defining its members.

The relationship is:

```text
Calculator.h
     │
     │ included by
     ▼
Calculator.cpp
```

Then:

```cpp
Calculator::Add(...)
```

can be matched against:

```cpp
int Add(int a, int b);
```

declared in the class.

---

# 13. Why Include the Header in Other `.cpp` Files?

Suppose another class wants to use `Calculator`.

It includes:

```cpp
#include "Calculator.h"
```

Now it knows the public interface.

Example:

```cpp
#include "Calculator.h"

void Process()
{
    Calculator calculator;

    int result = calculator.Add(10, 20);
}
```

The calling source file does not need to include the implementation source file.

It should not do this:

```cpp
#include "Calculator.cpp"
```

Instead:

```cpp
#include "Calculator.h"
```

The implementation is compiled separately and later connected by the linker.

---

# 14. Compilation Model

A simplified C++ build process looks like this:

```text
                 Header
                   │
                   ▼
             ┌───────────┐
             │ Calculator│
             │   .h      │
             └───────────┘
                   │
                   ▼
             Compiler
                   │
                   ▼
             Calculator.cpp
                   │
                   ▼
             Object Code
                   │
                   │
                   ▼
                Linker
                   │
                   ▼
             Final Program
```

More accurately, multiple `.cpp` files are compiled separately:

```text
Calculator.cpp ────────┐
                        │
FileManager.cpp ───────┤
                        ├──► Linker ──► Application
MainWindow.cpp ────────┤
                        │
Application.cpp ───────┘
```

Headers provide declarations needed during compilation.

The linker connects the declarations used by one source file with the definitions produced by another source file.

---

# 15. Why This Matters in Large Projects

Imagine an application with hundreds of classes.

If every class implementation were placed directly into one large file, the project would become difficult to understand and maintain.

Instead:

```text
Application/
│
├── Application.h
├── Application.cpp
│
├── Window/
│   ├── Window.h
│   └── Window.cpp
│
├── FileManager/
│   ├── FileManager.h
│   └── FileManager.cpp
│
└── Logger/
    ├── Logger.h
    └── Logger.cpp
```

Each component has a clear boundary.

---

# 16. Relationship Between Components

Suppose one class uses another:

```text
Application
     │
     ▼
 Window
     │
     ▼
FileManager
```

The `Window` class does not need to know every implementation detail of `FileManager`.

It only needs the interface it uses.

For example:

```cpp
class FileManager
{
public:
    bool Open();
};
```

Then:

```cpp
bool Window::OpenFile()
{
    return m_fileManager.Open();
}
```

This creates a clean dependency:

```text
Window
   │
   │ depends on public interface
   ▼
FileManager
```

---

# 17. Header Files as Contracts

A useful way to think about a header file is as a **contract**.

For example:

```cpp
class FileManager
{
public:
    bool Open();
    void Close();
};
```

The class is effectively saying:

> If you use this class, these are the operations I provide.

The implementation can change:

```cpp
bool FileManager::Open()
{
    // Implementation version 1
}
```

Later it can be changed:

```cpp
bool FileManager::Open()
{
    // Implementation version 2
}
```

The calling code can remain unchanged as long as the public interface remains compatible.

Therefore:

```text
Header
   ↓
Public contract

Source
   ↓
Implementation of the contract
```

---

# 18. Separation of Interface and Implementation

The pattern can be summarized as:

```text
             CLASS
               │
        ┌──────┴──────┐
        │             │
        ▼             ▼
    Interface     Implementation
        │             │
        ▼             ▼
      .h file       .cpp file
```

The interface answers:

> What can this class do?

The implementation answers:

> How does this class do it?

---

# 19. Example Using an Application Component

Consider a component called `Logger`.

### Header

```cpp
#pragma once

class Logger
{
public:
    Logger();

    void Log(const char* message);
};
```

The header tells the rest of the application that `Logger` provides:

```text
Logger
 ├── Logger()
 └── Log()
```

### Source

```cpp
#include "Logger.h"

Logger::Logger()
{
}

void Logger::Log(const char* message)
{
    // Actual logging implementation
}
```

Another class can simply use:

```cpp
#include "Logger.h"

Logger logger;

logger.Log("Application started");
```

The calling class does not need to know the internal logging implementation.

---

# 20. Object Creation

The header/source separation does not itself create an object.

For example:

```cpp
Logger logger;
```

creates an object.

The type information comes from:

```cpp
#include "Logger.h"
```

The implementation of the constructor and member functions comes from the compiled source file.

Conceptually:

```text
Logger.h
    ↓
Compiler knows what Logger is
    ↓
Logger logger;
    ↓
Object is created
    ↓
Logger::Logger() implementation
    ↓
comes from Logger.cpp
```

This distinction is important:

> The `.h` file describes the class; the `.cpp` file implements it; another part of the program creates and uses objects of that class.

---

# 21. Composition Example

A class can contain another class as a member.

Example:

```cpp
class Window
{
private:
    Logger m_logger;
};
```

When a `Window` object is created:

```cpp
Window window;
```

the `m_logger` member is automatically constructed as part of the `Window` object.

Conceptually:

```text
Window object
│
├── Window state
│
└── m_logger
      │
      └── Logger object
```

This is called **composition**.

The same principle can be used for many application components.

---

# 22. Public Functions and Encapsulation

Suppose a class has:

```cpp
class FileManager
{
public:
    bool Open();

private:
    void ReadHeader();
    void ValidateFile();
};
```

Other classes can call:

```cpp
manager.Open();
```

but cannot directly call:

```cpp
manager.ReadHeader();
```

The implementation can therefore be structured internally without exposing every operation to the rest of the application.

This helps maintain a small and understandable public interface.

---

# 23. Why Not Put Everything in the Header?

It is technically possible to implement many functions directly inside a header:

```cpp
class Calculator
{
public:
    int Add(int a, int b)
    {
        return a + b;
    }
};
```

However, for larger classes this can make headers:

* Large
* Difficult to read
* More tightly coupled
* More expensive to recompile when changed
* More exposed to implementation details

Separating implementation into a `.cpp` file often keeps the header cleaner.

---

# 24. Why Not Put Everything in the `.cpp`?

A class declaration needs to be visible to code that wants to use the class.

If the class declaration existed only in the `.cpp` file, other source files would not know the class interface.

Therefore, reusable class interfaces are commonly placed in headers.

---

# 25. Include Guards and `#pragma once`

A header can potentially be included multiple times through different dependencies.

To prevent multiple definitions of the same declarations, headers commonly use:

```cpp
#pragma once
```

Example:

```cpp
#pragma once

class Logger
{
public:
    void Log(const char* message);
};
```

`#pragma once` tells the compiler to process that header only once per compilation unit.

Another traditional technique is an include guard:

```cpp
#ifndef LOGGER_H
#define LOGGER_H

class Logger
{
public:
    void Log(const char* message);
};

#endif
```

Modern C++ projects commonly use:

```cpp
#pragma once
```

because it is simple and widely supported by modern compilers.

---

# 26. General Project Pattern

For a class named `Component`:

```text
Component.h
Component.cpp
```

The header contains:

```cpp
#pragma once

class Component
{
public:
    Component();

    void DoSomething();
};
```

The source contains:

```cpp
#include "Component.h"

Component::Component()
{
}

void Component::DoSomething()
{
    // Implementation
}
```

Another class uses it through:

```cpp
#include "Component.h"

Component component;

component.DoSomething();
```

The relationship is:

```text
                 Component.h
                      │
                      │ declares
                      ▼
                  Component
                      ▲
                      │ implemented by
                      │
                 Component.cpp
                      ▲
                      │
                      │ used through header
                      │
               Other source file
```

---

# 27. Standard Rule of Thumb

When designing a class, think in this order:

### Header

Ask:

> What should other parts of the program know about this class?

Put the required interface in the header.

### Source

Ask:

> How should those operations actually work?

Put the implementation in the source file.

### User of the class

Ask:

> What public operations do I need?

Include the header and use the public interface.

---

# 28. Example in an Application Architecture

A typical application can have:

```text
Application
│
├── Application.h
├── Application.cpp
│
├── Window
│   ├── Window.h
│   └── Window.cpp
│
├── Menu
│   ├── Menu.h
│   └── Menu.cpp
│
├── Toolbar
│   ├── Toolbar.h
│   └── Toolbar.cpp
│
└── StatusBar
    ├── StatusBar.h
    └── StatusBar.cpp
```

Each component follows the same pattern:

```text
<Component>.h
    ↓
Public interface

<Component>.cpp
    ↓
Implementation
```

This creates consistency throughout the codebase.

---

# 29. Key Concepts to Remember

### Header file

```text
What does the class provide?
```

### Source file

```text
How does the class provide it?
```

### Declaration

```cpp
void DoSomething();
```

Tells the compiler that the function exists.

### Definition

```cpp
void Component::DoSomething()
{
    // implementation
}
```

Provides the function implementation.

### `ClassName::`

```cpp
Component::DoSomething()
```

Identifies `DoSomething()` as a member of `Component`.

### `#include`

```cpp
#include "Component.h"
```

Makes the class declaration available to another source file.

### Object creation

```cpp
Component component;
```

Creates an object of the class.

---

# 30. Final Mental Model

The most useful way to remember the entire pattern is:

```text
                    C++ CLASS
                       │
          ┌────────────┴────────────┐
          │                         │
          ▼                         ▼
     Header (.h)              Source (.cpp)
          │                         │
          │                         │
          ▼                         ▼
   Declaration                Definition
          │                         │
          │                         │
          └──────────┬──────────────┘
                     │
                     ▼
                Compiled Class
                     │
                     ▼
              Object is created
                     │
                     ▼
              Public interface
                     │
                     ▼
              Other components
```

The core principle is:

> **The header defines the interface that other code can depend on, while the source file contains the implementation that fulfills that interface.**

This separation allows a C++ codebase to grow while keeping classes organized, encapsulated, maintainable, and easier to understand.
