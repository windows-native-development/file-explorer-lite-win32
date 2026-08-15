# Win32 Menu Submenus

## 1. Problem

A Win32 menu can contain different types of items.

A normal menu item contains text and a command ID:

```cpp
AppendMenu(
    hFileMenu,
    MF_STRING,
    IDM_FILE_EXIT,
    L"Exit"
);
```

This creates:

```text
File
└── Exit
```

However, the `File` item itself needs to be added to the **main menu bar**.

The desired structure is:

```text
Main Menu Bar
└── File
     └── Exit
```

Therefore, we need to add the `File` submenu to the main menu.

---

## 2. Menu Hierarchy

Our menu consists of three levels:

```text
Main Menu Bar
    |
    └── File
          |
          └── Exit
```

In Win32:

```text
hMenu
  |
  └── hFileMenu
          |
          └── IDM_FILE_EXIT
```

Where:

* `hMenu` represents the main menu bar.
* `hFileMenu` represents the File submenu.
* `IDM_FILE_EXIT` identifies the Exit command.

---

## 3. Creating the Main Menu

First, create the main menu bar:

```cpp
HMENU hMenu = CreateMenu();
```

This creates an empty menu bar.

```text
Main Menu Bar
┌──────────────────────────┐
│                          │
└──────────────────────────┘
```

---

## 4. Creating the File Submenu

Create the File submenu:

```cpp
HMENU hFileMenu = CreatePopupMenu();
```

This creates a separate popup menu that will become the File submenu.

```text
File Submenu
┌──────────────────────────┐
│                          │
└──────────────────────────┘
```

---

## 5. Adding Exit to the File Submenu

Add the Exit item:

```cpp
AppendMenu(
    hFileMenu,
    MF_STRING,
    IDM_FILE_EXIT,
    L"Exit"
);
```

The result is:

```text
File Submenu
┌──────────────────────────┐
│ Exit                     │
└──────────────────────────┘
```

---

# 6. Adding the File Submenu to the Main Menu

Now we need to attach `hFileMenu` to `hMenu`.

Use:

```cpp
AppendMenu(
    hMenu,
    MF_POPUP,
    (UINT_PTR)hFileMenu,
    L"File"
);
```

This creates:

```text
Main Menu Bar
┌──────┐
│ File │
└──────┘
    |
    v
┌──────────────┐
│ Exit         │
└──────────────┘
```

---

## 7. Understanding the `AppendMenu()` Call

The complete call is:

```cpp
AppendMenu(
    hMenu,
    MF_POPUP,
    (UINT_PTR)hFileMenu,
    L"File"
);
```

Each parameter has a specific purpose.

---

## 8. First Parameter — `hMenu`

```cpp
hMenu
```

This tells Windows:

> Add the new menu item to the main menu bar.

Previously, we used:

```cpp
AppendMenu(hFileMenu, ...);
```

because we wanted to add `Exit` to the File submenu.

Now we use:

```cpp
AppendMenu(hMenu, ...);
```

because we want to add `File` to the main menu bar.

---

## 9. Second Parameter — `MF_POPUP`

```cpp
MF_POPUP
```

This tells Windows:

> The item being added is a submenu, not a normal command item.

Compare the two cases.

### Normal menu item

```cpp
AppendMenu(
    hFileMenu,
    MF_STRING,
    IDM_FILE_EXIT,
    L"Exit"
);
```

`Exit` is a command.

```text
Exit
 ↓
Command ID
 ↓
IDM_FILE_EXIT
```

### Submenu

```cpp
AppendMenu(
    hMenu,
    MF_POPUP,
    (UINT_PTR)hFileMenu,
    L"File"
);
```

`File` is a submenu.

```text
File
 ↓
Submenu
 ↓
hFileMenu
```

---

## 10. Why `MF_POPUP`?

`MF_POPUP` changes how Windows interprets the third parameter.

With:

```cpp
MF_STRING
```

the third parameter represents a command ID:

```text
Third parameter
      ↓
IDM_FILE_EXIT
      ↓
Command ID
```

With:

```cpp
MF_POPUP
```

the third parameter represents the handle of a submenu:

```text
Third parameter
      ↓
hFileMenu
      ↓
Submenu handle
```

Therefore:

```text
MF_STRING
    ↓
Command

MF_POPUP
    ↓
Submenu
```

---

# 11. Understanding `(UINT_PTR)hFileMenu`

The third parameter is:

