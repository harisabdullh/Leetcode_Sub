class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<pair<int,int>>>adj(n);
        for(int i=0;i<edges.size();i++){
            adj[edges[i][0]].push_back({edges[i][1],edges[i][2]});
            adj[edges[i][1]].push_back({edges[i][0],edges[i][2]});
        }
        //now we have the adjacency list
        //to return a city from which we can reach minimum number of city at a max distance of thershold
        vector<vector<int>>city(n);
        for(int i=0;i<n;i++){
            //city x se kahan kahan tk pahonch paynge
            vector<int>dist(n,1e9);
            dist[i]=0;

           priority_queue<
                pair<int,int>,
                vector<pair<int,int>>,
                greater<pair<int,int>>
            > q;
            q.push({0,i});//distance , node
            while(!q.empty()){
                int dis=q.top().first;
                int nod=q.top().second;
                q.pop();
                for(auto it:adj[nod]){
                    if(dis+it.second<dist[it.first] && dis+it.second<=distanceThreshold){
                        dist[it.first]=dis+it.second;
                        q.push({dis+it.second,it.first});
                        // city[i].push_back(it.first);
                    }
                }
            }
            for(int j=0;j<n;j++){
                if(dist[j]<=distanceThreshold && j!=i){
                    city[i].push_back(dist[j]);
                }
            }

        }
        for(int i=n-1;i>=0;i--){
            for(int j=0;j<city[i].size();j++){
                cout<<city[i][j];
            }
            cout<<'\n';
        }
        //now find minimum in city;
        int ans=INT_MAX;
        int idx=n-1;
        for(int i=n-1;i>=0;i--){
            if(city[i].size()<ans){
                ans=city[i].size();
                idx=i;
            }
        }
        return idx;
        

    }
};