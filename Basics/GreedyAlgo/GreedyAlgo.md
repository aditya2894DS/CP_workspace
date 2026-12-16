# Greedy Algorithms

A **greedy algorithm** builds a solution one step at a time, always taking the choice that looks best **right now**, and **never undoing it**. It works only when those locally best choices are guaranteed to lead to a globally best answer.

Think of paying ₹93 with the fewest notes and coins: take the biggest one that fits (50), then the next biggest (20, 20), then 2 and 1. You never go back and reconsider the 50.

The code is usually short. The hard part is knowing **which** greedy choice to make and **why** it is correct.

---

## 1. When does greedy work?

A problem needs both of these properties:

| Property | Meaning |
|---|---|
| **Greedy choice property** | Some optimal solution contains the greedy choice, so committing to it never hurts |
| **Optimal substructure** | After making the choice, what remains is a smaller version of the same problem, and solving it optimally gives the optimal whole |

DP also needs optimal substructure. The **greedy choice property** is the extra condition that lets you try one choice instead of all of them.

### The general shape

```cpp
sort(items.begin(), items.end(), bestFirst);   // 1. order by the greedy rule
for (auto& item : items) {                     // 2. scan once
    if (canTake(item)) {                       // 3. still feasible?
        take(item);                            // 4. commit, never undo
    }
}
```

When the "best" item changes as you go, replace the sort with a `priority_queue`.

### Questions to answer before writing code
1. **What am I choosing** at each step? (an interval, an item, a jump…)
2. **What is the greedy rule?** (earliest end, best ratio, smallest two…)
3. **Can I break the rule** with a small counterexample? Try 3–4 elements by hand.
4. **Can I justify it** with an exchange argument (section 3)?

---

## 2. When greedy fails

### Coin change

Coins `{1, 3, 4}`, amount `6`:

```
Greedy : 4 + 1 + 1  → 3 coins
Optimal: 3 + 3      → 2 coins
```

Taking 4 looked best, but it left a remainder (2) that is expensive to make. Greedy does work for everyday currency systems such as `{1, 2, 5, 10, 20, 50, 100}`, but for arbitrary coins you need DP. See `coinChangeGreedyVsDP.cpp`.

### 0/1 knapsack

Capacity `50`, items as (value, weight): A `(60, 10)`, B `(100, 20)`, C `(120, 30)`:

```
Ratios         : A = 6, B = 5, C = 4
Greedy by ratio: A + B = 160, weight 30 (C no longer fits, 20 units wasted)
Optimal        : B + C = 220, weight 50
```

If items **can be split** (fractional knapsack), no capacity is wasted and greedy by ratio is optimal.

---

## 3. Proving a greedy is correct

### Exchange argument (most common)

Take any optimal solution. Show that you can swap its first choice for the greedy choice without making it worse. Repeat for each step, and the optimal solution turns into the greedy one, so greedy is optimal too.

**Example: activity selection (earliest end time first).**
1. Let `g` be the activity that ends earliest, and let `OPT` be an optimal solution whose first activity is `x`.
2. `end(g) <= end(x)`, so replacing `x` with `g` can't create a clash with anything after `x`.
3. The new solution has the same size, so it is still optimal, and it contains `g`.
4. Repeat on the activities that start at or after `end(g)`.

### Greedy stays ahead

Show by induction that after every step, greedy's partial solution is at least as good as any other algorithm's. In Jump Game II, for example, the range reachable after `k` greedy jumps is at least as large as with any other `k` jumps.

### In a contest

There is rarely time for a full proof. Look for a counterexample by hand, or write a brute force and compare the two on many small random inputs.

---

## 4. Classic patterns

### 4.1 Interval scheduling (sort by end)

Pick the maximum number of non-overlapping activities. Full program: `activitySelection.cpp`.

```cpp
int maxActivities(vector<pair<int,int>> a) {          // {start, end}
    sort(a.begin(), a.end(), [](const auto& x, const auto& y) {
        return x.second < y.second;                   // earliest end first
    });
    int count = 0, lastEnd = INT_MIN;
    for (auto& [s, e] : a) {
        if (s >= lastEnd) {                           // no overlap with the last pick
            count++;
            lastEnd = e;
        }
    }
    return count;
}
```

**Why not another rule?**

| Rule | Counterexample | Greedy picks | Optimal |
|---|---|---|---|
| Earliest start | `[1,10] [2,3] [4,5]` | 1 | 2 |
| Shortest first | `[1,5] [4,7] [6,10]` | 1 | 2 |

**Same idea:** minimum intervals to remove so that none overlap = `n - maxActivities`.

