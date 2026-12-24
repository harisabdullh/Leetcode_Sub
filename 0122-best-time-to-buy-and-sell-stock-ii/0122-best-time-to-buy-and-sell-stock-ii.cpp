class Solution {
public:
int f(int idx,int n , int buy,vector<int>&prices,vector<vector<int>>&dp){
    if(idx==n)return 0;
    long long profit=0;
    if(dp[idx][buy]!=  -1)return dp[idx][buy];
    if(buy){
        //we can buy // 2 cases , we may buy or we may not
        //if we buy 
        profit=max(-prices[idx]+f(idx+1,n,0,prices,dp),0+f(idx+1,n,1,prices,dp));
    }
    else{
        //we already bought a stock , we need to sell it or we may not
        profit=max(prices[idx]+f(idx+1,n,1,prices,dp),0+f(idx+1,n,0,prices,dp));
    }
    return dp[idx][buy]=profit;
}
    int maxProfit(vector<int>& prices) {
        int n=prices.size();
        //base case
        vector<vector<int>>dp(n+1,vector<int>(2,0));
        dp[n][0]=0;dp[n][1]=0;
        //recursion 0-->n  start from n-1 to 0
        for(int idx=n-1;idx>=0;idx--){
                for(int buy=0;buy<=1;buy++ ){
        long long profit=0;
                                //copy recurrance
                                if(buy){
                    //we can buy // 2 cases , we may buy or we may not
                    //if we buy 
                    profit=max(-prices[idx]+dp[idx+1][0],0+dp[idx+1][1]);
                }
                else{
                    //we already bought a stock , we need to sell it or we may not
                    profit=max(prices[idx]+dp[idx+1][1],0+dp[idx+1][0]);
                }
                            dp[idx][buy]=profit;
                            }

        }
        return dp[0][1];

        

    }
};