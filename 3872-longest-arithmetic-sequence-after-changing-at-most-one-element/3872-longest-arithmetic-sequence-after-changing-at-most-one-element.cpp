
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> d(n - 1);

        for(int i = 0; i < n - 1; i++)
            d[i] = nums[i + 1] - nums[i];

        vector<int> l(n - 1, 1), r(n - 1, 1);

        for(int i = 1; i < n - 1; i++) {
            if(d[i] == d[i - 1])
                l[i] = l[i - 1] + 1;
        }

        for(int i = n - 3; i >= 0; i--) {
            if(d[i] == d[i + 1])
                r[i] = r[i + 1] + 1;
        }

        int ans = 2;

        // No replacement
        for(int i = 0; i < n - 1; i++)
            ans = max(ans, l[i] + 1);

        // Replace first element
        ans = max(ans, r[1] + 2);

        // Replace last element
        ans = max(ans, l[n - 3] + 2);

        // Replace an internal element
        for(int i = 1; i < n - 1; i++) {

            // Extend only left
            if(i >= 2)
                ans = max(ans, l[i - 2] + 2);

            // Extend only right
            if(i + 1 < n - 1)
                ans = max(ans, r[i + 1] + 2);

            // Join both sides
            int sum = nums[i - 1] + nums[i + 1];

            if(sum % 2 == 0) {
                int diff = sum / 2 - nums[i - 1];

                int left = 0, right = 0;

                if(i >= 2 && d[i - 2] == diff)
                    left = l[i - 2];

                if(i + 1 < n - 1 && d[i + 1] == diff)
                    right = r[i + 1];

                ans = max(ans, left + right + 3);
            }
        }

        return min(ans, n);
    }
};
