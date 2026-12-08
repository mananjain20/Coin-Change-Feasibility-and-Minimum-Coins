#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int greedy(vector<int> coins, int target) {
    sort(coins.rbegin(), coins.rend());
    int remaining = target; int count = 0;
    for (int coin : coins) { while (remaining >= coin) { remaining -= coin; count++; } }
    return (remaining == 0) ? count : -1;
}
int dynamicProgramming(const vector<int>& coins, int target) {
    vector<int> dp(target + 1, target + 1); dp[0] = 0;
    for (int amount = 1; amount <= target; amount++) {
        for (int coin : coins) { if (coin <= amount) { dp[amount] = min(dp[amount], dp[amount - coin] + 1); } }
    }
    return dp[target] == target + 1 ? -1 : dp[target];
}
int main() {
    int counterexamples = 0;       // type (a): Greedy finds a solution but uses more coins
    int greedyImpossible = 0;      // type (b): Greedy says impossible but DP finds a solution
    for (int mask = 1; mask < (1 << 6); mask++) {
        vector<int> coins;
        for (int i = 0; i < 6; i++) { if (mask & (1 << i)) { coins.push_back(i + 1); } }
        for (int target = 1; target <= 30; target++) {
            int greedyResult = greedy(coins, target);
            int dpResult = dynamicProgramming(coins, target);
            if (greedyResult != -1 && dpResult != -1 && greedyResult > dpResult) {
                counterexamples++;
                if (counterexamples == 1) {
                    cout << "First counterexample found:\n"; cout << "Coins: ";
                    for (int coin : coins) { cout << coin << " "; }
                    cout << "\nTarget: " << target << "\n"; cout << "Greedy coins: " << greedyResult << "\n"; cout << "DP coins: " << dpResult << "\n\n";
                }
            }
            if (greedyResult == -1 && dpResult != -1) {
                greedyImpossible++;
            }
        }
    }
    cout << "Type (a) - Greedy uses more coins than DP: " << counterexamples << "\n";
    cout << "Type (b) - Greedy says impossible but DP finds a solution: " << greedyImpossible << "\n";
    return 0;
}