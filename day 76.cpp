class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n1 = (int)s1.size(), n2 = (int)s2.size();
        const int OFFSET = 1000;
        vector<vector<vector<int8_t>>> memo(
            n1 + 1, vector<vector<int8_t>>(n2 + 1, vector<int8_t>(2 * OFFSET + 1, -1)));

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n1 && j == n2) return diff == 0;
            int8_t& res = memo[i][j][diff + OFFSET];
            if (res != -1) return res;

            bool ok = false;

            if (diff > 0) {
                if (j < n2 && isdigit(s2[j])) {
                    int val = 0, k = j;
                    while (k < n2 && isdigit(s2[k])) {
                        val = val * 10 + (s2[k] - '0');
                        if (self(self, i, k + 1, diff - val)) {
                            ok = true;
                            break;
                        }
                        ++k;
                    }
                } else if (j < n2) {
                    ok = self(self, i, j + 1, diff - 1);
                }
            } else if (diff < 0) {
                if (i < n1 && isdigit(s1[i])) {
                    int val = 0, k = i;
                    while (k < n1 && isdigit(s1[k])) {
                        val = val * 10 + (s1[k] - '0');
                        if (self(self, k + 1, j, diff + val)) {
                            ok = true;
                            break;
                        }
                        ++k;
                    }
                } else if (i < n1) {
                    ok = self(self, i + 1, j, diff + 1);
                }
            } else {
                if (i < n1 && isdigit(s1[i])) {
                    int val = 0, k = i;
                    while (k < n1 && isdigit(s1[k])) {
                        val = val * 10 + (s1[k] - '0');
                        if (self(self, k + 1, j, val)) {
                            ok = true;
                            break;
                        }
                        ++k;
                    }
                }
                if (!ok && j < n2 && isdigit(s2[j])) {
                    int val = 0, k = j;
                    while (k < n2 && isdigit(s2[k])) {
                        val = val * 10 + (s2[k] - '0');
                        if (self(self, i, k + 1, -val)) {
                            ok = true;
                            break;
                        }
                        ++k;
                    }
                }
                if (!ok && i < n1 && j < n2 && !isdigit(s1[i]) && !isdigit(s2[j]) && s1[i] == s2[j]) {
                    ok = self(self, i + 1, j + 1, 0);
                }
            }

            return res = ok ? 1 : 0;
        };

        return dfs(dfs, 0, 0, 0);
    }
};
