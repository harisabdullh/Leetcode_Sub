class Solution {
public:
int f(int i,int j1,int j2,int r,int c,vector<vector<int>>& grid,vector<vector<vector<int>>>&dp){
    if(j1<0 || j1>=c || j2<0 ||j2>=c || i>=r)return -1e8;
    if(i==r-1){
        if(j1==j2){return grid[i][j1];}
        else{
            return grid[i][j1]+grid[i][j2];
        }
    }
    if(dp[i][j1][j2]!=-1){return dp[i][j1][j2];}
    int maxi=-1e8;
    //explore all path of both robo //write 2 for loop of complexity 9
    for( int dj1=-1;dj1<=1;dj1++){
        for(int dj2=-1;dj2<=1;dj2++){
            int value=0;
            if(j1==j2)value=grid[i][j1];
            else{
                value=grid[i][j1]+grid[i][j2];
            }
            value+=f(i+1,j1+dj1,j2+dj2,r,c,grid,dp);
            maxi=max(value,maxi);

        }
    }
    return  dp[i][j1][j2]= maxi;

}
    int cherryPickup(vector<vector<int>>& grid) {
        int row=grid.size();
        int col=grid[0].size();
        vector<vector<vector<int>>>dp(row,vector<vector<int>>(col,vector<int>(col,-1)));
        // return f(0,0,col-1,row,col,grid,dp);
        //this is runninng , now doing tabulation
        for(int j1=0;j1<col;j1++){
            for (int j2=0;j2<col;j2++){
                    if(j1==j2){
                        dp[row-1][j1][j2]=grid[row-1][j1];
                    }
                    else{

                        dp[row-1][j1][j2]=grid[row-1][j1]+grid[row-1][j2];
                    }
            }
        }

        //for any given i j1 can be 0 to col-1 and j2 will be 0 to col-1;
        for(int i=row-2;i>=0;i--){
            for(int j1=0;j1<col;j1++){
                for(int j2=0;j2<col;j2++){
                    //cope paste the recurrance thing here
                    int maxi=-1e8;
    //explore all path of both robo //write 2 for loop of complexity 9
                    for( int dj1=-1;dj1<=1;dj1++){
                        for(int dj2=-1;dj2<=1;dj2++){
                            int value=0;
                            if(j1==j2)value=grid[i][j1];
                            else{
                                value=grid[i][j1]+grid[i][j2];
                            }
                            if(j1+dj1<col && j2+dj2<col && j1+dj1>=0 && dj2+j2>=0){
                            value+=dp[i+1][j1+dj1][j2+dj2];}
                            else{
                                value+=-1e8;
                            }
                            maxi=max(value,maxi);

                        }
                    }
                    dp[i][j1][j2]= maxi;
                }
            }
        }
        
        return dp[0][0][col-1];
    }
    
};