**Time:** O(n log n).

### 4.2 Merging intervals (sort by start)

After sorting by start, an interval can only overlap the last merged one.

```cpp
vector<vector<int>> mergeIntervals(vector<vector<int>> v) {
    sort(v.begin(), v.end());
    vector<vector<int>> ans;
    for (auto& cur : v) {
        if (!ans.empty() && cur[0] <= ans.back()[1])
            ans.back()[1] = max(ans.back()[1], cur[1]);   // overlap: extend
        else
            ans.push_back(cur);                           // gap: start a new one
    }
    return ans;
}
```

**Time:** O(n log n).

### 4.3 Minimum platforms / meeting rooms (two sorted arrays)

Sort the arrivals and departures separately and sweep through time. The answer is the largest number of trains present at once.

```cpp
int minPlatforms(vector<int> arr, vector<int> dep) {
    sort(arr.begin(), arr.end());
    sort(dep.begin(), dep.end());
    int n = arr.size(), i = 0, j = 0, cur = 0, best = 0;
    while (i < n) {
        if (arr[i] <= dep[j]) { cur++; i++; best = max(best, cur); }
        else                  { cur--; j++; }
    }
    return best;
}
```

`<=` means a train arriving exactly when another departs needs its own platform. Use `<` for meeting rooms, where a room can be reused immediately.

**Time:** O(n log n).

### 4.4 Fractional knapsack (sort by ratio)

Take items in order of value per unit weight, and split the last one to fill the bag exactly. Full program: `fractionalKnapsack.cpp`.

**Time:** O(n log n).

### 4.5 Job sequencing with deadlines

Each job takes 1 unit of time and pays only if it is finished by its deadline. Take the most profitable jobs first and put each in the **latest** free slot before its deadline, which keeps the early slots open for urgent jobs.

```cpp
int maxProfit(vector<pair<int,int>> jobs) {           // {profit, deadline}
    sort(jobs.rbegin(), jobs.rend());                 // highest profit first
    int maxDeadline = 0;
    for (auto& [p, d] : jobs) maxDeadline = max(maxDeadline, d);

    vector<bool> used(maxDeadline + 1, false);
    int total = 0;
    for (auto& [p, d] : jobs) {
        for (int t = d; t >= 1; t--) {                // latest free slot
            if (!used[t]) { used[t] = true; total += p; break; }
        }
    }
    return total;
}
```

**Time:** O(n log n + n · maxDeadline).

### 4.6 Jump game (track the farthest reach)

`nums[i]` is the longest jump allowed from index `i`. You don't need to decide where to land, only how far you could get.

```cpp
bool canReachEnd(vector<int>& nums) {
    int farthest = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (i > farthest) return false;               // index i is unreachable
        farthest = max(farthest, i + nums[i]);
    }
    return true;
}

int minJumps(vector<int>& nums) {                     // assumes the end is reachable
    int jumps = 0, curEnd = 0, farthest = 0;
    for (int i = 0; i + 1 < (int)nums.size(); i++) {
        farthest = max(farthest, i + nums[i]);
        if (i == curEnd) {                            // range of this jump is used up
            jumps++;
            curEnd = farthest;
        }
    }
    return jumps;
}
```

**Time:** O(n), no sorting needed.

### 4.7 Gas station (reset on failure)

If the tank goes negative at station `i`, no station from `start` to `i` can be the answer, so restart from `i + 1`. If total gas >= total cost, an answer exists.

```cpp
int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
    int total = 0, tank = 0, start = 0;
    for (int i = 0; i < (int)gas.size(); i++) {
        int diff = gas[i] - cost[i];
        total += diff;
        tank += diff;
        if (tank < 0) { start = i + 1; tank = 0; }
    }
    return total >= 0 ? start : -1;
}
```

**Time:** O(n).

### 4.8 Pairing with two pointers (assign cookies)

Sort both sides and give each child the smallest cookie that satisfies them.

```cpp
int contentChildren(vector<int> greed, vector<int> size) {
    sort(greed.begin(), greed.end());
    sort(size.begin(), size.end());
    int i = 0;
    for (int j = 0; j < (int)size.size() && i < (int)greed.size(); j++)
        if (size[j] >= greed[i]) i++;
    return i;
}
```

**Time:** O(n log n + m log m).

### 4.9 Repeatedly take the best (priority queue)

When each step creates a new item that competes with the rest, use a heap. **Huffman coding** merges the two least frequent nodes until one is left, so rare characters end up deepest and get the longest codes. Full program: `huffmanCoding.cpp`.

The same loop solves "connect ropes at minimum cost":

