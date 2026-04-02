# dllist

A heterogeneous doubly linked list implemented in C++17 — no frameworks, no dependencies, no STL containers.

Designed as an educational exercise to demonstrate templates, polymorphism, `dynamic_cast`, and proper memory management in modern C++.

---

## Why dllist?

Most doubly linked list implementations are homogeneous — every node holds the same type.

`dllist` uses a polymorphic base class (`Object`) and a templated derived class (`Node<T>`) to allow a single list to hold nodes of **different types simultaneously** — integers, floats, strings, structs, or any type that implements `operator<<` and `operator==`.

---

## Features

- Heterogeneous nodes — mix any types in the same list
- Template-based node insertion and search
- Bidirectional traversal (forward and backward)
- Insert before or after any node
- Delete any node by pointer
- Safe memory cleanup via destructor
- Works with any type that implements `operator<<` and `operator==`
- No external dependencies — pure C++17

---

## Build

```bash
g++ -std=c++17 -o dllist main.cpp
./dllist
```

---

## Usage

```cpp
#include "dllist.h"

dlList myList;

// Append values of any type
myList.listAppend<int>(42);
myList.listAppend<std::string>("hello");
myList.listAppend<float>(3.14f);

// Print forward or backward
myList.listPrint(forward);
myList.listPrint(backward);

// Search by value and type
Object *node = myList.searchNodeInList<int>(42);

// Insert relative to a node
myList.insertAfterNode<int>(node, 100);
myList.insertBeforeNode<int>(node, 99);

// Delete a node
myList.deleteNode(node);
```

---

## Methods

| Method | Description |
|--------|-------------|
| `listAppend<T>(value)` | Append a node of type T to the end of the list |
| `listPrint(direction)` | Print all nodes forward or backward |
| `searchNodeInList<T>(value)` | Search for a node by type and value |
| `insertAfterNode<T>(node, value)` | Insert a new node after the given node |
| `insertBeforeNode<T>(node, value)` | Insert a new node before the given node |
| `deleteNode(node)` | Remove and delete a node from the list |

---

## Custom Types

Any struct or class works as long as it implements `operator<<` and `operator==`:

```cpp
typedef struct {
    int x;
    float y;
    char z;
} myStruct;

std::ostream &operator<<(std::ostream &os, const myStruct &s) {
    os << s.x << " " << s.y << " " << s.z;
    return os;
}

bool operator==(const myStruct &a, const myStruct &b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}
```

---

## Notes

- `searchNodeInList<T>` uses `dynamic_cast` to match nodes by type. Searching for `int` in a mixed list will only return `int` nodes, skipping others.
- This project is intended for **educational purposes**. It is not a production-ready data structure library.

---

## License

Please read LICENSE.md.

---

## Support

If dllist saved you time, consider buying me a coffee ☕

[!["Buy Me A Coffee"](https://www.buymeacoffee.com/assets/img/custom_images/orange_img.png)](https://www.buymeacoffee.com/AlexRosito67)

---

*Created by Alex Rosito — Valley Glen, Los Angeles, California*
