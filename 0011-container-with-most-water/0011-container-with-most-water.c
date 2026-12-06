int maxArea(int* height, int heightSize) {
    int max_area = 0;
    int left = 0;
    int right = heightSize - 1;
    
    while (left < right) {
        // The width is the distance between the two vertical lines
        int width = right - left;
        
        // The water level is limited by the shorter of the two lines
        int current_height = height[left] < height[right] ? height[left] : height[right];
        
        // Calculate the volume area of the current container
        int current_area = width * current_height;
        
        // Track the maximum area found so far
        if (current_area > max_area) {
            max_area = current_area;
        }
        
        // Greedy choice: always move the pointer pointing to the shorter line
        if (height[left] < height[right]) {
            left++;
        } else {
            right--;
        }
    }
    
    return max_area;
}