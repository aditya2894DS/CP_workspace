## Classes and Structs in C++

A **struct** or **class** is a **user-defined data type**. It groups related data (**data members**) and the functions that work on that data (**member functions**) into one unit.

You need them to build any non-trivial data structure. A linked-list node, a tree node, a graph edge and a point `(x, y)` are each a struct or class.

```cpp
struct Point {
    int x;
    int y;
};

Point p;        // p is an object (instance) of type Point
p.x = 3;
p.y = 4;
```

- **Class / struct** = the blueprint (no memory is used just by defining it).
- **Object** = an actual instance created from the blueprint (this is what uses memory).

---

### struct vs class

In C++, `struct` and `class` are **almost identical**. Both can have constructors, member functions, inheritance, operator overloading and so on. The **only** differences are the defaults:

| Feature                      | `struct`   | `class`     |
|------------------------------|------------|-------------|
| Default member access        | `public`   | `private`   |
| Default inheritance          | `public`   | `private`   |

```cpp
struct A { int x; };   // x is public  → A a; a.x = 5;  ✅
class  B { int x; };   // x is private → B b; b.x = 5;  ❌ compile error
```

**Convention:**
- Use `struct` for **plain data holders** (nodes, points, edges, pairs of values), where everything is public. This is what you'll use most in CP.
- Use `class` when you want **encapsulation**, meaning hidden internal state that is only changed through methods (e.g. a `Stack` class that hides its array).

> Note: in **C**, a struct can only hold data (no functions, no access specifiers), and you must write `struct Point p;`. In C++ you can just write `Point p;`.

---

### Access Specifiers

| Specifier   | Accessible from                                  |
|-------------|--------------------------------------------------|
| `public`    | Anywhere                                         |
| `private`   | Only inside the class (and `friend`s)            |
| `protected` | Inside the class and its derived classes         |

```cpp
class BankAccount {
private:
    double balance = 0;          // hidden — can't be modified directly from outside

public:
    void deposit(double amt) {
        if (amt > 0) balance += amt;   // controlled modification
    }
    double getBalance() const { return balance; }
};
```

This is **encapsulation**: data is protected and only changed through a controlled interface.

---

### Member Functions

Functions declared inside the class. They can directly access all members of the object they are called on.

```cpp
struct Rectangle {
    int w, h;

    int area() const {           // const → this function does NOT modify the object
        return w * h;
    }
    void scale(int k) {
        w *= k;
        h *= k;
    }
};

Rectangle r{2, 3};
r.area();    // 6
r.scale(2);  // now 4 x 6
```

Defining a member function outside the class:

```cpp
struct Rectangle {
    int w, h;
    int area() const;            // declaration only
};

int Rectangle::area() const {    // :: is the scope resolution operator
    return w * h;
}
```

---

### Constructors

A **constructor** is a special function that runs automatically when an object is created. It has the **same name as the class** and **no return type**.

```cpp
struct Point {
    int x, y;

    Point() : x(0), y(0) {}                 // default constructor
    Point(int x, int y) : x(x), y(y) {}     // parameterized constructor
};

Point a;          // calls Point()       → (0, 0)
Point b(3, 4);    // calls Point(int,int) → (3, 4)
Point c{5, 6};    // brace initialization → (5, 6)
```

#### Member Initializer List

The `: x(x), y(y)` syntax is the **member initializer list**. Prefer it over assigning inside the body:

```cpp
Point(int a, int b) : x(a), y(b) {}   // ✅ initializes directly
Point(int a, int b) { x = a; y = b; } // works, but members are first default-constructed, then assigned
```

It is **required** for `const` members, reference members, and members with no default constructor.

#### Aggregate Initialization

If a struct has **no user-defined constructors** (and all members are public), you can initialize it directly with braces:

```cpp
struct Edge { int u, v, w; };
Edge e = {1, 2, 5};   // u=1, v=2, w=5
Edge f{3, 4, 10};
```

#### Default Member Values

