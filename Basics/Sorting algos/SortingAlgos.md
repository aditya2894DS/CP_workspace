## Sorting Algorithms

**Sorting** is the process of arranging the elements of a collection in a specific **order** — usually ascending or descending (numerical or lexicographical).

Sorting is rarely the goal in itself; it's a **preprocessing step** that makes other operations fast:
- Binary search needs sorted data → O(log n) search.
- Duplicates become adjacent → easy to remove / count.
- Two-pointer, greedy, and sweep-line techniques usually need sorted input.
- Finding the median / k-th smallest / closest pair becomes simple.

---

### Key Terminology

| Term | Meaning |
|------|---------|
| **In-place** | Uses only **O(1)** (or O(log n) for recursion) extra memory — sorts within the original array. |
| **Stable** | Elements with **equal keys keep their original relative order**. |
| **Adaptive** | Runs faster when the input is already (nearly) sorted. |
| **Online** | Can sort data as it arrives, one element at a time (e.g. insertion sort). |
| **Comparison sort** | Decides order only by comparing two elements (`a < b`). |
| **Non-comparison sort** | Uses the structure of the keys (digits, ranges) instead of comparisons — counting, radix, bucket. |
| **Internal sort** | All data fits in RAM. |
| **External sort** | Data is too large for RAM; sorted in chunks on disk (usually a merge-sort variant). |
| **Inversion** | A pair `(i, j)` with `i < j` but `a[i] > a[j]`. A sorted array has 0 inversions; a reversed one has `n(n-1)/2`. |

Q. Why does stability matter?
Ans. When sorting by multiple keys. Example: sort students by name, then **stable**-sort by marks → students with equal marks stay in alphabetical order. With an unstable sort, that name order could get scrambled.

```
Input  (marks, name): (90, Bob) (85, Amy) (90, Alice)
Stable by marks     : (85, Amy) (90, Bob) (90, Alice)   ← Bob still before Alice
Unstable may give   : (85, Amy) (90, Alice) (90, Bob)
```

---

### Lower Bound for Comparison Sorts

**Any comparison-based sort needs Ω(n log n) comparisons in the worst case.**

Q. Why?
Ans. There are `n!` possible orderings of `n` elements. Each comparison has 2 outcomes, so a sequence of `k` comparisons can distinguish at most `2^k` orderings (a binary **decision tree** of height `k`). We need `2^k ≥ n!`, so

```
k ≥ log2(n!) ≈ n log2 n − 1.44 n   →   Ω(n log n)
```

So merge sort and heap sort are **asymptotically optimal** comparison sorts. To beat `n log n` you must avoid comparisons (counting / radix / bucket sort) and exploit constraints on the keys.

---

## Simple O(n²) Sorts

Good for small `n` (≲ 1000s), learning, and as building blocks (insertion sort is used inside hybrid sorts like `std::sort` and TimSort).

### 1. Bubble Sort

**Idea:** Repeatedly walk through the array, swapping adjacent elements that are out of order. After pass `i`, the largest `i+1` elements have "bubbled" to the end.

```
[5 1 4 2 8]
Pass 1: [1 4 2 5 8]   ← 8 is in place
Pass 2: [1 2 4 5 8]   ← 5 is in place
Pass 3: no swaps → stop early
```

```cpp
void bubbleSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {   // last i elements already in place
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;                    // already sorted → O(n) best case
    }
}
```

- Time: Best **O(n)** (with `swapped` flag), Average/Worst **O(n²)**
- Space: **O(1)** · Stable: **Yes** · In-place: **Yes** · Adaptive: **Yes**
- Number of swaps = number of **inversions**.

---

### 2. Selection Sort

**Idea:** For each position `i`, find the **minimum** in `a[i..n-1]` and swap it into position `i`.

```
[64 25 12 22 11]
i=0: min=11 → [11 25 12 22 64]
i=1: min=12 → [11 12 25 22 64]
i=2: min=22 → [11 12 22 25 64]
i=3: min=25 → done
```

```cpp
void selectionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[minIdx]) minIdx = j;
        swap(a[i], a[minIdx]);
    }
}
```

- Time: **O(n²)** in all cases (always scans the rest of the array)
- Space: **O(1)** · Stable: **No** (the long-distance swap can jump over equal elements) · In-place: **Yes** · Adaptive: **No**
- Makes **at most n−1 swaps** → useful when writes are expensive (e.g. flash memory).

