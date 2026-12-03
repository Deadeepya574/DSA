
class Solution {
public:

    vector<int> parent, rank;

    // Find operation with path compression
    int find(int x) {

        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }

        return parent[x];
    }

    // Union operation
    void unite(int a, int b) {

        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return;
        }

        if (rank[rootA] < rank[rootB]) {
            parent[rootA] = rootB;
        }
        else if (rank[rootA] > rank[rootB]) {
            parent[rootB] = rootA;
        }
        else {
            parent[rootB] = rootA;
            rank[rootA]++;
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

        int n = s.size();

        // Step 1: Initialize DSU
        parent.resize(n);
        rank.assign(n, 0);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Step 2: Connect indices
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 3: Group indices by connected components
        map<int, vector<int>> groups;

        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        // Step 4: Sort characters in each component
        for (auto &g : groups) {

            vector<int>& indices = g.second;

            string chars = "";

            for (int idx : indices) {
                chars += s[idx];
            }

            sort(chars.begin(), chars.end());

            // Step 5: Place sorted characters back
            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};
