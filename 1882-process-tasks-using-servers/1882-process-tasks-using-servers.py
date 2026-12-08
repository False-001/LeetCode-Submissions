import heapq

class Solution(object):
    def assignTasks(self, servers, tasks):
        # Min-heap for free servers: (weight, index)
        free_servers = [(w, i) for i, w in enumerate(servers)]
        heapq.heapify(free_servers)
        
        # Min-heap for busy servers: (free_time, weight, index)
        busy_servers = []
        
        ans = []
        t = 0
        
        for j, task_time in enumerate(tasks):
            # Time cannot be behind the current task's arrival index
            t = max(t, j)
            
            # If no servers are free, fast-forward time to when the first server frees up
            if not free_servers:
                t = max(t, busy_servers[0][0])
            
            # Release all servers that have finished working by the current time t
            while busy_servers and busy_servers[0][0] <= t:
                free_time, w, i = heapq.heappop(busy_servers)
                heapq.heappush(free_servers, (w, i))
            
            # Assign the task to the best available free server
            w, i = heapq.heappop(free_servers)
            ans.append(i)
            
            # Put the server into the busy heap with its newly calculated completion time
            heapq.heappush(busy_servers, (t + task_time, w, i))
            
        return ans
