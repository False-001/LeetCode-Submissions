class Solution(object):
    def friendRequests(self, n, restrictions, requests):
        parent = list(range(n))
        def find(i):
            if parent[i] != i:
                parent[i] = find(parent[i])
            return parent[i]
        result = []
        for u, v in requests:
            root_u, root_v = find(u), find(v)
            if root_u == root_v:
                result.append(True)
                continue
            can_connect = True
            for x, y in restrictions:
                root_x, root_y = find(x), find(y)
                if (root_u == root_x and root_v == root_y) or (root_u == root_y and root_v == root_x):
                    can_connect = False
                    break
            if can_connect:
                parent[root_u] = root_v
                result.append(True)
            else:
                result.append(False)
        return result