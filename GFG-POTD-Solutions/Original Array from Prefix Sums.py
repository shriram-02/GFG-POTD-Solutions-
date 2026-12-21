class Solution:
    def decodeArray(self, presum: list[int]) -> list[int]:
        ans = presum.copy()
        for i in range(1, len(ans)):
            ans[i] -= presum[i - 1]
        return ans