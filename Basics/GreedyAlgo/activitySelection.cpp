/* Problem: Activity selection

Given N activities with start and end times, pick the maximum number that one
person can do. An activity may start exactly when the previous one ends.

Input (input.txt): N, then N lines of "start end"
6
1 2
3 4
0 6
5 7
8 9
5 9

Output (output.txt): the count, then the chosen activities
4
1 2
3 4
5 7
8 9 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;
    vector<pair<int, int>> a(n); // {start, end}
    for (auto &x : a)
        cin >> x.first >> x.second;

    // Greedy rule: the activity that ends earliest leaves the most time for the rest
    sort(a.begin(), a.end(), [](const pair<int, int> &x, const pair<int, int> &y)
         { return x.second < y.second; });

    vector<pair<int, int>> chosen;
    for (auto &x : a)
    {
        // take it if it starts after (or exactly when) the last chosen one ends
        if (chosen.empty() || x.first >= chosen.back().second)
            chosen.push_back(x);
    }

    cout << chosen.size() << endl;
    for (auto &x : chosen)
        cout << x.first << " " << x.second << endl;

    return 0;
}
