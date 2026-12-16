/* Problem: Count inversions

An inversion is a pair i < j with a[i] > a[j]. Count them in O(n log n).

Input (input.txt): N, then N integers
5
2 5 8 1 6

Output (output.txt):
4

Why: the pairs are (2,1), (5,1), (8,1) and (8,6). */

#include <bits/stdc++.h>
using namespace std;

// Sorts a[lo..hi] and returns the number of inversions it had
long long countInversions(vector<int> &a, int lo, int hi)
{
    if (lo >= hi)
        return 0;
    int mid = lo + (hi - lo) / 2;
    long long count = countInversions(a, lo, mid) + countInversions(a, mid + 1, hi);

    vector<int> temp;
    int i = lo, j = mid + 1;
    while (i <= mid && j <= hi)
    {
        if (a[i] <= a[j]) // equal elements are not an inversion
            temp.push_back(a[i++]);
        else
        {
            // a[j] is smaller than a[i], and so than everything still waiting on the left
            count += mid - i + 1;
            temp.push_back(a[j++]);
        }
    }
    while (i <= mid)
        temp.push_back(a[i++]);
    while (j <= hi)
        temp.push_back(a[j++]);

    copy(temp.begin(), temp.end(), a.begin() + lo);
    return count;
}

int main()
{
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a)
        cin >> x;

    cout << countInversions(a, 0, n - 1) << endl;

    return 0;
}
