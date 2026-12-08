
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Greedy Algorithm
int greedy(vector<int> coins, int target, vector<int>& used) {
    sort(coins.rbegin(), coins.rend());

    int remaining = target;
    int count = 0;

    for (int coin : coins) {
        while (remaining >= coin) {
            remaining -= coin;
            count++;
            used.push_back(coin);
        }
    }

    if (remaining != 0) {
        used.clear();
        return -1;
    }

    return count;
}

// Dynamic Programming Algorithm
int dynamicProgramming(vector<int> coins, int target,
                       vector<int>& used) {

    vector<int> dp(target + 1, target + 1);
    vector<int> lastCoin(target + 1, -1);

    dp[0] = 0;

    for (int amount = 1; amount <= target; amount++) {
        for (int coin : coins) {

            if (coin <= amount) {
                int newCount = dp[amount - coin] + 1;

                if (newCount < dp[amount]) {
                    dp[amount] = newCount;
                    lastCoin[amount] = coin;
                }
            }
        }
    }

    if (dp[target] == target + 1) {
        return -1;
    }

    // Find the coins used
    int amount = target;

    while (amount > 0) {
        int coin = lastCoin[amount];

        used.push_back(coin);
        amount -= coin;
    }

    return dp[target];
}

// Display the result
void displayResult(string name, int count,
                   vector<int> used) {

    cout << "\n" << name << " Algorithm\n";

    if (count == -1) {
        cout << "Amount possible: No\n";
        return;
    }

    cout << "Amount possible: Yes\n";
    cout << "Number of coins: " << count << "\n";

    cout << "Coins used: ";

    for (int i = 0; i < used.size(); i++) {
        cout << used[i];

        if (i != used.size() - 1) {
            cout << " + ";
        }
    }

    cout << "\n";
}

int main() {
    int n, target;

    cout << "Enter number of denominations: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Invalid number of denominations.\n";
        return 1;
    }

    vector<int> coins(n);

    cout << "Enter coin denominations: ";

    for (int i = 0; i < n; i++) {
        if (!(cin >> coins[i]) || coins[i] <= 0) {
            cout << "Invalid coin denomination.\n";
            return 1;
        }
    }

    cout << "Enter target amount: ";

    if (!(cin >> target) || target < 0) {
        cout << "Invalid target amount.\n";
        return 1;
    }

    // Prevent excessive memory usage
    if (target > 1000000) {
        cout << "Target amount is too large.\n";
        return 1;
    }

    vector<int> greedyCoins;
    vector<int> dpCoins;

    int greedyCount = greedy(coins, target, greedyCoins);

    int dpCount = dynamicProgramming(coins, target, dpCoins);

    displayResult("Greedy", greedyCount, greedyCoins);

    displayResult("Dynamic Programming", dpCount, dpCoins);

    return 0;
}
