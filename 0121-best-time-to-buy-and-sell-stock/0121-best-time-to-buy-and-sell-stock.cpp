class Solution {
public:
    int maxProfit(vector<int>& prices) {
        //buy on the day on which price is minimum , sell on the max day
        int minimal=prices[0];
        int profit=0;
        for(int i=0;i<prices.size();i++){
            if(prices[i]<minimal)minimal=prices[i];
            profit=max(profit,prices[i]-minimal);
        }
        return profit;
    }
};