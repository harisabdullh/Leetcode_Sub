class Solution {
public:
int f(int idx,int n,int buy,vector<int>&prices,vector<vector<int>>&dp){
    if(idx>=n)return 0;
    if(dp[idx][buy]!=-1)return dp[idx][buy];
    long long profit=0;
    if(buy){

        //we can buy
        profit=max(-prices[idx]+f(idx+1,n,0,prices,dp),0+f(idx+1,n,1,prices,dp));


    }
    else{
        profit=max(prices[idx]+f(idx+2,n,1,prices,dp),0+f(idx+1,n,0,prices,dp));
    }
    return dp[idx][buy]=profit;
}

    int maxProfit(vector<int>& prices) {
        int n=prices.size();
        vector<vector<int>>dp(n+2,vector<int>(2,-1));
        // return f(0,n,1,prices,dp);  //this was the memoization technique , lets move to the tabulation
        //first do n+1
        //base cases if(idx==n) buy can be anything
        dp[n][0]=0;
        dp[n][1]=0;
        dp[n+1][0]=0;
        dp[n+1][1]=0;
        for(int idx=n-1;idx>=0;idx--){
            for(int buy=0;buy<=1;buy++){
                
                     if(buy){

                        //we can buy
                        dp[idx][buy]=max(-prices[idx]+dp[idx+1][0],0+dp[idx+1][1]);


                    }
                    else{
                        dp[idx][buy]=max(prices[idx]+dp[idx+2][1],0+dp[idx+1][0]);
                    }
            }
        }
        return dp[0][1];
    }
};