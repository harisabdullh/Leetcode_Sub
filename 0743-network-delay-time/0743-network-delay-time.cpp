class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int,int>>>adj(n+1);
        for(int i=0;i<times.size();i++){
            adj[times[i][0]].push_back({times[i][1],times[i][2]});

        }
        //noww we have the adjaccenct list
        vector<int>dist(n+1,1e9);
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
        dist[k]=0;
        pq.push({0,k});
        while(!pq.empty()){
            int node=pq.top().second;
            int d=pq.top().first;
            pq.pop();
            for(auto it:adj[node]){
                if(it.second+d<dist[it.first]){
                    dist[it.first]=it.second+d;
                    pq.push({it.second+d,it.first});
                }
            }
        }
        int maxi=-1;
        for(int i=1;i<=n;i++){
            maxi=max(maxi,dist[i]);
        }
        if(maxi==1e9)return -1;
        return maxi;

    }
};