```cpp
struct Node {
    int data = 0;
    Node* next = nullptr;
};
```

---

### Destructor

Runs automatically when an object is destroyed (goes out of scope or is `delete`d). Its name is `~ClassName()` and it takes no arguments and returns nothing. It is used to free resources (heap memory, files, etc.).

```cpp
class DynamicArray {
    int* data;
    int size;
public:
    DynamicArray(int n) : data(new int[n]), size(n) {}
    ~DynamicArray() { delete[] data; }    // free heap memory automatically
};

{
    DynamicArray arr(100);
}   // arr goes out of scope → destructor runs → memory freed
```

This pattern, where a constructor acquires a resource and the destructor releases it, is called **RAII** (Resource Acquisition Is Initialization). `std::vector`, `std::string` and smart pointers all work this way.

---

### The `this` Pointer

Inside a member function, `this` is a pointer to the object the function was called on. It is useful when parameter names shadow member names, or to return the object itself.

```cpp
struct Point {
    int x, y;
    void set(int x, int y) {
        this->x = x;      // member x = parameter x
        this->y = y;
    }
};
```

---

### Objects on the Stack vs the Heap

```cpp
Point p(1, 2);              // stack: freed automatically at end of scope
p.x;                        // access with .

Point* q = new Point(1, 2); // heap: lives until you delete it
q->x;                       // access with -> (same as (*q).x)
delete q;                   // must free manually
```

| Operator | Used with      | Example  |
|----------|----------------|----------|
| `.`      | object         | `p.x`    |
| `->`     | pointer to obj | `q->x`   |

Linked lists and trees use heap allocation (`new`), because nodes are created and removed at runtime and must outlive the function that created them. See [Linked Lists](../LinkedLists/LinkedLists.md).

---

### Structs as Building Blocks for Data Structures

#### Linked List Node

```cpp
struct Node {
    int data;
    Node* next;

    Node(int val) : data(val), next(nullptr) {}
};

Node* head = new Node(10);
head->next = new Node(20);
head->next->next = new Node(30);
// 10 -> 20 -> 30 -> nullptr
```

> A struct **cannot contain an object of its own type** (that would need infinite size), but it **can contain a pointer** to its own type, since a pointer always has a fixed size (8 bytes on 64-bit).
>
> ```cpp
> struct Bad  { int data; Bad next;  };  // ❌ incomplete type
> struct Good { int data; Good* next; }; // ✅
> ```

#### Doubly Linked List Node

```cpp
struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int v) : data(v), prev(nullptr), next(nullptr) {}
};
```

#### Binary Tree Node

```cpp
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};
```

#### Graph Edge

```cpp
struct Edge {
    int u, v, w;   // from, to, weight
};
vector<Edge> edges;
edges.push_back({0, 1, 4});
```

---

### Operator Overloading

You can define how operators behave for your type. This is very common in CP for **sorting** and for **priority queues**.

```cpp
struct Edge {
    int u, v, w;

    bool operator<(const Edge& other) const {
        return w < other.w;      // compare by weight
    }
};

vector<Edge> edges = {{0,1,5}, {1,2,2}, {0,2,9}};
sort(edges.begin(), edges.end());   // uses operator< → sorted by weight: 2, 5, 9
```

Equality and printing:

```cpp
struct Point {
    int x, y;
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
    Point operator+(const Point& o) const { return {x + o.x, y + o.y}; }
};

ostream& operator<<(ostream& os, const Point& p) {
    return os << "(" << p.x << ", " << p.y << ")";
}

Point a{1, 2}, b{3, 4};
cout << a + b;   // (4, 6)
```

#### Custom Comparator (alternative to `operator<`)

```cpp
struct Student { string name; int marks; };

sort(v.begin(), v.end(), [](const Student& a, const Student& b) {
    if (a.marks != b.marks) return a.marks > b.marks; // higher marks first
    return a.name < b.name;                           // tie → alphabetical
});
```

#### Priority Queue with a Struct

