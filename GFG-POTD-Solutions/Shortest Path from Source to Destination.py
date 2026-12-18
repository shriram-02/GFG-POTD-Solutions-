class Solution:

    def shortestPath(self, adj: list[list[list[int]]], src: int,
                     dest: int) -> list[int]:

        V = len(adj)

        INT_MAX = 2**31 - 1

        # Distance array.
        dist = [INT_MAX] * (V + 1)

        # Min-heap storing (distance, node).
        pq = []

        dist[dest] = 0
        heapq.heappush(pq, (0, dest))

        # Dijkstra from destination.
        while pq:

            d, node = heapq.heappop(pq)

            if d > dist[node]:
                continue

            for it in adj[node - 1]:

                adjNode = it[0]
                wt = it[1]

                if dist[node] + wt < dist[adjNode]:

                    dist[adjNode] = dist[node] + wt
                    heapq.heappush(pq, (dist[adjNode], adjNode))

        # No path exists.
        if dist[src] == INT_MAX:
            return [-1]

        # Construct lexicographically smallest shortest path.
        path = []

        node = src
        path.append(node)

        while node != dest:

            nextNode = -1

            for it in adj[node - 1]:

                adjNode = it[0]
                wt = it[1]

                # Check if this edge belongs to any shortest path.
                if dist[node] == dist[adjNode] + wt and dist[adjNode] < dist[
                        node]:
                    if nextNode == -1 or adjNode < nextNode:
                        nextNode = adjNode

            node = nextNode
            path.append(node)

        return path
