class Solution {
public:
int f(int idx,int n,int buy,vector<int>&prices,int fee,vector<vector<int>>&dp){
    if(idx==n)return 0;
    if(dp[idx][buy]!=-1)return dp[idx][buy];
    long long profit=0;
    if(buy){

        //we can buy
        profit=max(-prices[idx]+f(idx+1,n,0,prices,fee,dp),0+f(idx+1,n,1,prices,fee,dp));


    }
    else{
        profit=max(prices[idx]-fee+f(idx+1,n,1,prices,fee,dp),0+f(idx+1,n,0,prices,fee,dp));
    }
    return dp[idx][buy]=profit;
}
    int maxProfit(vector<int>& prices, int fee) {
        //we need to pay transatiojn fee
        int n=prices.size();
        //parameters are only 2 
        //2d dp
        vector<vector<int>>dp(n+1,vector<int>(2,0));

        // return f(0,n,1,prices,fee,dp);  //memoization   TC--O(N) SC--O(N*2)+O(N) stack +dp

        ///opttimize susing tabulation
        //write base cases
        //lekin usse pehle dp ka size badhai
        //idx ==n then buy can be anything
        dp[n][0]=0;
        dp[n][1]=0;
        for(int idx=n-1;idx>=0;idx--){
            for(int buy=0;buy<=1;buy++){
                    //copy recursion  here
                    long long profit=0;
                        if(buy){

                            //we can buy
                            dp[idx][buy]=max(-prices[idx]+dp[idx+1][0],0+dp[idx+1][1]);


                        }
                        else{
                            dp[idx][buy]=max(prices[idx]-fee+dp[idx+1][1],0+dp[idx+1][0]);
                        }
            }
        }
        return dp[0][1];

    }
};