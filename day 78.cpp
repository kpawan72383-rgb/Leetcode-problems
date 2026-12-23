class Solution {
public:
    long long appealSum(string s) {
        int n = static_cast<int>(s.size());
        long long last[26];
        fill(begin(last), end(last), -1LL);
        long long ans = 0;

        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            ans += (i - last[c]) * (n - i);
            last[c] = i;
        }
        return ans;
    }
};
