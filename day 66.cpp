class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) return false;

        int sp = 0, tp = 0;
        while (sp < n && tp < m) {
            if (s[sp] == t[tp]) ++sp;
            ++tp;
        }
        if (sp == n) return true;

        vector<int> pref(n, m);
        tp = 0;
        for (int i = 0; i < n; ++i) {
            if (i == 0) {
                pref[i] = -1;
            } else {
                while (tp < m && t[tp] != s[i - 1]) ++tp;
                if (tp == m) break;
                pref[i] = tp++;
            }
        }

        vector<int> suff(n, -1);
        tp = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            if (i == n - 1) {
                suff[i] = m;
            } else {
                while (tp >= 0 && t[tp] != s[i + 1]) --tp;
                if (tp < 0) break;
                suff[i] = tp--;
            }
        }

        for (int i = 0; i < n; ++i) {
            if (pref[i] != m && suff[i] != -1 && pref[i] + 1 < suff[i]) {
                return true;
            }
        }

        return false;
    }
};
