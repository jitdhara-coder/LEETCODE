
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        // Calculate non-decreasing subarray lengths from left
        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Calculate non-decreasing subarray lengths from right
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        // Without replacement
        for (int i = 0; i < n; i++) {
            ans = max(ans, left[i]);
        }

        // Try replacing each element
        for (int i = 0; i < n; i++) {

            // Replace first element
            if (i == 0) {
                if (n > 1)
                    ans = max(ans, right[1] + 1);
            }

            // Replace last element
            else if (i == n - 1) {
                ans = max(ans, left[n - 2] + 1);
            }

            // Replace middle element
            else {
                ans = max(ans, left[i - 1] + 1);
                ans = max(ans, right[i + 1] + 1);

                if (nums[i - 1] <= nums[i + 1]) {
                    ans = max(ans,
                              left[i - 1] + 1 + right[i + 1]);
                }
            }
        }

        return min(ans, n);
    }
};
