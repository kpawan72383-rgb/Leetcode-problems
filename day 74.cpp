#include <vector>
#include <numeric>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefixNums(n + 1, 0);
        vector<long long> prefixCost(n + 1, 0);
        
        for (int i = 0; i < n; ++i) {
            prefixNums[i + 1] = prefixNums[i] + nums[i];
            prefixCost[i + 1] = prefixCost[i] + cost[i];
        }
        
        // dp[i] := minimum cost to divide suffix starting at index i
        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;
        
        for (int i = n - 1; i >= 0; --i) {
            for (int j = i; j < n; ++j) {
                long long currentSubarrayCost = prefixNums[j + 1] * (prefixCost[j + 1] - prefixCost[i]);
                long long kPenalty = 1LL * k * (prefixCost[n] - prefixCost[i]);
                dp[i] = min(dp[i], currentSubarrayCost + kPenalty + dp[j + 1]);
            }
        }
        
        return dp[0];
    }
};
