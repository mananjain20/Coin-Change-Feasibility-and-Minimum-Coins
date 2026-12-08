#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

// DP algorithm being checked
int dynamicProgramming(const vector<int>& coins, int target) {
    vector<int> dp(target + 1, target + 1);
    dp[0] = 0;

    for (int amount = 1; amount <= target; amount++) {
        for (int coin : coins) {
            if (coin <= amount) {
                dp[amount] = min(dp[amount], dp[amount - coin] + 1);
            }
        }
    }

    return dp[target] == target + 1 ? -1 : dp[target];
}

// Independent check: breadth-first search over reachable amounts
int independentSearch(const vector<int>& coins, int target) {
    vector<int> distance(target + 1, -1);
    queue<int> q;

    distance[0] = 0;
    q.push(0);

    while (!q.empty()) {
        int amount = q.front();
        q.pop();

        for (int coin : coins) {
            int nextAmount = amount + coin;

            if (nextAmount <= target && distance[nextAmount] == -1) {
                distance[nextAmount] = distance[amount] + 1;
                q.push(nextAmount);
            }
        }
    }

    return distance[target];
}

int main() {
    int checks = 0;

    // Test every non-empty subset of denominations 1 through 6
    for (int mask = 1; mask < (1 << 6); mask++) {
        vector<int> coins;

        for (int i = 0; i < 6; i++) {
            if (mask & (1 << i)) {
                coins.push_back(i + 1);
            }
        }

        // Test target amounts 0 through 30
        for (int target = 0; target <= 30; target++) {
            int dpResult = dynamicProgramming(coins, target);
            int searchResult = independentSearch(coins, target);

            checks++;

            if (dpResult != searchResult) {
                cout << "Mismatch found!\n";
                cout << "Target: " << target << "\n";
                cout << "DP result: " << dpResult << "\n";
                cout << "Search result: " << searchResult << "\n";
                return 1;
            }
        }
    }

    cout << "All " << checks << " checks passed.\n";
    return 0;
}