---

### 3. Insertion Sort

**Idea:** Like sorting playing cards in your hand. Keep `a[0..i-1]` sorted; take `a[i]` (the "key") and shift larger elements right until the key's correct spot is found.

```
[5 2 4 6 1 3]
i=1 key=2: [2 5 4 6 1 3]
i=2 key=4: [2 4 5 6 1 3]
i=3 key=6: [2 4 5 6 1 3]
i=4 key=1: [1 2 4 5 6 3]
i=5 key=3: [1 2 3 4 5 6]
```

```cpp
void insertionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {   // '>' (not '>=') keeps it stable
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}
```

- Time: Best **O(n)** (already sorted), Average/Worst **O(n²)**; exactly **O(n + inversions)**
- Space: **O(1)** · Stable: **Yes** · In-place: **Yes** · Adaptive: **Yes** · Online: **Yes**
- **Fastest in practice for small arrays (n ≲ 16–32)** — this is why hybrid sorts switch to it for small subarrays.

---

## Efficient O(n log n) Sorts

### 4. Merge Sort (Divide & Conquer)

**Idea:**
1. **Divide** the array into two halves.
2. **Conquer:** recursively sort each half.
3. **Combine:** **merge** the two sorted halves into one sorted array (two pointers).

```
             [38 27 43 3 9 82 10]
            /                    \
     [38 27 43 3]           [9 82 10]
      /       \              /     \
  [38 27]   [43 3]        [9 82]   [10]
  /   \     /   \         /   \      |
[38] [27] [43]  [3]     [9]  [82]  [10]
  \   /     \   /         \   /      |
  [27 38]   [3 43]        [9 82]   [10]
      \       /              \     /
     [3 27 38 43]           [9 10 82]
            \                    /
         [3 9 10 27 38 43 82]
```

```cpp
void merge(vector<int>& a, int l, int m, int r) {
    vector<int> tmp;
    tmp.reserve(r - l + 1);
    int i = l, j = m + 1;
    while (i <= m && j <= r) {
        if (a[i] <= a[j]) tmp.push_back(a[i++]);   // '<=' keeps it stable
        else              tmp.push_back(a[j++]);
    }
    while (i <= m) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = 0; k < (int)tmp.size(); k++) a[l + k] = tmp[k];
}

void mergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;          // avoids overflow of (l + r)
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    merge(a, l, m, r);
}
// call: mergeSort(a, 0, a.size() - 1);
```

**Recurrence:** `T(n) = 2T(n/2) + O(n)` → **O(n log n)** (log n levels, O(n) merge work per level).

- Time: **O(n log n)** in all cases (guaranteed)
- Space: **O(n)** auxiliary + O(log n) recursion stack · Stable: **Yes** · In-place: **No**
- Preferred for **linked lists** (merge needs no extra array, no random access needed) and **external sorting**.
- **Counting inversions:** while merging, if `a[j] < a[i]` (right element smaller), then all remaining `m - i + 1` left elements form inversions with it → add `m - i + 1`.

---

### 5. Quick Sort (Divide & Conquer)

**Idea:**
1. Pick a **pivot**.
2. **Partition:** rearrange so elements `< pivot` go left and `> pivot` go right; pivot ends at its final position.
3. Recursively sort the left and right parts. (No combine step needed.)

**Lomuto partition** (simple, pivot = last element):

```cpp
int partition(vector<int>& a, int low, int high) {
    int pivot = a[high];
    int i = low - 1;                   // boundary of the "< pivot" region
    for (int j = low; j < high; j++) {
        if (a[j] < pivot) {
            i++;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[high]);           // place pivot in its final spot
    return i + 1;
}

void quickSort(vector<int>& a, int low, int high) {
    if (low >= high) return;
    int p = partition(a, low, high);
    quickSort(a, low, p - 1);
    quickSort(a, p + 1, high);
}
```

```
a = [10 80 30 90 40 50 70], pivot = 70
after partition: [10 30 40 50 70 90 80]
                              ^ pivot at index 4 (final position)
```

**Hoare partition** does ~3× fewer swaps than Lomuto and handles duplicates better; Lomuto is easier to write correctly.

