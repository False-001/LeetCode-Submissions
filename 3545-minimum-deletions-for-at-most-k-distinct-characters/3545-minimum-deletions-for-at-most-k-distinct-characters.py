class Solution(object):
    def minDeletion(self, s, k):
        freq = list(Counter(s).values())
        if len(freq) <= k:
            return 0
        freq.sort()
        deletions_needed = len(freq) - k
        return sum(freq[:deletions_needed])