```cpp
(UINT_PTR)hFileMenu
```

This is a type conversion.

`hFileMenu` has type:

```cpp
HMENU
```

When `MF_POPUP` is used, Win32 expects the submenu handle to be passed through the menu-item identifier parameter.

Therefore, we convert the handle to:

```cpp
UINT_PTR
```

Conceptually:

```text
hFileMenu
    ↓
HMENU
    ↓
(UINT_PTR)
    ↓
value passed to AppendMenu()
```

---

## 12. What is `UINT_PTR`?

`UINT_PTR` is a Windows-defined integer type that is large enough to hold a pointer value.

It is designed to safely represent pointer-sized values.

This is important because:

```cpp
HMENU
```

is a Windows handle type, and handles are represented in a pointer-sized manner.

Therefore:

```cpp
(UINT_PTR)hFileMenu
```

allows the submenu handle to be passed through the parameter expected by `AppendMenu()`.

---

# 13. Why Doesn't `MF_STRING` Use `hFileMenu`?

Because the meaning of the third parameter depends on the flags.

### With `MF_STRING`

```cpp
AppendMenu(
    hFileMenu,
    MF_STRING,
    IDM_FILE_EXIT,
    L"Exit"
);
```

The third parameter means:

```text
Command ID
```

### With `MF_POPUP`

```cpp
AppendMenu(
    hMenu,
    MF_POPUP,
    (UINT_PTR)hFileMenu,
    L"File"
);
```

The third parameter means:

```text
Submenu handle
```

Therefore:

```text
MF_STRING → command identifier

MF_POPUP  → submenu handle
```

---

# 14. Complete Menu Creation Code

The complete `CreateMainMenu()` function is now:

```cpp
HMENU Menu::CreateMainMenu()
{
    HMENU hMenu = CreateMenu();

    HMENU hFileMenu = CreatePopupMenu();

    AppendMenu(
        hFileMenu,
        MF_STRING,
        IDM_FILE_EXIT,
        L"Exit"
    );

    AppendMenu(
        hMenu,
        MF_POPUP,
        (UINT_PTR)hFileMenu,
        L"File"
    );

    return hMenu;
}
```

---

# 15. Complete Menu Construction Flow

The entire process is:

```text
CreateMenu()
     |
     v
Main Menu Bar
     |
     |
CreatePopupMenu()
     |
     v
File Submenu
     |
     |
AppendMenu(MF_STRING)
     |
     v
Exit Command
     |
     |
AppendMenu(MF_POPUP)
     |
     v
File attached to Main Menu
```

Final structure:

```text
Main Menu Bar
┌───────────────────────────────┐
│ File                          │
└───────────────────────────────┘
    |
    v
┌───────────────────────────────┐
│ Exit                          │
└───────────────────────────────┘
```

---

# 16. Difference Between the Two `AppendMenu()` Calls

### Adding Exit

```cpp
AppendMenu(
    hFileMenu,
    MF_STRING,
    IDM_FILE_EXIT,
    L"Exit"
);
```

Purpose:

> Add a normal command item to the File submenu.

Structure:

```text
File
└── Exit
```

### Adding File

```cpp
AppendMenu(
    hMenu,
    MF_POPUP,
    (UINT_PTR)hFileMenu,
    L"File"
);
```

Purpose:

> Add the File submenu to the main menu bar.

Structure:

```text
Main Menu
└── File
```

Together:

```text
Main Menu
└── File
     └── Exit
```

---

# 17. Important Concept

A Win32 menu is hierarchical.

A menu item can represent:

1. A command
2. A submenu

For our project:

```text
File
 ↓
Submenu
 ↓
hFileMenu
```

and:

```text
Exit
 ↓
Command
 ↓
IDM_FILE_EXIT
```

This distinction is represented by:

```cpp
MF_POPUP
```

versus:

```cpp
MF_STRING
```

---

# 18. Key Takeaways

```cpp
CreateMenu();
```

Creates the main menu bar.

```cpp
CreatePopupMenu();
```

Creates a submenu.

```cpp
AppendMenu(..., MF_STRING, ...);
```

Adds a normal command item.

```cpp
AppendMenu(..., MF_POPUP, ...);
```

Adds a submenu.

```cpp
(UINT_PTR)hFileMenu
```

Passes the File submenu handle through the parameter used by `AppendMenu()` for popup menus.

The final hierarchy is:

```text
Main Menu
    |
    └── File
          |
          └── Exit
```
