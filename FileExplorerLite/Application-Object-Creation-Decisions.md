# Engineering Decisions: Application Object Creation

## Decision 1: Use `explicit` Constructor for Application Class

### Context

The `Application` class constructor receives the Win32 application instance handle (`HINSTANCE`).

Example:

```cpp
Application app(hInstance);
```

Constructor declaration:

```cpp
class Application
{
public:
    explicit Application(HINSTANCE hInstance);
};
```

---

## Decision

The `explicit` keyword is used to prevent unintended implicit conversions.

---

## Reason

In C++, a constructor with a single parameter can act as a conversion constructor.

Without `explicit`:

```cpp
class Application
{
public:
    Application(HINSTANCE hInstance);
};
```

The compiler allows implicit conversion:

```cpp
Application app = hInstance;
```

Here, the compiler automatically converts `HINSTANCE` into an `Application` object.

This behavior is not desirable because:

- Object creation should always be intentional.
- `Application` represents the complete application lifecycle.
- Accidental conversions can create unclear code.
- Hidden object creation can introduce unexpected behavior.

Using:

```cpp
explicit Application(HINSTANCE hInstance);
```

forces developers to explicitly create the object:

```cpp
Application app(hInstance);
```

This makes the code more readable and prevents unintended object creation.

---

## Engineering Principle

Use `explicit` for single-argument constructors when implicit conversion does not represent a meaningful relationship.

---

# Decision 2: Create Application Object on Stack Instead of Using `new`

## Context

The application object is created inside `WinMain`.

Example:

```cpp
int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int)
{
    Application app(hInstance);

    return app.Run();
}
```

---

## Decision

The `Application` object is created as a local stack object instead of dynamically allocating it using `new`.

---

## Reason

The lifetime of the `Application` object is exactly the lifetime of the `WinMain` function.

Object lifecycle:

```
WinMain starts
       |
       |
Create Application object
       |
       |
Run application message loop
       |
       |
Message loop exits
       |
       |
WinMain returns
       |
       |
Application destructor automatically called
```

Stack allocation provides:

- Automatic memory management.
- Automatic destructor execution.
- No manual cleanup required.
- Clear ownership of the object.

---

# Why Not Use `new`

Avoid:

```cpp
Application* app = new Application(hInstance);

app->Run();
```

because dynamic memory requires manual cleanup:

```cpp
delete app;
```

If cleanup is forgotten:

```
Memory allocated
       |
       |
Application exits
       |
       |
Memory remains allocated
       |
       |
Memory leak
```

For a single application lifecycle object, heap allocation provides no advantage.

The application object does not need to survive beyond `WinMain`, therefore dynamic allocation is unnecessary.

---

## Engineering Principle

Prefer stack allocation by default.

Use dynamic allocation (`new`) only when:

- Object lifetime must exceed the current scope.
- Runtime polymorphism requires heap allocation.
- Ownership is managed using smart pointers (`std::unique_ptr`, `std::shared_ptr`).
- Dynamic storage is actually required.

---

# Final Design Decision

The Win32 application uses:

```cpp
Application app(hInstance);
```

with:

```cpp
explicit Application(HINSTANCE hInstance);
```

because:

1. Application object creation should be explicit.
2. Implicit conversion is not meaningful for an application lifecycle object.
3. The object's lifetime matches the `WinMain` lifetime.
4. Stack allocation provides automatic cleanup.
5. Dynamic allocation adds unnecessary complexity.