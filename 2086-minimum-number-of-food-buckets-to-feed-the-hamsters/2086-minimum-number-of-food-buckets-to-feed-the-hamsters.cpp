
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        vector<bool> bucket(n, false);
        int ans = 0;

        for (int i = 0; i < n; i++) {

            if (hamsters[i] == '.') continue;

            // Already has a bucket on the left
            if (i > 0 && bucket[i - 1]) continue;

            // Already has a bucket on the right
            if (i < n - 1 && bucket[i + 1]) continue;

            // Prefer placing a bucket on the right
            if (i < n - 1 && hamsters[i + 1] == '.') {
                bucket[i + 1] = true;
                ans++;
            }

            // Otherwise place it on the left
            else if (i > 0 && hamsters[i - 1] == '.') {
                bucket[i - 1] = true;
                ans++;
            }

            else {
                return -1;
            }
        }

        return ans;
    }
};
