/* Problem: Closest pair of points

Given N points (N >= 2), find the smallest distance between any two of them.
Coordinates are integers up to 10^9 in absolute value.

Input (input.txt): N, then N lines of "x y"
6
2 3
12 30
40 50
5 1
12 10
3 4

Output (output.txt):
1.4142

Why: the closest points are (2,3) and (3,4), at distance sqrt(2). */

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<ll, ll> Point; // {x, y}

ll squaredDist(const Point &a, const Point &b)
{
    ll dx = a.first - b.first, dy = a.second - b.second;
    return dx * dx + dy * dy;
}

bool byY(const Point &a, const Point &b) { return a.second < b.second; }

// p[lo..hi] is sorted by x on entry and by y on return.
// Returns the smallest squared distance (squared values avoid sqrt and rounding errors).
ll closest(vector<Point> &p, int lo, int hi)
{
    if (lo == hi)
        return LLONG_MAX; // a single point has no pair
    int mid = lo + (hi - lo) / 2;
    ll midX = p[mid].first; // save it now, the recursion reorders p

    ll d = min(closest(p, lo, mid), closest(p, mid + 1, hi));

    // both halves are now sorted by y, so merge them as in merge sort
    inplace_merge(p.begin() + lo, p.begin() + mid + 1, p.begin() + hi + 1, byY);

    // a closer pair that crosses the middle must lie near the dividing line
    vector<Point> strip;
    for (int i = lo; i <= hi; i++)
    {
        ll dx = p[i].first - midX;
        if (dx * dx >= d)
            continue;
        // go back through the strip only while the y gap is small enough
        for (int j = (int)strip.size() - 1; j >= 0; j--)
        {
            ll dy = p[i].second - strip[j].second;
            if (dy * dy >= d)
                break;
            d = min(d, squaredDist(p[i], strip[j]));
        }
        strip.push_back(p[i]);
    }
    return d;
}

int main()
{
    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto &pt : p)
        cin >> pt.first >> pt.second;

    sort(p.begin(), p.end()); // by x
    cout << fixed << setprecision(4) << sqrt((double)closest(p, 0, n - 1)) << endl;

    return 0;
}
