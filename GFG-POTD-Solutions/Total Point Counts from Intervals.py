class Solution:
    def pointCounts(self, n: int, intervals: list[list[int]]) -> list[int]:
        diff = [0] * (n + 1)

        for l, r, count in intervals:
            diff[l] += count
            diff[r + 1] -= count

        ans = [0] * n
        curr = 0

        for i in range(n):
            curr += diff[i]
            ans[i] = curr

        return ans