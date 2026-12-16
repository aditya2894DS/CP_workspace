/* Problem: Minimum coins, greedy vs DP

Given N coin types (unlimited supply of each) and an amount, find the fewest
coins that make the amount. Prints both answers to show where greedy goes wrong.
-1 means that method could not make the amount.

Input (input.txt): N amount, then N coin values
3 6
1 3 4

Output (output.txt):
Greedy: 3
DP: 2

Why: greedy takes 4+1+1, but 3+3 is better. */

#include <bits/stdc++.h>
using namespace std;

// Always take the largest coin that fits. Fast, but not always optimal.
int greedyCoins(vector<int> coins, int amount)
{
    sort(coins.rbegin(), coins.rend());
    int count = 0;
    for (int c : coins)
    {
        count += amount / c;
        amount %= c;
    }
    return amount == 0 ? count : -1;
}

// dp[x] = fewest coins to make x. Tries every coin as the last one, so it is always optimal.
int dpCoins(const vector<int> &coins, int amount)
{
    const int INF = 1e9;
    vector<int> dp(amount + 1, INF);
    dp[0] = 0;
    for (int x = 1; x <= amount; x++)
        for (int c : coins)
            if (c <= x)
                dp[x] = min(dp[x], dp[x - c] + 1);
    return dp[amount] >= INF ? -1 : dp[amount];
}

int main()
{
    int n, amount;
    cin >> n >> amount;
    vector<int> coins(n);
    for (int &c : coins)
        cin >> c;

    cout << "Greedy: " << greedyCoins(coins, amount) << endl;
    cout << "DP: " << dpCoins(coins, amount) << endl;

    return 0;
}
