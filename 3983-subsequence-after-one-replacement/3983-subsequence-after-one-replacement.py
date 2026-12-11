class Solution(object):
    def canMakeSubsequence(self, s, t):
        n = len(s)
        if n == 0:
            return True
        if n > len(t):
            return False
        p0 = 0
        p1 = 0
        for ch in t:
            next_p1 = p1 + 1 if (p1 < n and s[p1] == ch) else p1
            if p0 < n:
                next_p1 = max(next_p1, p0 + 1)
            if p0 < n and s[p0] == ch:
                p0 += 1
            p1 = next_p1
            if p1 == n:
                return True
        return p1 == n