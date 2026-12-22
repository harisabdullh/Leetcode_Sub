class Solution {
public:
int cal(vector<vector<int>>& matrix,int ele,int r,int c,int n,vector<vector<int>>& dp){
    if(r>=n || c>=n || c<0)return INT_MAX;  //hamko minimum chhaiye , i was returing 0 here , so better
    // to return INT_MAX   ... here
    if(r==n-1 )return matrix[r][c];
    if(dp[r][c]!=-1)return dp[r][c];
    int p1=cal(matrix,ele,r+1,c,n,dp);
    int p2=cal(matrix,ele,r+1,c-1,n,dp);
    int p3=cal(matrix,ele,r+1,c+1,n,dp);
    return  dp[r][c]=matrix[r][c]+min(p1,min(p2,p3));
}
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n=matrix.size();
        //here
        //we need the min for all
        int sum=INT_MAX;
        vector<vector<int>>dp(n,vector<int>(n,0));
        // for(int i=0;i<n;i++){
        //     int x=cal(matrix,matrix[0][i],0,i,n,dp);
        //     if(x<sum){
        //         sum=x;
        //     }
        // }
        // return sum;
        

        //DP solution with TC O(NxN);
        //can we do tabulation
        //write the base cases
        for(int i=0;i<n;i++){
            dp[0][i]=matrix[0][i];
        }
        //we wrote all the base cases
        for(int i=1;i<n;i++){
            for(int j=0;j<n;j++){
                int p1=INT_MAX;
                int p2=INT_MAX;
                int p3=INT_MAX;
                if(j>0)p1=dp[i-1][j-1];
                p2=dp[i-1][j];
                if(j+1<n)p3=dp[i-1][j+1];
                dp[i][j]=matrix[i][j]+min(p1,min(p2,p3));
            }
        }
        int ans=INT_MAX;
        for(int i=0;i<n;i++){
                if(dp[n-1][i]<ans)ans=dp[n-1][i];
        }
        return ans;

    }
};