class Solution:
    def diameter(self, adj: list) -> int:
        def bfs(start):
            visited = [-1] * len(adj)
            visited[start] = 0
            q = [start]

            for node in q:
                for neighbor in adj[node]:
                    if visited[neighbor] == -1:
                        visited[neighbor] = visited[node] + 1
                        q.append(neighbor)

            farthest = max(range(len(adj)), key=lambda x: visited[x])
            return farthest, visited[farthest]

        farthest, _ = bfs(0)
        _, diameter = bfs(farthest)

        return diameter