class Solution {
public:

int count(vector<vector<int>>& tri,int h, int r, int c,vector<vector<int>>& dp){
    //we can move to either i or i+1 th to the next row
    if(r>=h || c>=tri[r].size())return 0;
    if(dp[r][c]!=INT_MIN)return dp[r][c];
    int p1=INT_MAX;
    int p2=INT_MAX;
    return dp[r][c]=tri[r][c]+min(count(tri,h,r+1,c,dp),count(tri,h,r+1,c+1,dp));

}
    int minimumTotal(vector<vector<int>>& triangle) {
        int h=triangle.size();
       
        vector<vector<int>>dp=triangle;
        for(int i=0;i<h;i++){
            for(int j=0;j<triangle[i].size();j++){
                dp[i][j]=INT_MIN;
            }
        }
       
        // return dp[0][0];
        //writing tabulation
        for(int i=0;i<h;i++){
            dp[h-1][i]=triangle[h-1][i];
        }
        for(int i=h-2;i>=0;i--){
            for(int j=0;j<=i;j++){
                int up=dp[i+1][j];
                int dg=dp[i+1][j+1];
                dp[i][j]=triangle[i][j]+min(up,dg);
            }
        }
        return dp[0][0];
    }
};