class Solution(object):
    def matchReplacement(self, s, sub, mappings):
        allowed = defaultdict(set)
        for old_char, new_char in mappings:
            allowed[old_char].add(new_char)
        n, m = len(s), len(sub)
        for i in range(n - m + 1):
            match = True
            for j in range(m):
                s_char = s[i + j]
                sub_char = sub[j]
                if s_char != sub_char and s_char not in allowed[sub_char]:
                    match = False
                    break 
            if match:
                return True  
        return False