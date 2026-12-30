class Solution {
public:
int f(int idx,int n ,vector<int>&coins,int amount,vector<vector<int>>&dp){
    if(amount==0)return 0;
    if(idx==0){
        if(amount%coins[idx]==0)return amount/coins[idx];
        else{
            return 1e9;
        }
    }
    if(dp[idx][amount]!=-1)return dp[idx][amount];
    int dontpick=f(idx-1,n,coins,amount,dp);
    int pick=1e9;  //isko zero assign krAHA tha thats why nhi horaha tha
    if(coins[idx]<=amount){
        pick=1+(f(idx,n,coins,amount-coins[idx],dp));
    }
    return dp[idx][amount]=min(pick,dontpick);
}
    int coinChange(vector<int>& coins, int amount) {
        //to return minimum number of coins
        int n=coins.size();
        vector<vector<int>>dp(n,vector<int>(amount+1,-1));
        int x=f(n-1,n,coins,amount,dp);
        if(x==1e9)return -1;
        return x;
    }
};