class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n=grid.size();
        priority_queue<pair<int,pair<int,int>>,vector<pair<int,pair<int,int>>>,greater<pair<int,pair<int,int>>>>pq;
        if(grid[0][0]==1)return -1;
        pq.push({0,{0,0}});
        vector<vector<int>>vis(n,vector<int>(n,0));
        vis[0][0]=1;

        while(!pq.empty()){
            int r=pq.top().second.first;
            int c=pq.top().second.second;
            int d=pq.top().first;
            pq.pop();
            if(r==n-1 && c==n-1)return d+1;
            int delr[8]={-1,-1,0,1,1,1,0,-1};
            int delc[8]={0,1,1,1,0,-1,-1,-1};
            for(int i=0;i<8;i++){
                int cr=delr[i]+r;
                int cc=delc[i]+c;

                if(cr>=0 && cr<n && cc>=0 && cc<n && !vis[cr][cc] && grid[cr][cc]==0){
                    vis[cr][cc]=1;
                    pq.push({d+1,{cr,cc}});
                }
            }
       }
        return -1;

    }
};