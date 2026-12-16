/* Problem: Merge sort

Given N integers, print them in ascending order.

Input (input.txt): N, then N integers
6
5 2 4 1 6 3

Output (output.txt):
1 2 3 4 5 6 */

#include <bits/stdc++.h>
using namespace std;

// Combine: a[lo..mid] and a[mid+1..hi] are sorted, merge them into one sorted range
void mergeHalves(vector<int> &a, int lo, int mid, int hi)
{
    vector<int> temp;
    int i = lo, j = mid + 1;
    while (i <= mid && j <= hi)
    {
        if (a[i] <= a[j]) // <= keeps equal elements in their original order (stable)
            temp.push_back(a[i++]);
        else
            temp.push_back(a[j++]);
    }
    while (i <= mid)
        temp.push_back(a[i++]);
    while (j <= hi)
        temp.push_back(a[j++]);

    copy(temp.begin(), temp.end(), a.begin() + lo);
}

void mergeSort(vector<int> &a, int lo, int hi)
{
    if (lo >= hi) // zero or one element is already sorted
        return;
    int mid = lo + (hi - lo) / 2; // divide
    mergeSort(a, lo, mid);        // conquer
    mergeSort(a, mid + 1, hi);
    mergeHalves(a, lo, mid, hi); // combine
}

int main()
{
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a)
        cin >> x;

    mergeSort(a, 0, n - 1);

    for (int x : a)
        cout << x << " ";
    cout << endl;

    return 0;
}
