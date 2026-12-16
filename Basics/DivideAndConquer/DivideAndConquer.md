# Divide and Conquer

**Divide and conquer** (D&C) solves a problem by splitting it into smaller **independent** versions of itself, solving each one recursively, and combining their answers.

Think of counting a huge pile of votes: split the pile among helpers, each of them splits their share again, and at the end you only add up the totals.

---

## 1. The three steps: divide, conquer, combine

| Step | What it does | In merge sort |
|---|---|---|
| **Divide** | Split the problem into smaller parts | Find the middle |
| **Conquer** | Solve each part recursively; solve tiny parts directly | Sort each half |
| **Combine** | Build the full answer from the partial answers | Merge the two sorted halves |

```cpp
Result solve(int lo, int hi) {            // works on a[lo..hi]
    if (lo == hi) return baseCase(lo);    // smallest problem
    int mid = lo + (hi - lo) / 2;         // divide
    Result left  = solve(lo, mid);        // conquer
    Result right = solve(mid + 1, hi);
    return combine(left, right);          // combine
}
```

The real work is not always in the same step:

| Algorithm | Divide | Combine |
|---|---|---|
| Merge sort | Trivial (middle) | **Merge, O(n)** |
| Quick sort | **Partition, O(n)** | Nothing |
| Binary search | Compare with the middle | Nothing |

### Questions to answer before writing code
1. **How do I split?** Usually in half by index, sometimes around a pivot value.
2. **What is the base case?** Usually one element. Can the range be empty?
3. **What must each half return** so that the halves can be combined?
4. **What about answers that cross the middle?** This is usually the hard part.
5. **What does combining cost?** It decides the total complexity (section 3).

---

## 2. The recursion tree

Merge sort on `[5 2 4 1]`:

```
               [5 2 4 1]
              /         \
          [5 2]         [4 1]        divide
          /   \         /   \
        [5]   [2]     [4]   [1]      base cases
          \   /         \   /
          [2 5]         [1 4]        combine
              \         /
               [1 2 4 5]
```

Halving `n` until it reaches 1 takes `log2 n` levels. Each level merges `n` elements in total, so the cost is `n` per level × `log n` levels = **O(n log n)**.

Only one path of the tree is on the call stack at a time, so the stack depth is **O(log n)**, not O(n).

---

## 3. Finding the time complexity

Write the running time as a recurrence:

```
T(n) = a · T(n/b) + f(n)

a    = number of recursive calls
n/b  = size of each part
f(n) = cost of divide + combine
```

### Master theorem (simplified)

When `f(n) = O(n^d)`, compare `d` with `log_b(a)`:

| Case | Result | Where the work is |
|---|---|---|
| `d < log_b(a)` | O(n^(log_b a)) | In the leaves |
| `d = log_b(a)` | O(n^d · log n) | Spread evenly over the levels |
| `d > log_b(a)` | O(n^d) | At the root |

### Common recurrences

| Recurrence | Time | Example |
|---|---|---|
| `T(n) = T(n/2) + O(1)` | O(log n) | Binary search, fast power |
| `T(n) = T(n/2) + O(n)` | O(n) | Quickselect with even splits |
| `T(n) = 2T(n/2) + O(1)` | O(n) | Max of an array, max subarray |
| `T(n) = 2T(n/2) + O(n)` | O(n log n) | Merge sort, closest pair |
| `T(n) = 3T(n/2) + O(n)` | O(n^1.585) | Karatsuba multiplication |
| `T(n) = 7T(n/2) + O(n²)` | O(n^2.807) | Strassen matrix multiplication |
| `T(n) = T(n-1) + O(n)` | O(n²) | Quick sort, worst case |

The last row doesn't divide `n`, so the master theorem doesn't apply. Add it up directly: `n + (n-1) + … + 1 = O(n²)`.

**Two lessons from the table:**
- **Fewer recursive calls matter.** Going from 4 to 3 half-size calls takes multiplication from O(n²) to O(n^1.585).
- **Balance matters.** Uneven splits turn quick sort from O(n log n) into O(n²).

---

## 4. Classic patterns

### 4.1 Discard half (binary search)

Only one recursive call, and nothing to combine.

