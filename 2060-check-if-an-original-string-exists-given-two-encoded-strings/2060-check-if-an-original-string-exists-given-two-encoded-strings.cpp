
class Solution {
public:
    map<tuple<int, int, int>, bool> dp;

    bool dfs(int i, int j, int diff, string &s1, string &s2) {
        
        // Both strings processed
        if (i == s1.size() && j == s2.size()) {
            return diff == 0;
        }

        auto state = make_tuple(i, j, diff);

        if (dp.count(state)) {
            return dp[state];
        }

        // Case 1: Digits in s1
        if (i < s1.size() && isdigit(s1[i])) {
            int num = 0;

            for (int k = i; k < s1.size() && k < i + 3 && isdigit(s1[k]); k++) {
                num = num * 10 + (s1[k] - '0');

                if (dfs(k + 1, j, diff + num, s1, s2)) {
                    return dp[state] = true;
                }
            }
        }

        // Case 2: Digits in s2
        if (j < s2.size() && isdigit(s2[j])) {
            int num = 0;

            for (int k = j; k < s2.size() && k < j + 3 && isdigit(s2[k]); k++) {
                num = num * 10 + (s2[k] - '0');

                if (dfs(i, k + 1, diff - num, s1, s2)) {
                    return dp[state] = true;
                }
            }
        }

        // Case 3: s1 has extra unmatched characters
        if (diff > 0 && j < s2.size() && isalpha(s2[j])) {
            if (dfs(i, j + 1, diff - 1, s1, s2)) {
                return dp[state] = true;
            }
        }

        // Case 4: s2 has extra unmatched characters
        if (diff < 0 && i < s1.size() && isalpha(s1[i])) {
            if (dfs(i + 1, j, diff + 1, s1, s2)) {
                return dp[state] = true;
            }
        }

        // Case 5: Both sides balanced, match letters
        if (diff == 0 && i < s1.size() && j < s2.size()
            && s1[i] == s2[j] && isalpha(s1[i])) {
            
            if (dfs(i + 1, j + 1, diff, s1, s2)) {
                return dp[state] = true;
            }
        }

        return dp[state] = false;
    }

    bool possiblyEquals(string s1, string s2) {
        dp.clear();
        return dfs(0, 0, 0, s1, s2);
    }
};
