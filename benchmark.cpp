#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
using namespace std;
using namespace chrono;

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
    vector<int> coins = {1, 5, 10, 25, 50};
    vector<int> targets = {100, 1000, 10000, 100000};
    const int repetitions = 5;

    cout << "Coins: 1, 5, 10, 25, 50\n";
    cout << "Each timing is the average of 5 runs.\n\n";

    cout << "Target\tGreedy(ms)\tDP(ms)\tCorrect?\n";

    for (int target : targets) {
        double greedyTotal = 0;
        double dpTotal = 0;

        int greedyResult = -1;
        int dpResult = -1;

        for (int run = 0; run < repetitions; run++) {
            auto start = high_resolution_clock::now();
            greedyResult = greedy(coins, target);
            auto stop = high_resolution_clock::now();

            greedyTotal += duration<double, milli>(stop - start).count();

            start = high_resolution_clock::now();
            dpResult = dynamicProgramming(coins, target);
            stop = high_resolution_clock::now();

            dpTotal += duration<double, milli>(stop - start).count();
        }

        bool correct = (greedyResult == dpResult);

        cout << target << "\t"
             << greedyTotal / repetitions << "\t\t"
             << dpTotal / repetitions << "\t"
             << (correct ? "Yes" : "No") << "\n";
    }

    return 0;
}