```cpp
int binarySearch(const vector<int>& a, int lo, int hi, int target) {
    if (lo > hi) return -1;                           // empty range: not found
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == target) return mid;
    if (a[mid] < target) return binarySearch(a, mid + 1, hi, target);
    return binarySearch(a, lo, mid - 1, target);
}
```

**Time:** O(log n).

### 4.2 Reuse the half (fast power)

`x^n = (x^(n/2))²`, times one extra `x` if `n` is odd. Compute the half **once** and store it.

```cpp
long long power(long long x, long long n, long long mod) {   // n >= 0
    if (n == 0) return 1 % mod;
    long long half = power(x, n / 2, mod);
    long long result = half * half % mod;
    if (n % 2 == 1) result = result * (x % mod) % mod;
    return result;
}
```

Writing `power(x, n/2) * power(x, n/2)` makes two calls and takes O(n), which loses the whole benefit.

**Time:** O(log n). The products fit in `long long` for `mod` up to about 3 · 10^9.

### 4.3 Split evenly, then merge (merge sort)

Full program: `mergeSort.cpp`. See `SortingAlgos.md` for more on merge sort and quick sort.

**Time:** O(n log n) always. **Space:** O(n) for the temporary array.

### 4.4 Count while merging (inversions)

An **inversion** is a pair `i < j` with `a[i] > a[j]`. Inversions inside each half come from the recursion, and the ones that cross the middle are counted during the merge:

```
left = [2 5 8]   right = [1 6]

take 1 from the right: 2, 5 and 8 are all still waiting on the left → +3
take 2 and 5 from the left
take 6 from the right: only 8 is still waiting                      → +1
```

When `right[j]` is taken before `left[i]`, it is smaller than **everything left** in the left half, so add `mid - i + 1` in one go. Full program: `countInversions.cpp`.

**Time:** O(n log n), compared with O(n²) for checking every pair.

### 4.5 Answer may cross the middle (maximum subarray)

The best subarray is entirely in the left half, entirely in the right half, or **crosses the middle**. A crossing one is the best suffix of the left half plus the best prefix of the right half.

```
[-2 1 -3 4 | -1 2 1 -5 4]
         4 + (-1+2+1)      → best crossing sum = 6
```

Scanning for the crossing sum costs O(n) per level, O(n log n) in total. If each half also returns its total, best prefix and best suffix, combining takes O(1) and the total is O(n). Full program: `maxSubarray.cpp`.

Kadane's algorithm also takes O(n) and is shorter. The D&C version is still worth knowing because its combine step is what a **segment tree** uses to answer this query on any range.

### 4.6 Partition around a pivot (quickselect)

Finds the k-th smallest element without sorting everything. Partition like quick sort, then continue only in the part that contains index `k`. Full program: `quickSelect.cpp`.

**Time:** O(n) on average, O(n²) in the worst case. A random pivot makes the worst case very unlikely.

### 4.7 Geometry (closest pair of points)

1. Sort the points by x and split them down the middle.
2. Let `d` be the smaller of the two halves' answers.
3. A closer pair can only cross the middle inside a strip of width `2d` around the dividing line.
4. With the strip sorted by y, each point only needs comparing with the few points after it whose y differs by less than `d`.

Step 4 is what keeps the combine step at O(n). Full program: `closestPair.cpp`.

**Time:** O(n log n), compared with O(n²) for checking every pair.

### 4.8 Merge k sorted lists

Merge the lists in pairs, as merge sort does, instead of adding them one by one to a growing result.

```cpp
vector<int> mergeLists(const vector<vector<int>>& lists, int lo, int hi) {
    if (lo > hi) return {};
    if (lo == hi) return lists[lo];
    int mid = lo + (hi - lo) / 2;
    vector<int> a = mergeLists(lists, lo, mid);
    vector<int> b = mergeLists(lists, mid + 1, hi);
    vector<int> result;
    merge(a.begin(), a.end(), b.begin(), b.end(), back_inserter(result));
    return result;
}
```

**Time:** O(N log k) for `N` elements in `k` lists. One by one, it is O(N · k).

### 4.9 Fewer multiplications (Karatsuba)

Split two n-digit numbers as `x = a·B + b` and `y = c·B + d`. Then `xy = ac·B² + (ad + bc)·B + bd`, which seems to need 4 multiplications. But:

```
ad + bc = (a + b)(c + d) − ac − bd
```

