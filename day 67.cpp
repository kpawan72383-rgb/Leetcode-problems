#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        long long M = 100000LL;

        long long c1 = 1LL * nums[0] * nums[1] * M;
        long long c2 = 1LL * nums[n - 1] * nums[n - 2] * M;
        long long c3 = 1LL * nums[0] * nums[n - 1] * (-M);

        return max({c1, c2, c3});
    }
};
