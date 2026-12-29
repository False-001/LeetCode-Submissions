class Solution(object):
    def toggleLightBulbs(self, bulbs):
        is_on = [False] * 101
        for b in bulbs:
            is_on[b] = not is_on[b]
        return [i for i in range(1, 101) if is_on[i]]