`ac` and `bd` are already known, so 3 multiplications are enough, giving O(n^1.585). Strassen does the same for matrices, using 7 block multiplications instead of 8.

---

## 5. Patterns at a glance

| Problem | Calls | Combine step | Time | Extra space |
|---|---|---|---|---|
| Binary search | 1 of n/2 | none | O(log n) | O(log n) stack |
| Fast power | 1 of n/2 | square | O(log n) | O(log n) stack |
| Merge sort | 2 of n/2 | merge | O(n log n) | O(n) |
| Quick sort | 2, sizes vary | none | O(n log n) average, O(n²) worst | O(log n) average stack |
| Count inversions | 2 of n/2 | merge + count | O(n log n) | O(n) |
| Maximum subarray | 2 of n/2 | four values | O(n) | O(log n) stack |
| Quickselect | 1, size varies | none | O(n) average, O(n²) worst | O(1) with a loop |
| Closest pair | 2 of n/2 | check the strip | O(n log n) | O(n) |
| Merge k lists | 2 of k/2 | merge | O(N log k) | O(N) |

---

## 6. D&C vs. DP vs. greedy

| | Divide and conquer | DP | Greedy |
|---|---|---|---|
| Sub-problems | Independent | Overlapping | One at a time |
| Stores results? | No need | Yes | No |
| Combines results? | Yes | Yes | No, just extends the solution |
| Example | Merge sort | 0/1 knapsack | Activity selection |

**Key test:** does the same sub-problem come up more than once? Fibonacci splits into `fib(n-1)` and `fib(n-2)`, which overlap heavily, so plain D&C is exponential and DP is the right tool.

### Hints that a problem may be D&C
- Brute force checks all pairs in O(n²), and `n` is around 10^5.
- Knowing the answers for both halves gets you most of the way to the full answer.
- The input is sorted, or the answer is monotonic, so half can be discarded.
- The input is naturally a tree: solve the left subtree, solve the right subtree, combine.

---

## 7. Common mistakes

- **Wrong middle**: `(hi - lo) / 2` is only half the *length*. The middle *index* is `lo + (hi - lo) / 2`.
- **Overflow**: `(lo + hi) / 2` can overflow `int` for very large indices; the form above doesn't.
- **Not shrinking the range**: recursing on `mid` instead of `mid + 1` or `mid - 1` in binary search can repeat the same range forever.
- **Missing base case**: handle the empty range as well as the single element.
- **Forgetting the crossing case**: the best of the left and right halves is not always the best overall.
- **Passing the vector by value**: every call copies O(n) elements, so even binary search becomes slower than a linear scan. Use `const vector<int>&`.
- **Mixing range styles**: choose `[lo, hi]` or `[lo, hi)` and use it everywhere.
- **Too small a counter**: 10^5 elements can have about 5 · 10^9 inversions, so use `long long`.
- **Fixed pivot**: always picking the first or last element makes quick sort O(n²) on sorted input.

---

## 8. Practice problems

**Easy**
1. Binary Search (LeetCode 704)
2. Majority Element (LeetCode 169)
3. Convert Sorted Array to Binary Search Tree (LeetCode 108)

**Medium**

4. Pow(x, n) (LeetCode 50)
5. Sort an Array (LeetCode 912)
6. Maximum Subarray (LeetCode 53)
7. Kth Largest Element in an Array (LeetCode 215)
8. Search in Rotated Sorted Array (LeetCode 33)
9. Different Ways to Add Parentheses (LeetCode 241)

**Hard**

10. Merge k Sorted Lists (LeetCode 23)
11. Median of Two Sorted Arrays (LeetCode 4)
12. Count of Smaller Numbers After Self (LeetCode 315)
13. Reverse Pairs (LeetCode 493)

---

## 9. Programs in this folder

Suggested reading order:

| File | Shows |
|---|---|
| `mergeSort.cpp` | The basic divide, conquer, combine shape |
| `countInversions.cpp` | Getting extra information out of the merge |
| `maxSubarray.cpp` | Handling answers that cross the middle |
| `quickSelect.cpp` | Partitioning and discarding one side |
| `closestPair.cpp` | A harder combine step |

Each program reads standard input. Its sample input and output are in the comment at the top; `input.txt` currently holds the sample for `mergeSort.cpp`.
