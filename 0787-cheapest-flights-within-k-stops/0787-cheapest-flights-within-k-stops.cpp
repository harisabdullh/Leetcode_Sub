class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        //at most k stops directly 1 stop 2 3...k stops we can take
        int m=flights.size();
        vector<vector<pair<int,int>>>adj(n);
        for(int i=0;i<m;i++){
            adj[flights[i][0]].push_back({flights[i][1],flights[i][2]});
            //no need to add vice versa bcoz this is not undirected graph
        }
        queue<pair<int,pair<int,int>>>pq;
        pq.push({0,{src,0}});  // stops, node , cost
        vector<int>cos(n,1e9);
        cos[src]=0;
        while(!pq.empty()){
            int cost=pq.front().second.second;
            int kbr=pq.front().first;
            int locn=pq.front().second.first;
          
            pq.pop();
            for(auto it:adj[locn]){
                if(kbr<k || (kbr==k && it.first==dst)){ //idhr bas kbr<=k or kbr==k+1 likha tha , dry run me pakad //liya
                    if(it.second+cost<cos[it.first]){
                    pq.push({kbr+1,{it.first,it.second+cost}});
                    cos[it.first]=cost+it.second;

                    }
                }
                // else if(kbr==k+1 && it.first==dst){
                //     if(it.second+)
                //     pq.push({kbr+1,{it.first,it.second+cost}});
                //     cos[it.first]=cost+it.second;

                // }
            }
        }
        if(cos[dst]==1e9)return -1;
        return cos[dst];

    }
};