**Choosing the pivot (important!):**
- First/last element → **O(n²)** on already-sorted or reverse-sorted input.
- **Random pivot** → expected O(n log n) on any input. Swap a random element to `high` before partitioning:
  ```cpp
  int r = low + rand() % (high - low + 1);
  swap(a[r], a[high]);
  ```
- **Median-of-three** (first, middle, last) → good in practice.
- Many duplicates → use **3-way partition** (Dutch National Flag: `< pivot | == pivot | > pivot`) to avoid O(n²).

| Case | When | Time |
|------|------|------|
| Best | Pivot always splits in half | O(n log n) |
| Average | Random input / random pivot | O(n log n) |
| Worst | Pivot always min/max (e.g. sorted input + last-element pivot) | **O(n²)** |

- Space: **O(log n)** recursion stack on average (O(n) worst; recurse on the smaller side first to guarantee O(log n))
- Stable: **No** · In-place: **Yes**
- Usually the **fastest in practice**: small constants, cache friendly, in-place.
- **Quickselect:** same partitioning but recurse into only one side → find the k-th smallest in **O(n) average** (`std::nth_element`).

---

### 6. Heap Sort

**Idea:**
1. Build a **max-heap** from the array (O(n)).
2. Repeatedly swap the root (maximum) with the last element of the heap, shrink the heap by 1, and **heapify** the root (O(log n)).

For index `i` (0-based): left child = `2i+1`, right child = `2i+2`, parent = `(i-1)/2`.

```cpp
void heapify(vector<int>& a, int n, int i) {
    int largest = i;
    int l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && a[l] > a[largest]) largest = l;
    if (r < n && a[r] > a[largest]) largest = r;
    if (largest != i) {
        swap(a[i], a[largest]);
        heapify(a, n, largest);        // sift down
    }
}

void heapSort(vector<int>& a) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--)   // build max-heap (from last non-leaf)
        heapify(a, n, i);
    for (int end = n - 1; end > 0; end--) {
        swap(a[0], a[end]);                // move current max to the end
        heapify(a, end, 0);                // restore heap on a[0..end-1]
    }
}
```

- Time: **O(n log n)** in all cases · Space: **O(1)** · Stable: **No** · In-place: **Yes**
- Guaranteed O(n log n) **and** O(1) space — but slower than quick sort in practice (poor cache locality).
- Used as the fallback in **introsort** (`std::sort`) when quick sort recursion gets too deep.

---

### 7. Shell Sort

**Idea:** Generalized insertion sort. Sort elements that are `gap` apart, then reduce the gap (e.g. `n/2, n/4, …, 1`). Far-apart elements move quickly early on, so the final gap-1 pass (plain insertion sort) has little work left.

```cpp
void shellSort(vector<int>& a) {
    int n = a.size();
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int key = a[i], j = i;
            while (j >= gap && a[j - gap] > key) {
                a[j] = a[j - gap];
                j -= gap;
            }
            a[j] = key;
        }
    }
}
```

- Time: depends on gap sequence — O(n²) worst with `n/2^k` gaps, ~O(n^1.5) or better with Knuth (`1, 4, 13, 40, …`) / Ciura gaps
- Space: **O(1)** · Stable: **No** · In-place: **Yes**

---

## Non-Comparison (Linear-Time) Sorts

These beat the `n log n` bound by using **properties of the keys**, so they only work under certain constraints.

### 8. Counting Sort

**Use when:** keys are integers in a **small range** `[0, k]` (e.g. `k ≤ 10^6`).

**Idea:** Count how many times each value occurs, convert counts into **prefix sums** (positions), then place each element at its position.

```cpp
vector<int> countingSort(const vector<int>& a, int k) {   // values in [0, k]
    vector<int> cnt(k + 1, 0), out(a.size());
    for (int x : a) cnt[x]++;
    for (int v = 1; v <= k; v++) cnt[v] += cnt[v - 1];     // cnt[v] = #elements <= v
    for (int i = (int)a.size() - 1; i >= 0; i--)            // go backwards → stable
        out[--cnt[a[i]]] = a[i];
    return out;
}
```

- Time: **O(n + k)** · Space: **O(n + k)** · Stable: **Yes** (with the backward pass)
- Negative numbers → shift by `-min` first.
- Bad when `k ≫ n` (e.g. values up to 10^9).

---

### 9. Radix Sort

**Use when:** sorting integers (or fixed-length strings) with `d` digits.

