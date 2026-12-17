class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;
        
        vector<int> pre(n, 2), suf(n, 2);
        pre[0] = 1;
        suf[n - 1] = 1;
        
        for (int i = 2; i < n; ++i) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                pre[i] = pre[i - 1] + 1;
            }
        }
        
        for (int i = n - 3; i >= 0; --i) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                suf[i] = suf[i + 1] + 1;
            }
        }
        
        int best = max(suf[1] + 1, pre[n - 2] + 1);
        
        for (int i = 1; i < n - 1; ++i) {
            best = max({best, pre[i - 1] + 1, suf[i + 1] + 1});
            int span = nums[i + 1] - nums[i - 1];
            if (span % 2 == 0) {
                int step = span / 2;
                int merged = 3;
                if (i >= 2 && nums[i - 1] - nums[i - 2] == step) merged += pre[i - 1] - 1;
                if (i + 2 < n && nums[i + 2] - nums[i + 1] == step) merged += suf[i + 1] - 1;
                best = max(best, merged);
            }
        }
        return best;
    }
};
