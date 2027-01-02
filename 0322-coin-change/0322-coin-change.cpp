class Solution {
public:
int f(int idx,int n ,vector<int>&coins,int amount,vector<vector<int>>&dp){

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
        vector<vector<int>>dp(n,vector<int>(amount+1,0));
        // int x=f(n-1,n,coins,amount,dp);
        // if(x==1e9)return -1;
        // return x;

        // this is working now tabulation
        //base cases
       
        for(int i=0;i<=amount;i++){
            if(i%coins[0]==0){   //idhr coins of 0 hoga kyuki idx =0 ke liye krrahe hain , and 
                dp[0][i]=i/coins[0]; // idhr i /coins[0]   as hamara target i hai not directly amount
            }
            else{
                dp[0][i]=1e9;
            }
        }
        

        //now traverse
        for(int idx=1;idx<n;idx++){
            for(int am=0;am<=amount;am++){
                    int dontpick=dp[idx-1][am];
                    int pick=1e9;  //isko zero assign krAHA tha thats why nhi horaha tha
                    if(coins[idx]<=am){
                        pick=1+(dp[idx][am-coins[idx]]);
                    }
                    dp[idx][am]=min(pick,dontpick);
            }
        }
        if(dp[n-1][amount]>=1e9)return -1;
        return dp[n-1][amount];
    }
};