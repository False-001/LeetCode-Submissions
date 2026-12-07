from collections import defaultdict, deque

class Solution(object):
    def sortItems(self, n, m, group, beforeItems):
        """
        :type n: int
        :type m: int
        :type group: List[int]
        :type beforeItems: List[List[int]]
        :rtype: List[int]
        """
        # 1. Assign unique group IDs to ungrouped items (-1)
        group_id = m
        for i in range(n):
            if group[i] == -1:
                group[i] = group_id
                group_id += 1
        
        # 2. Build graphs and in-degree arrays for items and groups
        item_graph = defaultdict(list)
        item_indegree = [0] * n
        
        group_graph = defaultdict(list)
        group_indegree = [0] * group_id
        
        for curr in range(n):
            for prev in beforeItems[curr]:
                item_graph[prev].append(curr)
                item_indegree[curr] += 1
                
                if group[prev] != group[curr]:
                    group_graph[group[prev]].append(group[curr])
                    group_indegree[group[curr]] += 1
        
        # Helper function for Kahn's Algorithm (Topological Sort)
        def topological_sort(graph, indegree, total_nodes):
            queue = deque([node for node in range(total_nodes) if indegree[node] == 0])
            order = []
            
            while queue:
                curr = queue.popleft()
                order.append(curr)
                for nxt in graph[curr]:
                    indegree[nxt] -= 1
                    if indegree[nxt] == 0:
                        queue.append(nxt)
                        
            return order if len(order) == total_nodes else []
        
        # 3. Sort groups and items independently
        sorted_groups = topological_sort(group_graph, group_indegree, group_id)
        sorted_items = topological_sort(item_graph, item_indegree, n)
        
        # If either has a cycle, no valid ordering exists
        if not sorted_groups or not sorted_items:
            return []
        
        # 4. Group sorted items together while preserving their relative order
        items_by_group = defaultdict(list)
        for item in sorted_items:
            items_by_group[group[item]].append(item)
            
        result = []
        for grp in sorted_groups:
            result.extend(items_by_group[grp])
            
        return result