**Idea (LSD):** Sort by the **least significant digit** first, then the next digit, …, up to the most significant — each pass using a **stable** sort (counting sort on digits 0–9).

```
[170 45 75 90 802 24 2 66]
by 1s  : [170 90 802 2 24 45 75 66]
by 10s : [802 2 24 45 66 170 75 90]
by 100s: [2 24 45 66 75 90 170 802]
```

```cpp
void countByDigit(vector<int>& a, int exp) {
    vector<int> out(a.size()), cnt(10, 0);
    for (int x : a) cnt[(x / exp) % 10]++;
    for (int d = 1; d < 10; d++) cnt[d] += cnt[d - 1];
    for (int i = (int)a.size() - 1; i >= 0; i--)
        out[--cnt[(a[i] / exp) % 10]] = a[i];
    a = out;
}

void radixSort(vector<int>& a) {          // non-negative integers
    if (a.empty()) return;
    int mx = *max_element(a.begin(), a.end());
    for (long long exp = 1; mx / exp > 0; exp *= 10)
        countByDigit(a, (int)exp);
}
```

- Time: **O(d · (n + b))** where `b` = base (10 here) · Space: **O(n + b)** · Stable: **Yes**
- Stability of each digit pass is **essential** — otherwise earlier digit orderings are lost.

---

### 10. Bucket Sort

**Use when:** input is **uniformly distributed** over a range (classic example: floats in `[0, 1)`).

**Idea:** Distribute elements into `n` buckets by value, sort each bucket (insertion sort), then concatenate.

```cpp
void bucketSort(vector<float>& a) {       // values in [0, 1)
    int n = a.size();
    vector<vector<float>> buckets(n);
    for (float x : a) buckets[(int)(n * x)].push_back(x);
    for (auto& b : buckets) sort(b.begin(), b.end());
    int idx = 0;
    for (auto& b : buckets)
        for (float x : b) a[idx++] = x;
}
```

- Time: **O(n)** average (uniform data), **O(n²)** worst (everything lands in one bucket)
- Space: **O(n + buckets)** · Stable: depends on the per-bucket sort

---

### 11. Cyclic Sort (Interview / CP pattern)

**Use when:** array contains numbers in range **`1..n`** (or `0..n-1`), possibly with missing/duplicate values.

**Idea:** Value `v` belongs at index `v-1`. Keep swapping `a[i]` to its correct index until the right value sits at `i`.

```cpp
void cyclicSort(vector<int>& a) {         // values in 1..n
    int i = 0, n = a.size();
    while (i < n) {
        int correct = a[i] - 1;
        if (a[i] != a[correct]) swap(a[i], a[correct]);
        else i++;
    }
}
```

- Time: **O(n)** (each swap puts at least one element in place) · Space: **O(1)**
- After sorting, any index `i` with `a[i] != i+1` reveals a **missing** number (`i+1`) and/or **duplicate** (`a[i]`).
- Solves: Missing Number, Find All Duplicates, First Missing Positive, Set Mismatch.

---

## Comparison Table

| Algorithm | Best | Average | Worst | Space | Stable | In-place |
|-----------|------|---------|-------|-------|--------|----------|
| Bubble | O(n) | O(n²) | O(n²) | O(1) | ✅ | ✅ |
| Selection | O(n²) | O(n²) | O(n²) | O(1) | ❌ | ✅ |
| Insertion | O(n) | O(n²) | O(n²) | O(1) | ✅ | ✅ |
| Shell | O(n log n) | ~O(n^1.25–1.5) | O(n²) | O(1) | ❌ | ✅ |
| Merge | O(n log n) | O(n log n) | O(n log n) | O(n) | ✅ | ❌ |
| Quick | O(n log n) | O(n log n) | O(n²) | O(log n) | ❌ | ✅ |
| Heap | O(n log n) | O(n log n) | O(n log n) | O(1) | ❌ | ✅ |
| Counting | O(n + k) | O(n + k) | O(n + k) | O(n + k) | ✅ | ❌ |
| Radix | O(d(n + b)) | O(d(n + b)) | O(d(n + b)) | O(n + b) | ✅ | ❌ |
| Bucket | O(n + k) | O(n + k) | O(n²) | O(n + k) | ✅* | ❌ |
| Cyclic (1..n) | O(n) | O(n) | O(n) | O(1) | ❌ | ✅ |

