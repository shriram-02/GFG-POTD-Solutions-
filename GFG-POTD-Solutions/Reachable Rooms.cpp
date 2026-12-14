class Solution {

    // Find DFS finishing order.
    void dfs1(int node, vector<vector<int>>& graph, vector<bool>& visited,
              vector<int>& order) {
        visited[node] = true;

        for (int next : graph[node]) {
            if (!visited[next])
                dfs1(next, graph, visited, order);
        }

        order.push_back(node);
    }

    // Find SCCs in the transposed graph.
    void dfs2(int node, vector<vector<int>>& graphT, vector<int>& component, int id) {
        component[node] = id;

        for (int next : graphT[node]) {
            if (component[next] == -1)
                dfs2(next, graphT, component, id);
        }
    }

  public:
    int reachableRooms(int n, vector<vector<int>>& gates) {
        vector<vector<int>> graph(n + 1);
        vector<vector<int>> graphT(n + 1);

        // Build graph and its transpose.
        for (auto& edge : gates) {
            int u = edge[0], v = edge[1];
            graph[u].push_back(v);
            graphT[v].push_back(u);
        }

        vector<bool> visited(n + 1, false);
        vector<int> order;

        // Get finishing order using DFS.
        for (int i = 1; i <= n; i++) {
            if (!visited[i])
                dfs1(i, graph, visited, order);
        }

        vector<int> component(n + 1, -1);
        int componentCount = 0;

        // Extract SCCs using Kosaraju's algorithm.
        reverse(order.begin(), order.end());

        for (int node : order) {
            if (component[node] == -1)
                dfs2(node, graphT, component, componentCount++);
        }

        vector<int> outDegree(componentCount, 0);
        vector<int> componentSize(componentCount, 0);

        // Count nodes in each SCC.
        for (int i = 1; i <= n; i++)
            componentSize[component[i]]++;

        // Build SCC DAG by counting outgoing edges.
        for (auto& edge : gates) {
            int u = edge[0], v = edge[1];

            if (component[u] != component[v])
                outDegree[component[u]]++;
        }

        int sink = -1;

        // A unique sink SCC contains all valid rooms.
        for (int i = 0; i < componentCount; i++) {
            if (outDegree[i] == 0) {
                if (sink != -1)
                    return 0;
                sink = i;
            }
        }

        return componentSize[sink];
    }
};