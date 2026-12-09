class Solution:

    # Find the shortest path between src and dest, ignoring their direct edge.
    def shortestPath(self, adj, src, dest):
        V = len(adj)

        # Initialize distances to infinity and source distance to 0.
        dist = [float('inf')] * V
        dist[src] = 0

        # Min-heap stores (distance, vertex).
        pq = [(0, src)]

        while pq:
            d, u = heapq.heappop(pq)

            # Skip if a shorter distance to this vertex is already known.
            if d > dist[u]:
                continue

            # Explore all adjacent vertices.
            for v, w in adj[u]:
                # Ignore the direct edge between src and dest.
                if (u == src and v == dest) or (u == dest and v == src):
                    continue

                # Update the shortest distance if a better path is found.
                if dist[v] > d + w:
                    dist[v] = d + w
                    heapq.heappush(pq, (dist[v], v))

        # Return the shortest alternate path from src to dest.
        return dist[dest]

    def findMinCycle(self, adj: list[list[list[int]]]) -> int:
        V = len(adj)
        minCycle = float('inf')

        # Consider each edge as a part of a possible cycle.
        for u in range(V):
            for v, w in adj[u]:
                # Process each undirected edge only once.
                if u >= v:
                    continue

                # Find an alternate path between the edge's endpoints.
                dist = self.shortestPath(adj, u, v)

                # Add the edge weight to form a cycle.
                if dist != float('inf'):
                    minCycle = min(minCycle, dist + w)

        # Return the minimum cycle weight.
        return minCycle
