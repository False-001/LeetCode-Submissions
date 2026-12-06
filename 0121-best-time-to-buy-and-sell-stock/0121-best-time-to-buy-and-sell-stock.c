int maxProfit(int* prices, int pricesSize) {
    if (pricesSize <= 1) {
        return 0;
    }

    int minPrice = prices[0];
    int maxProfit = 0;

    for (int i = 1; i < pricesSize; i++) {
        // Track the lowest price seen so far
        if (prices[i] < minPrice) {
            minPrice = prices[i];
        } 
        // Calculate possible profit if sold today and update maxProfit if it's higher
        else if (prices[i] - minPrice > maxProfit) {
            maxProfit = prices[i] - minPrice;
        }
    }

    return maxProfit;
}