\* if the per-bucket sort is stable.

---

### Which Sort Should I Use?

| Situation | Choice |
|-----------|--------|
| General purpose in C++ / CP | `std::sort` |
| Need equal elements to keep their order | `std::stable_sort` / merge sort |
| Small array (n ≲ 30) or nearly sorted | Insertion sort |
| Guaranteed O(n log n) with O(1) memory | Heap sort |
| Sorting a linked list | Merge sort |
| Integers in a small range | Counting sort |
| Large integers / fixed-length strings | Radix sort |
| Uniformly distributed floats | Bucket sort |
| Values are exactly 1..n | Cyclic sort |
| Only need the k-th element / top-k | `nth_element` / `partial_sort` / heap — not a full sort |
| Data doesn't fit in memory | External merge sort |
| Writes are very expensive | Selection sort (min swaps) |

---

### Real-World Hybrid Sorts

- **Introsort** (`std::sort` in C++): quick sort → switches to **heap sort** if recursion depth exceeds `2·log n` (prevents O(n²)) → **insertion sort** for small partitions. Guaranteed O(n log n), unstable.
- **TimSort** (Python `sorted`, Java for objects): merge sort + insertion sort that detects already-sorted "runs". O(n) on sorted data, O(n log n) worst, **stable**.
- **pdqsort** (Pattern-defeating quicksort; Rust, Go, Boost): improved introsort that's fast on common patterns (sorted, reversed, many duplicates).

---

### Sorting in C++ STL

```cpp
#include <algorithm>
#include <vector>
#include <functional>

vector<int> v = {5, 2, 8, 1, 9};

sort(v.begin(), v.end());                    // ascending, O(n log n), unstable
sort(v.begin(), v.end(), greater<int>());    // descending
sort(v.rbegin(), v.rend());                  // also descending

int arr[5] = {5, 2, 8, 1, 9};
sort(arr, arr + 5);                          // plain arrays: pointers as iterators

stable_sort(v.begin(), v.end());             // stable, O(n log n) (O(n log² n) if no extra memory)

partial_sort(v.begin(), v.begin() + 3, v.end());   // only first 3 smallest sorted, O(n log k)

nth_element(v.begin(), v.begin() + k, v.end());    // v[k] = k-th smallest; left ≤ v[k] ≤ right; O(n) avg

is_sorted(v.begin(), v.end());               // check if sorted, O(n)
```

**Custom comparators:**

```cpp
// Sort pairs: by second ascending, then by first descending
vector<pair<int,int>> p = {{1, 3}, {2, 1}, {5, 3}};
sort(p.begin(), p.end(), [](const pair<int,int>& a, const pair<int,int>& b) {
    if (a.second != b.second) return a.second < b.second;
    return a.first > b.first;
});

// Sort structs
struct Student { string name; int marks; };
sort(s.begin(), s.end(), [](const Student& a, const Student& b) {
    return a.marks > b.marks;               // highest marks first
});

// Sort strings by length, then lexicographically
sort(words.begin(), words.end(), [](const string& a, const string& b) {
    if (a.size() != b.size()) return a.size() < b.size();
    return a < b;
});
```

**Default ordering:** `pair` / `tuple` compare by first element, then second, …; `string` compares lexicographically.

⚠️ The comparator must be a **strict weak ordering**: use `<`, **never `<=`**. `comp(a, a)` must return `false`. Using `<=` is undefined behaviour and can crash `std::sort` or loop forever.

---

### Important Techniques / Patterns

1. **Sort + two pointers** – pair sum, 3Sum, closest pair, container with most water.
2. **Sort + binary search** – `lower_bound` / `upper_bound` after sorting.
3. **Sort + greedy** – activity selection (sort by end time), interval merging (sort by start), meeting rooms, minimum platforms.
4. **Sort by custom key** – largest number formed from array (`a+b > b+a`), sort by frequency.
5. **Coordinate compression** – sort + unique, then map each value to its index:
   ```cpp
   vector<int> c = a;
   sort(c.begin(), c.end());
   c.erase(unique(c.begin(), c.end()), c.end());
   for (int& x : a) x = lower_bound(c.begin(), c.end(), x) - c.begin();
   ```
