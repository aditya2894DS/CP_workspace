/* Problem: Maximum subarray sum

Given N integers (N >= 1), find the largest sum of a non-empty contiguous subarray.

Input (input.txt): N, then N integers
9
-2 1 -3 4 -1 2 1 -5 4

Output (output.txt):
6

Why: the subarray 4 -1 2 1 sums to 6. It crosses the middle of the array. */

#include <bits/stdc++.h>
using namespace std;

// Everything a parent needs to know about a range in order to combine it
struct Info
{
    long long total;  // sum of the whole range
    long long prefix; // best sum starting at the left edge
    long long suffix; // best sum ending at the right edge
    long long best;   // best sum anywhere in the range
};

Info combine(const Info &l, const Info &r)
{
    Info res;
    res.total = l.total + r.total;
    res.prefix = max(l.prefix, l.total + r.prefix);
    res.suffix = max(r.suffix, r.total + l.suffix);
    // left half, right half, or crossing the middle
    res.best = max({l.best, r.best, l.suffix + r.prefix});
    return res;
}

Info solve(const vector<int> &a, int lo, int hi)
{
    if (lo == hi)
        return {a[lo], a[lo], a[lo], a[lo]};
    int mid = lo + (hi - lo) / 2;
    return combine(solve(a, lo, mid), solve(a, mid + 1, hi));
}

int main()
{
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a)
        cin >> x;

    cout << solve(a, 0, n - 1).best << endl;

    return 0;
}
