class Solution(object):
    def findMedianSortedArrays(self, nums1, nums2):
        # Ensure nums1 is the shorter array to optimize binary search range
        if len(nums1) > len(nums2):
            nums1, nums2 = nums2, nums1
            
        m, n = len(nums1), len(nums2)
        low, high = 0, m
        
        while low <= high:
            partitionX = (low + high) // 2
            partitionY = (m + n + 1) // 2 - partitionX
            
            # Handle edge cases where the partition cuts off edge elements
            maxLeftX = float('-inf') if partitionX == 0 else nums1[partitionX - 1]
            minRightX = float('inf') if partitionX == m else nums1[partitionX]
            
            maxLeftY = float('-inf') if partitionY == 0 else nums2[partitionY - 1]
            minRightY = float('inf') if partitionY == n else nums2[partitionY]
            
            # Check if a valid partition is found
            if maxLeftX <= minRightY and maxLeftY <= minRightX:
                # If the total number of elements is odd
                if (m + n) % 2 != 0:
                    return float(max(maxLeftX, maxLeftY))
                # If the total number of elements is even
                else:
                    return (max(maxLeftX, maxLeftY) + min(minRightX, minRightY)) / 2.0
            
            # Move left in nums1
            elif maxLeftX > minRightY:
                high = partitionX - 1
            # Move right in nums1
            else:
                low = partitionX + 1
