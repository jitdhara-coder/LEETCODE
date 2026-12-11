class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
         int n = s.size(), m = t.size();

        vector<int> pre(m + 1, 0);
        vector<int> suf(m + 1, 0);

        // Prefix matching
        for (int j = 0, i = 0; j < m; j++) {
            if (i < n && s[i] == t[j])
                i++;

            pre[j + 1] = i;
        }

        // Suffix matching
        for (int j = m - 1, i = n - 1; j >= 0; j--) {
            if (i >= 0 && s[i] == t[j])
                i--;

            suf[j] = n - 1 - i;
        }

        // Try replacing one character
        for (int j = 0; j < m; j++) {
            if (pre[j] + 1 + suf[j + 1] >= n)
                return true;
        }

        return false;
    }
};