```cpp
long long connectRopes(const vector<int>& ropes) {
    priority_queue<long long, vector<long long>, greater<long long>> pq(ropes.begin(), ropes.end());
    long long cost = 0;
    while (pq.size() > 1) {
        long long a = pq.top(); pq.pop();
        long long b = pq.top(); pq.pop();
        cost += a + b;
        pq.push(a + b);
    }
    return cost;
}
```

**Time:** O(n log n).

### 4.10 Greedy on graphs

| Algorithm | Greedy choice | Finds |
|---|---|---|
| **Dijkstra** | Closest unvisited node | Shortest paths (non-negative weights only) |
| **Kruskal** | Cheapest edge that doesn't form a cycle | Minimum spanning tree |
| **Prim** | Cheapest edge leaving the current tree | Minimum spanning tree |

Dijkstra fails with negative edges because a node it has already finalised could later be reached more cheaply.

---

## 5. Patterns at a glance

| Problem | Greedy rule | Tool | Time |
|---|---|---|---|
| Activity selection | Earliest end | sort | O(n log n) |
| Merge intervals | Earliest start | sort | O(n log n) |
| Minimum platforms | Process events in time order | two sorted arrays | O(n log n) |
| Fractional knapsack | Highest value / weight | sort | O(n log n) |
| Job sequencing | Highest profit, latest free slot | sort + slots | O(n log n + n · D) |
| Jump game | Farthest reach | one scan | O(n) |
| Gas station | Restart after failure | one scan | O(n) |
| Assign cookies | Smallest cookie that fits | sort + two pointers | O(n log n + m log m) |
| Huffman / ropes | Merge the two smallest | min-heap | O(n log n) |

---

## 6. Greedy vs. DP vs. backtracking

| | Greedy | DP | Backtracking |
|---|---|---|---|
| Choices tried per step | One | All, reusing stored results | All, one branch at a time |
| Undoes choices | Never | Not applicable | Yes |
| Always correct? | Only with the greedy choice property | Yes, if the recurrence is right | Yes |
| Typical cost | O(n) or O(n log n) | states × transitions | Exponential |
| Example | Fractional knapsack | 0/1 knapsack | Listing all subsets |

**Rule of thumb:** try greedy first and look for a counterexample. If you find one, move to DP.

### Hints that a problem may be greedy
- It asks for a **minimum or maximum**, or whether something is possible.
- `n` is around 10^5 or more, so O(n²) DP is too slow.
- Sorting the input makes the next choice obvious.
- It involves intervals, deadlines, or pairing things up.

---

## 7. Common mistakes

- **Trusting the sample test**: a wrong greedy often passes the samples. Look for a counterexample first.
- **Sorting by the wrong key**: scheduling needs the *end* time, merging needs the *start* time.
- **Using `<=` in a comparator**: `sort` needs a strict ordering, so use `<`. With `<=` the behaviour is undefined and it may crash.
- **Integer division in ratios**: `value / weight` truncates for ints. Cast to `double`, or compare `a.value * b.weight > b.value * a.weight` using `long long`.
- **Overlap at the boundary**: check whether `[1,3]` and `[3,5]` clash in this problem, then choose `<` or `<=`.
- **Max-heap by default**: `priority_queue<int>` puts the largest on top. Use `greater<int>` for the smallest.
- **Using greedy for 0/1 knapsack or arbitrary coins**: both need DP.

---

## 8. Practice problems

**Easy**
1. Assign Cookies (LeetCode 455)
2. Lemonade Change (LeetCode 860)
3. Best Time to Buy and Sell Stock II (LeetCode 122)

**Medium**

4. Jump Game I / II (LeetCode 55, 45)
5. Merge Intervals (LeetCode 56)
6. Non-overlapping Intervals (LeetCode 435)
7. Minimum Number of Arrows to Burst Balloons (LeetCode 452)
8. Gas Station (LeetCode 134)
9. Partition Labels (LeetCode 763)
10. Task Scheduler (LeetCode 621)

**Hard**

11. Candy (LeetCode 135)
12. IPO (LeetCode 502)

---

## 9. Programs in this folder

| File | Shows |
|---|---|
| `activitySelection.cpp` | Sort by end time, then scan |
| `fractionalKnapsack.cpp` | Sort by ratio, split the last item |
| `coinChangeGreedyVsDP.cpp` | Where greedy fails and DP is needed |
| `huffmanCoding.cpp` | Greedy with a min-heap |

Each program reads standard input. Its sample input and output are in the comment at the top; `input.txt` currently holds the sample for `activitySelection.cpp`.
