class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        //start is (0,0)
        //minimum time in which we can reach (n-1,n-1)
        int n=grid.size();
        int maxtime=0;
        priority_queue<pair<int,pair<int,int>>,
        vector<pair<int,pair<int,int>>>,
        greater<pair<int,pair<int,int>>>>pq;
        pq.push({grid[0][0],{0,0}});
        vector<vector<int>>vis(n,vector<int>(n,0));
        vis[0][0]=1;
        while(!pq.empty()){
            int t=pq.top().first;
            int r=pq.top().second.first;
            int c=pq.top().second.second;
            vis[r][c]=1;
            maxtime=max(maxtime,t);
            if(r==n-1 && c==n-1)return maxtime;
            pq.pop();
            int delr[4]={-1,0,1,0};
            int delc[4]={0,1,0,-1};
            for(int i=0;i<4;i++){
                int cr=delr[i]+r;
                int cc=delc[i]+c;
                if(cr>=0 && cr<n && cc<n && cc>=0 && !vis[cr][cc]){
                    pq.push({grid[cr][cc],{cr,cc}});
                    vis[cr][cc]=1;
                }
            }
        }
        return maxtime;

    }
};