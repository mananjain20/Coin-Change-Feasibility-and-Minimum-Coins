#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Greedy Algorithm
int greedy(vector<int> coins, int target) {
    sort(coins.rbegin(), coins.rend());

    int remaining = target;
    int count = 0;

    for (int coin : coins) {
        while (remaining >= coin) {
            remaining -= coin;
            count++;
        }
    }

    return (remaining == 0) ? count : -1;
}

// Dynamic Programming Algorithm
int dynamicProgramming(const vector<int>& coins, int target) {
    vector<int> dp(target + 1, target + 1);
    dp[0] = 0;

    for (int amount = 1; amount <= target; amount++) {
        for (int coin : coins) {
            if (coin <= amount) {
                dp[amount] = min(dp[amount],
                                 dp[amount - coin] + 1);
            }
        }
    }

    return (dp[target] == target + 1) ? -1 : dp[target];
}

int main() {
    vector<vector<int>> coinsList = {
        {1, 3, 4},
        {2, 4},
        {1, 3, 4},
        {1, 3, 3},
        {1, 5, 10},
        {1},
        {2, 3}
    };
    vector<int> targets = {0, 7, 6, 6, 12, 7, 4};
    vector<int> expectedGreedy = {0, -1, 3, 2, 3, 7, -1};
    vector<int> expectedDP = {0, -1, 2, 2, 3, 7, 2};

    int total = targets.size();
    int passed = 0;

    for (int i = 0; i < total; i++) {
        int actualGreedy = greedy(coinsList[i], targets[i]);
        int actualDP = dynamicProgramming(coinsList[i], targets[i]);

        bool ok = (actualGreedy == expectedGreedy[i] && actualDP == expectedDP[i]);
        if (ok) {
            passed++;
            cout << "PASS";
        } else {
            cout << "FAIL";
        }

        cout << " | Test " << (i + 1)
             << " (target " << targets[i] << ")"
             << " | Expected: Greedy=" << expectedGreedy[i] << ", DP=" << expectedDP[i]
             << " | Actual: Greedy=" << actualGreedy << ", DP=" << actualDP << "\n";
    }

    cout << "\nPassed " << passed << " out of " << total << " tests.\n";

    return 0;
}
