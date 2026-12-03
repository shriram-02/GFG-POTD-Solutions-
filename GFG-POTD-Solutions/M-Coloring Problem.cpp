
class Solution {
public:

    bool isSafe(int node, int color, vector<vector<int>> &adj,
                vector<int> &colors) {

        for (int neighbor : adj[node]) {
            if (colors[neighbor] == color) {
                return false;
            }
        }

        return true;
    }

    bool solve(int node, vector<vector<int>> &adj,
               vector<int> &colors, int m, int V) {

        // All vertices are colored
        if (node == V) {
            return true;
        }

        // Try all available colors
        for (int color = 1; color <= m; color++) {

            if (isSafe(node, color, adj, colors)) {

                colors[node] = color;

                if (solve(node + 1, adj, colors, m, V)) {
                    return true;
                }

                // Backtracking
                colors[node] = 0;
            }
        }

        return false;
    }

    bool graphColoring(vector<vector<int>> &adj, int m) {

        int V = adj.size();

        vector<int> colors(V, 0);

        return solve(0, adj, colors, m, V);
    }
};
