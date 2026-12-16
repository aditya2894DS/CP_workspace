/* Problem: Fractional knapsack

Given N items and a bag of capacity W, find the maximum total value.
You may take a fraction of an item and get the same fraction of its value.

Input (input.txt): N W, then N lines of "value weight"
3 50
60 10
100 20
120 30

Output (output.txt):
240.00

Why: take all of items 1 and 2 (weight 30, value 160), then 20/30 of item 3 (value 80). */

#include <bits/stdc++.h>
using namespace std;

struct Item
{
    int value, weight;
};

int main()
{
    int n, capacity;
    cin >> n >> capacity;
    vector<Item> items(n);
    for (auto &it : items)
        cin >> it.value >> it.weight;

    // Greedy rule: highest value per unit weight first.
    // a.value/a.weight > b.value/b.weight, cross-multiplied to avoid division
    sort(items.begin(), items.end(), [](const Item &a, const Item &b)
         { return 1LL * a.value * b.weight > 1LL * b.value * a.weight; });

    double total = 0;
    for (auto &it : items)
    {
        if (capacity == 0)
            break;
        int take = min(it.weight, capacity); // the whole item, or whatever still fits
        total += (double)it.value * take / it.weight;
        capacity -= take;
    }

    cout << fixed << setprecision(2) << total << endl;

    return 0;
}
