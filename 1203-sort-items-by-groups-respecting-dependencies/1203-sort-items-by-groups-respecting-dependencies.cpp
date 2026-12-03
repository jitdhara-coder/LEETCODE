
class Solution {
private:

    vector<int> topoSort(vector<vector<int>>& adj,
                         vector<int> indegree,
                         vector<int>& nodes) {

        queue<int> q;

        for(auto node : nodes) {
            if(indegree[node] == 0) {
                q.push(node);
            }
        }

        vector<int> ans;

        while(!q.empty()) {

            int node = q.front();
            q.pop();

            ans.push_back(node);

            for(auto it : adj[node]) {

                indegree[it]--;

                if(indegree[it] == 0) {
                    q.push(it);
                }
            }
        }

        if(ans.size() != nodes.size()) {
            return {};
        }

        return ans;
    }

public:

    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign unique groups to ungrouped items

        for(int i = 0; i < n; i++) {
            if(group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        vector<vector<int>> groupItems(m);

        for(int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        // Build graphs

        for(int i = 0; i < n; i++) {

            for(auto prev : beforeItems[i]) {

                if(group[prev] == group[i]) {

                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;

                }
                else {

                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;

                }
            }
        }

        // Topological sort groups

        vector<int> allGroups;

        for(int i = 0; i < m; i++) {
            allGroups.push_back(i);
        }

        vector<int> sortedGroups =
            topoSort(groupGraph, groupIndegree, allGroups);

        if(sortedGroups.size() != m) {
            return {};
        }

        // Topological sort items within each group

        vector<int> ans;

        for(auto grp : sortedGroups) {

            vector<int> sortedItems =
                topoSort(itemGraph, itemIndegree, groupItems[grp]);

            if(sortedItems.size() != groupItems[grp].size()) {
                return {};
            }

            for(auto item : sortedItems) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
