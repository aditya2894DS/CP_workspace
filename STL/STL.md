# STL in C++: Summary
 
> Source: [Scaler Topics, "STL in C++"](https://www.scaler.com/topics/stl-in-cpp/)
 
## Overview
 
The **Standard Template Library (STL)** is a collection of C++ template classes and functions for generic programming. It provides ready-made data structures and algorithms, such as arrays, vectors, and queues, so you don't have to write them yourself.
 
## The Four Components
 
1. **Containers**: hold collections of objects
2. **Iterators**: move through the elements of containers
3. **Algorithms**: functions that work on ranges of elements
4. **Function objects (functors)**: listed by the article but not explained
---
 
## 1. Containers
 
Containers are class templates that store other objects as elements. They manage their own memory and give access to elements through member functions or iterators. When choosing a container, consider two things: **what it can do** and **how fast its operations are**.
 
### a. Sequence Containers
Elements are accessed by position and keep the order they were inserted in. They are built on arrays or linked lists.
 
| Container | Key traits |
|---|---|
| `array` | Fixed size, contiguous memory |
| `vector` | Dynamic array; fast insert/erase at the end |
| `deque` | Double-ended queue; insert/erase at both ends; dynamic size |
| `list` | Doubly linked list; insert/erase anywhere; non-contiguous memory |
| `forward_list` | Singly linked list (C++11); uses less memory than `list` but only goes forward |
 
### b. Associative Containers (ordered)
Elements are sorted and looked up by **key**. They are built on balanced binary trees, so operations take **O(log n)**.
 
| Container | Key traits |
|---|---|
| `set` | Unique keys, sorted ascending by default |
| `map` | Unique key → value pairs, sorted by key |
| `multiset` | Like `set`, but allows duplicates |
| `multimap` | Like `map`, but allows duplicate keys |
 
### c. Unordered Associative Containers
Unsorted versions of the above. They are built on **hash tables**, so operations take **O(1) on average**.
 
- `unordered_set`: unique elements
- `unordered_map`: unique key → value pairs
- `unordered_multiset`: duplicates allowed
- `unordered_multimap`: duplicate keys allowed
### d. Container Adapters
These wrap another container and expose a restricted interface. You work with elements only through the adapter's own methods.
 
| Adapter | Behavior | Default underlying container |
|---|---|---|
| `stack` | LIFO; all operations happen at the top | `deque` |
| `queue` | FIFO; insert at the back, remove from the front | `deque` |
| `priority_queue` | Largest element on top (max-heap) by default | `vector` |
 
---
 
## 2. Iterators
 
An iterator is a **pointer-like object** that refers to an element in a container. You use iterators to traverse and modify container data, and they connect algorithms to containers. The article compares an iterator to a text cursor you can place anywhere.
 
- `begin()` returns an iterator to the **first** element.
- `end()` returns an iterator **one past the last** element.
### Iterator Categories (weakest to strongest)
 
| Category | Capabilities |
|---|---|
| **Input** | Read-only, single pass, forward (`++`), equality checks |
| **Output** | Write-only, forward |
| **Forward** | Read + write, forward only, equality checks |
| **Bidirectional** | Everything Forward can do, plus backward (`--`) |
| **Random Access** | Everything Bidirectional can do, plus jumps (`it + n`), indexing (`it[n]`), and full `<`, `>`, `<=`, `>=` comparisons |
 
---
 
## 3. Algorithms
 
Algorithms are standalone template functions, not container member functions. They operate on ranges defined by iterators. There are roughly 60 of them, available through `#include <algorithm>`, and they work across different container types.
 
| Type | What it does | Examples |
|---|---|---|
| **Non-modifying** | Reads without changing content or order | `find`, `search`, `count` |
| **Modifying** | Changes values or order | `copy`, `swap`, `fill` |
| **Sorting** | Sorts ranges | `sort`, `stable_sort` (keeps the relative order of equal elements), `partial_sort` |
| **Set (sorted-range)** | Works on sorted ranges; doesn't require set containers | `merge`, `includes`, `set_union` |
| **Relational** | Compares ranges | `equal`, `lexicographical_compare` |
 
---
 
## Quick Complexity Reference
 
| Container family | Typical lookup/insert/erase |
|---|---|
| Associative (`set`, `map`, …) | O(log n) |
| Unordered associative (`unordered_*`) | O(1) average, O(n) worst case |
 
## Key Takeaways
 
- STL gives you tested, generic data structures and algorithms out of the box.
- **Containers** store data: sequence, associative, unordered associative, and adapters.
- **Iterators** act like smart pointers that connect containers and algorithms.
- **Algorithms** process ranges: non-modifying, modifying, sorting, set, and relational.
- Pick a container based on the operations you need most and how fast each one is.
---
 
*Notes on the source:* The article names functors as a component but doesn't explain them. Its code example blocks were empty, so this summary has no code samples. The O(n) worst case for unordered containers and the description of relational algorithms as "comparing ranges" are clarifications added here; the article doesn't say them.
 