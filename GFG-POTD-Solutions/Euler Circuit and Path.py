class Solution:

    def dfsUtil(self, u, vis, adj):
        vis[u] = True

        # Traverse all adjacent vertices
        for v in adj[u]:
            if not vis[v]:
                self.dfsUtil(v, vis, adj)

    def isConnected(self, adj):
        V = len(adj)
        vis = [False] * V

        # Find the first vertex having at least one edge
        i = 0
        while i < V:
            if len(adj[i]) > 0:
                break
            i += 1

        # If there are no edges, the graph is connected
        if i == V:
            return True

        # Perform DFS from the first non-isolated vertex
        self.dfsUtil(i, vis, adj)

        # Check if all non-isolated vertices are visited
        for i in range(V):
            if not vis[i] and len(adj[i]) > 0:
                return False

        return True

    def isEulerCircuit(self, adj):
        # An Euler Path or Circuit requires connectivity
        if not self.isConnected(adj):
            return 0

        odd = 0

        # Count vertices having odd degree
        for i in range(len(adj)):
            if len(adj[i]) % 2 != 0:
                odd += 1

        # All vertices have even degree
        if odd == 0:
            return 2

        # Exactly two vertices have odd degree
        if odd == 2:
            return 1

        return 0
