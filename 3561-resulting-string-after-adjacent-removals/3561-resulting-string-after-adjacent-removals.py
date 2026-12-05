class Solution(object):
    def resultingString(self, s):
        stack = []
        for char in s:
            if stack:
                diff = abs(ord(char) - ord(stack[-1]))
                if diff == 1 or diff == 25:
                    stack.pop()
                    continue
            stack.append(char)
        return "".join(stack)