
class Solution {
    int count(vector<vector<int>>& grid, bool inverse) {
        int m = grid.size();
        int n = grid[0].size();

        vector<int> prev(n, 0), curr(n, 0);

        int ans = 0;

        for (int k = 0; k < m; k++) {

            int i = inverse ? k : m - 1 - k;

            fill(curr.begin(), curr.end(), 0);

            for (int j = 0; j < n; j++) {

                if (grid[i][j] == 0)
                    continue;

                int left = (j > 0) ? prev[j - 1] : 0;
                int middle = prev[j];
                int right = (j < n - 1) ? prev[j + 1] : 0;

                curr[j] = 1 + min({left, middle, right});

                ans += curr[j] - 1;
            }

            prev = curr;
        }

        return ans;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {

        int normal = count(grid, false);
        int inverse = count(grid, true);

        return normal + inverse;
    }
};
