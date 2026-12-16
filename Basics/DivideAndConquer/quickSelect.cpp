/* Problem: K-th smallest element

Given N integers and K (1 <= K <= N), find the K-th smallest without sorting everything.

Input (input.txt): N K, then N integers
6 3
7 10 4 3 20 15

Output (output.txt):
7

Why: in sorted order (3 4 7 10 15 20), the 3rd element is 7. */

#include <bits/stdc++.h>
using namespace std;

int quickSelect(vector<int> &a, int k) // k is a 0-based index into the sorted order
{
    static mt19937 rng(random_device{}());
    int lo = 0, hi = (int)a.size() - 1;
    while (true)
    {
        // a random pivot makes the O(n^2) worst case very unlikely
        int pivot = a[uniform_int_distribution<int>(lo, hi)(rng)];

        // 3-way partition: [lo, lt) < pivot, [lt, gt] == pivot, (gt, hi] > pivot
        int lt = lo, i = lo, gt = hi;
        while (i <= gt)
        {
            if (a[i] < pivot)
                swap(a[i++], a[lt++]);
            else if (a[i] > pivot)
                swap(a[i], a[gt--]); // don't move i, the new a[i] is unchecked
            else
                i++;
        }

        // keep only the part that contains index k
        if (k < lt)
            hi = lt - 1;
        else if (k > gt)
            lo = gt + 1;
        else
            return pivot;
    }
}

int main()
{
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x : a)
        cin >> x;

    cout << quickSelect(a, k - 1) << endl;

    return 0;
}
