
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        int ans = 0;
        int coverage = 0;
        int extraEnd = -1;

        for (int i = 0; i < n; i++) {
            coverage += diff[i];

            if (coverage > 0 || i <= extraEnd) {
                continue;
            }

            // Install bulb at i + 1
            ans++;

            extraEnd = min(n - 1, i + 2);
        }

        return ans;
    }
};
