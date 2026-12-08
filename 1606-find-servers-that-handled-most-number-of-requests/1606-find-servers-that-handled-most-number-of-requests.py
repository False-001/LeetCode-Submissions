import heapq
from sortedcontainers import SortedList

class Solution(object):
    def busiestServers(self, k, arrival, load):
        """
        :type k: int
        :type arrival: List[int]
        :type load: List[int]
        :rtype: List[int]
        """
        # Track the number of requests handled by each server
        request_counts = [0] * k
        
        # Initially, all servers from 0 to k-1 are available
        available = SortedList(range(k))
        
        # Min-heap to store occupied servers as (free_time, server_id)
        busy = []
        
        for i, (start, duration) in enumerate(zip(arrival, load)):
            # 1. Free up all servers that have finished their tasks before or at 'start'
            while busy and busy[0][0] <= start:
                _, server_id = heapq.heappop(busy)
                available.add(server_id)
            
            # 2. If no servers are available, the request is dropped
            if not available:
                continue
            
            # 3. Find the ideal server using the formula (i % k)
            target = i % k
            
            # Use binary search to find the first available server >= target
            idx = available.bisect_left(target)
            
            # If no such server exists, wrap around to the first available one (index 0)
            if idx == len(available):
                idx = 0
            
            # 4. Assign the request to the chosen server
            chosen_server = available.pop(idx)
            request_counts[chosen_server] += 1
            
            # 5. Push the server back into the busy heap with its new completion time
            heapq.heappush(busy, (start + duration, chosen_server))
            
        # Find the maximum requests handled by any server
        max_requests = max(request_counts)
        
        # Return all server IDs that achieved the maximum count
        return [server_id for server_id, count in enumerate(request_counts) if count == max_requests]
