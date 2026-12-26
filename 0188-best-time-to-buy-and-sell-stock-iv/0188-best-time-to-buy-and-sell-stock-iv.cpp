class Solution {
public:

int f(int idx,int n , int buy,vector<int>&prices,vector<vector<vector<int>>>&dp,int ct,int k){
    if(ct==k)return 0;
    if(idx==n)return 0;
    long long profit=0;
    if(dp[idx][buy][ct]!=  -1)return dp[idx][buy][ct];
    if(buy){
        //we can buy // 2 cases , we may buy or we may not
        //if we buy 
        profit=max(-prices[idx]+f(idx+1,n,0,prices,dp,ct,k),0+f(idx+1,n,1,prices,dp,ct,k));
    }
    else{
        //we already bought a stock , we need to sell it or we may not

        //we can do max of 2 transacition  ,, transaction count only when we sell
        profit=max(prices[idx]+f(idx+1,n,1,prices,dp,ct+1,k),0+f(idx+1,n,0,prices,dp,ct,k));
    }
    return dp[idx][buy][ct]=profit;
}
    int maxProfit(int k, vector<int>& prices) {
         int n=prices.size();
        vector<vector<vector<int>>>dp(n+1,vector<vector<int>>(2,vector<int>(k+1,-1)));
        // return f(0,n,1,prices,dp,0,k); //this is also accepted
        //optimizing to tabulation
        //base cases write
        //pehle do ko n+1 me kiya
          
          //base cases cap==0 , index and buy can be anything
          for(int i=0;i<n;i++){
            for(int j=0;j<=1;j++){
                dp[i][j][0]=0;
            }
          }
          //if idx==n buy and cap can be anything
          for(int i=0;i<=1;i++){
            for(int j=0;j<=k;j++){
                dp[n][i][j]=0;
            }
          }
          
        for(int idx=n-1;idx>=0;idx--){
            //copy the recursionas it is
           
            for(int buy=0;buy<=1;buy++){
                for(int cap=1;cap<=k;cap++){

                if(buy){
                    //we can buy // 2 cases , we may buy or we may not
                    //if we buy 
                    dp[idx][buy][cap]=max(-prices[idx]+dp[idx+1][0][cap],0+dp[idx+1][1][cap]);
                }
                    else{
                        //we already bought a stock , we need to sell it or we may not

                        //we can do max of 2 transacition  ,, transaction count only when we sell
                        //cap -1 bcoz we are just changing f to dp so zada mat socho bhadwo..!!
                        dp[idx][buy][cap]=max(prices[idx]+dp[idx+1][1][cap-1],0+dp[idx+1][0][cap]);
                        // profit=max(prices[idx]+dp[idx+1][1][cap],0+dp[idx+1][0][cap]);
                    }
                }

            }
        }
        return dp[0][1][k];  //return starting idx , buying and initially maximum 2 transaction

    }
};