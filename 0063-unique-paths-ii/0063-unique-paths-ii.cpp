class Solution {
public:
//MEMOIZATION
int count(vector<vector<int>>grid,int r,int c,int m, int n,vector<vector<int>>&dp){
    if(r==m-1 && c==n-1)return 1;
    if(r>=m || c>=n)return 0;
    if(dp[r][c]!=-1){return dp[r][c];}
    int p1=0;
    int p2=0;
    if(r+1<m && grid[r+1][c]!=1)p1=count(grid,r+1,c,m,n,dp);
    if(c+1<n && grid[r][c+1]!=1)p2=count(grid,r,c+1,m,n,dp);
    return dp[r][c]=p1+p2;

}
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        int m=obstacleGrid.size();
        int n=obstacleGrid[0].size();
        vector<vector<int>>dp(m,vector<int>(n,-1));
        // return count(obstacleGrid,0,0,m,n,dp);
        //THIS WAS MEMOIZATION

        //NOW... TABULATION

        // bottom to top
        //base case
        dp[0][0]=1;
        if(obstacleGrid[0][0]==1)return 0;
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(i==0 && j==0)continue;
                int p1=0;
                int p2=0;
                if(i>0){p1=dp[i-1][j];

                }
                if(j>0)p2=dp[i][j-1];

            if(obstacleGrid[i][j]==1){
                dp[i][j]=0;
            }
            else{
                dp[i][j]=p1+p2;
            }
            }
        }
        return dp[m-1][n-1];


    }
};