`priority_queue` is a **max-heap** using `operator<` by default. For a **min-heap** by weight (e.g. Dijkstra), flip the comparison:

```cpp
struct State {
    int node, dist;
    bool operator<(const State& o) const {
        return dist > o.dist;    // reversed → smallest dist on top
    }
};

priority_queue<State> pq;
pq.push({0, 0});
```

---

### Passing Objects to Functions

| Method                     | Copy made? | Can modify original? | Use when |
|----------------------------|------------|----------------------|----------|
| `void f(Point p)`          | Yes        | No                   | Small objects, need a local copy |
| `void f(Point& p)`         | No         | Yes                  | Need to modify the caller's object |
| `void f(const Point& p)`   | No         | No                   | **Default for read-only** large objects |
| `void f(Point* p)`         | No         | Yes                  | May be `nullptr`, or working with nodes |

Passing a large struct (or a `vector` inside a struct) **by value** copies everything. That costs O(size) per call and can cause TLE in recursion. Prefer `const&`.

---

### Memory Layout, `sizeof` and Padding

An object's data members are stored **contiguously**, in declaration order. Member functions do **not** take space in each object (the code exists once and is shared).

The compiler may insert **padding** so each member is **aligned** to its size, which makes memory access faster:

```cpp
struct A {
    char c;   // 1 byte
              // 3 bytes padding
    int  i;   // 4 bytes
    char d;   // 1 byte
              // 3 bytes padding (so arrays of A stay aligned)
};            // sizeof(A) = 12, not 6

struct B {
    int  i;   // 4 bytes
    char c;   // 1 byte
    char d;   // 1 byte
              // 2 bytes padding
};            // sizeof(B) = 8
```

**Tip:** ordering members from largest to smallest reduces padding.

An empty struct has `sizeof == 1`, so that distinct objects have distinct addresses.

---

### Static Members

A `static` data member is **shared by all objects** of the class; there is only one copy.

```cpp
struct Counter {
    static int count;        // shared
    Counter() { count++; }
};
int Counter::count = 0;      // definition outside the class (pre-C++17)

Counter a, b, c;
cout << Counter::count;      // 3
```

A `static` member function has no `this` pointer and can only access static members.

---

### Inheritance (brief)

A class can **inherit** members from another class and extend or override them.

```cpp
struct Shape {
    virtual double area() const { return 0; }   // virtual → can be overridden
    virtual ~Shape() {}                          // virtual destructor for base classes
};

struct Circle : Shape {
    double r;
    Circle(double r) : r(r) {}
    double area() const override { return 3.14159 * r * r; }
};

Shape* s = new Circle(2);
s->area();   // 12.566… → calls Circle::area (runtime polymorphism)
delete s;
```

The four OOP pillars are **Encapsulation**, **Abstraction**, **Inheritance** and **Polymorphism**. They matter less in CP but come up often in interviews.

---

### `struct` vs `std::pair` / `std::tuple`

```cpp
pair<int,int> p = {1, 2};          p.first, p.second
tuple<int,int,int> t = {1, 2, 3};  get<0>(t)
struct Edge { int u, v, w; };      e.u, e.v, e.w     // ✅ readable names
```

- `pair` / `tuple` are quick to write and already support `<`, `==` and sorting (lexicographic).
- A `struct` is **more readable** once you have 3+ fields or the fields have meaning. `e.w` is clearer than `get<2>(t)`.

---

### Quick Summary

- `struct` and `class` are the same except for default access (`public` vs `private`).
- Use `struct` for data holders (nodes, edges, points) and `class` for encapsulated types.
- Constructors initialize objects; prefer member initializer lists.
- The destructor frees resources; RAII manages memory automatically.
- Use `.` on objects and `->` on pointers.
- A struct can hold a **pointer** to its own type, which is how linked lists and trees are built.
- Overload `operator<` (or pass a comparator) to `sort` objects and use them in `priority_queue`.
- Pass large objects by `const&` to avoid copies.
- `sizeof` may be larger than the sum of the members because of **padding**.
