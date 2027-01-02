class Solution {
public:
int f(int idx,int n,int amount,vector<int>&coins,vector<vector<int>>&dp){
    if(idx==0){
        // we have condition to pick coin 0 any number if times
        if(amount%coins[0]==0){return 1;}   //dont need to return amount/coins[0] bcoz we are counting num of ways, not num of coins
        
        else{
            return 0;
        }
    }
    if(dp[idx][amount]!=-1)return dp[idx][amount];
    int dontpick=f(idx-1,n,amount,coins,dp);
    int pick=0;
    if(coins[idx]<=amount){
        pick=f(idx,n,amount-coins[idx],coins,dp);
    }
    return dp[idx][amount]=pick+dontpick;
}
    int change(int amount, vector<int>& coins) {
        //we need to return all combinations 
        int n=coins.size();
        //reccursion is working ,now doing DP
        //parameters amoint and idx
        vector<vector<int>>dp(n,vector<int>(amount+1,-1));
        return f(n-1,n,amount,coins,dp);
        //this is also working now doing tabulation
        //first convert dp to 0s
        //base cases
        // idx==n
        
    }
};