6. **Sort indices instead of values** – keep original positions:
   ```cpp
   vector<int> idx(n);
   iota(idx.begin(), idx.end(), 0);
   sort(idx.begin(), idx.end(), [&](int i, int j) { return a[i] < a[j]; });
   ```
7. **Merge-sort modifications** – count inversions, count smaller elements to the right, reverse pairs.
8. **Partition ideas** – Dutch National Flag (sort 0s/1s/2s in one pass), move zeroes, segregate even/odd.
9. **Quickselect / heap** – k-th largest element, top-k frequent elements.

---

### Classic Problems (Practice List)

**Basic**
- Implement bubble / selection / insertion / merge / quick / heap sort from scratch
- Check if an array is sorted (see `Basics/Recursion/checkIfSortedRecursion.cpp`)
- Sort an array of 0s, 1s and 2s (Dutch National Flag) — LeetCode 75
- Merge two sorted arrays — LeetCode 88
- Move all zeroes to the end — LeetCode 283

**Intermediate**
- Count inversions in an array
- Merge intervals — LeetCode 56
- K-th largest element — LeetCode 215 (quickselect / heap)
- Sort a linked list — LeetCode 148 (merge sort)
- Largest number — LeetCode 179 (custom comparator)
- Sort characters by frequency — LeetCode 451
- Minimum number of swaps to sort an array (cycle decomposition)
- Find missing / duplicate numbers — cyclic sort (LeetCode 268, 442, 645)
- Maximum gap — LeetCode 164 (radix / bucket sort, O(n))

**Advanced**
- Count of smaller numbers after self — LeetCode 315 (merge sort)
- Reverse pairs — LeetCode 493 (merge sort)
- First missing positive — LeetCode 41 (cyclic sort, O(1) space)
- Wiggle sort II — LeetCode 324 (nth_element + 3-way partition)

---

### Common Mistakes / Pitfalls

1. **Using `<=` in a comparator** → undefined behaviour in `std::sort`. Always strict `<`.
2. **Quick sort with first/last pivot on sorted input** → O(n²) and possible stack overflow. Randomize the pivot.
3. **Quick sort with many duplicates** (Lomuto) → O(n²). Use 3-way partitioning.
4. **`mid = (l + r) / 2` overflow** for huge indices → use `l + (r - l) / 2`.
5. **Off-by-one in merge** – inclusive vs exclusive `r`; be consistent.
6. **Breaking stability** – using `<` instead of `<=` when merging, or iterating forward in counting sort's placement pass.
7. **Counting sort on a huge range** – `k = 10^9` means a 4 GB count array. Compress coordinates or use another sort.
8. **Radix sort with negatives** – handle by offsetting or sorting negatives separately.
9. **Expecting `std::sort` to be stable** – it isn't; use `stable_sort`.
10. **Copying large objects in comparators** – take parameters by `const&`.
11. **Sorting when you don't need to** – for a single min/max use O(n) scan; for k-th element use `nth_element`.

---

### Advantages & Disadvantages (Summary)

| Algorithm | Advantages | Disadvantages |
|-----------|------------|---------------|
| Bubble | Simple, stable, detects sorted input | Very slow, many swaps |
| Selection | Minimum swaps (≤ n−1), simple | Always O(n²), unstable |
| Insertion | Fast for small / nearly sorted data, stable, online | O(n²) on random data |
| Merge | Guaranteed O(n log n), stable, great for linked lists & external data | O(n) extra memory |
| Quick | Fastest in practice, in-place, cache friendly | O(n²) worst case, unstable |
| Heap | O(n log n) guaranteed with O(1) memory | Unstable, poor cache locality, slower in practice |
| Counting / Radix / Bucket | Linear time | Only for restricted key types/ranges, extra memory |

---

### Applications

- **Searching:** binary search requires sorted data.
- **Databases:** `ORDER BY`, index building, sort-merge joins (external merge sort).
- **Duplicate detection / uniqueness:** sort then compare neighbours.
- **Statistics:** median, percentiles, mode.
- **Computational geometry:** convex hull (sort by angle / x), sweep-line algorithms.
- **Graph algorithms:** Kruskal's MST sorts edges by weight.
- **Scheduling:** sort jobs by deadline / start / end time (greedy).
- **Data compression:** Burrows–Wheeler transform sorts string rotations.
- **UI / everyday:** sorting files, contacts, leaderboards, search results.
