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
        vector<vector<int>>dp(n,vector<int>(amount+1,0));
        // return f(n-1,n,amount,coins,dp);  //tells how many ways we can have combination of coins(amount) in array of n-1
        //this is also working now doing tabulation
        //first convert dp to 0s
        //base cases
        for(int i=0;i<=amount;i++){
            if(i%coins[0]==0)dp[0][i]=1;
        }
        //now write tabulation
        for(int idx=1;idx<n;idx++){
            for(int c=0;c<=amount;c++){
                int dontpick=dp[idx-1][c];
                int pick=0;
                if(coins[idx]<=c){
                    pick=dp[idx][c-coins[idx]];
                }
                dp[idx][c]=(long long)pick+dontpick;
            }
        }
        return dp[n-1][amount];
        
    }
};