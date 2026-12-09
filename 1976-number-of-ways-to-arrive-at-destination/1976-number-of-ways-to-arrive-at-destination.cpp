class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        int numofways=0;
        vector<vector<pair<int,int>>>adj(n);
        for(int i=0;i<roads.size();i++){
            adj[roads[i][0]].push_back({roads[i][1],roads[i][2]});
            adj[roads[i][1]].push_back({roads[i][0],roads[i][2]}); //becoz it is undirected graph....
        }
        
        //now we have the adjacency list;
        //our goal is to reach n-1 from 0  in shortest time 
        priority_queue<pair<long long,long long>,vector<pair<long long,long long>>,greater<pair<long long,long long>>>pq;
        vector<long long>ways(n,0);
        vector<long long>dist(n,LLONG_MAX);
        ways[0]=1;
        dist[0]=0;
        pq.push({0,0});
        int modulo=(int)(1e9+7);
        while(!pq.empty()){
            long long d=pq.top().first;
            int node=pq.top().second;

            pq.pop();
            for(auto it :adj[node]){
                if(d+it.second<dist[it.first]){
                    dist[it.first]=d+it.second;
                    pq.push({d+it.second,it.first});
                    ways[it.first]=ways[node]%(modulo); //idhr me plus krdiya tha to galat aara tha
                }
                else if(d+it.second==dist[it.first]){
                    ways[it.first]=(ways[it.first]+ways[node])%(modulo);
                }
            }
        }     
        return ways[n-1]%(modulo);   
      
    }
};