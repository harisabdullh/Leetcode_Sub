class Solution {
public:
int count(vector<vector<int>>grid,int r, int c,int m ,int n,vector<vector<int>>&dp){
    if(r>=m || c>=n)return 0;        //memoization
    if(r==m-1 &&c==n-1)return 1;
    if(dp[r][c]!=-1)return dp[r][c];
    int onew=count(grid,r+1,c,m,n,dp);
    int secw=count(grid,r,c+1,m,n,dp);
    
    return dp[r][c]=onew+secw;
} 
    int uniquePaths(int m, int n) {
        //to return the all possible paths
        vector<vector<int>>grid(m,vector<int>(n,0));
        // return count(grid,0,0,m,n); //this is the recursion method
        //optimise it
        vector<vector<int>>dp(m,vector<int>(n,0)); //agr -1 declare krraha tha to nhi hora tha , thoda dikkat aari thi
        // return count(grid,0,0,m,n,dp);
        //trying out tabulation method
        //base cases
        dp[0][0]=1;
        //function represents number of ways to reach m-1,n-1 from 0 to 0  //ways to reach 0,0 from 0,0 is 1
        //obviously
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                //no of ways at gettin dp[i][j] is ...ways of getting at dp[i-1][j] + dp[i][j-1];
                if(i>0)dp[i][j]+=dp[i-1][j];
                if(j>0)dp[i][j]+=dp[i][j-1];
            }
        }
        return dp[m-1][n-1];


        //that was tabulation method
        // we can see for calculating the i,jth element we need i-1,j th and i,j-1 th only //so we can do sort of
        //space optimaitiztion
        

    }
};