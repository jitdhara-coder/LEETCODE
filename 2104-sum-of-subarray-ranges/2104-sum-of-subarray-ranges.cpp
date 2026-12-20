class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        long long maxi = 0, mini = 0;

        // Calculate sum of maximums
        stack<int> st;

        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n || nums[st.top()] <= nums[i])) {

                int idx = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();
                int right = i;

                maxi += 1LL * nums[idx] *
                        (idx - left) * (right - idx);
            }

            st.push(i);
        }

        while (!st.empty()) st.pop();

        // Calculate sum of minimums
        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n || nums[st.top()] >= nums[i])) {

                int idx = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();
                int right = i;

                mini += 1LL * nums[idx] *
                        (idx - left) * (right - idx);
            }

            st.push(i);
        }

        return maxi - mini;
    }
};