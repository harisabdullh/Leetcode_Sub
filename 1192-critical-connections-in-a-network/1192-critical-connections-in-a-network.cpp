class Solution {
public:
        int timer=1;
void dfs(int node, int parent, vector<vector<int>>&adj,vector<int>&vis,vector<int>&tin ,vector<int>&low,vector<vector<int>>&bridges){
    vis[node]=1;
    tin[node]=timer;
    low[node]=timer;
    timer++;
    for(auto it: adj[node]){
        if(it==parent)continue;
        if(!vis[it]){
            //it is not visited
            dfs(it,node,adj,vis,tin,low,bridges);
            //wapas aane ke baad isko lowest time assaing krdo
            low[node]=min(low[it],low[node]);
            //can this node---it be a bridge
            //so
            if(low[it]>tin[node]){
                //you cannot reach the current node
                //we have a bridge
                bridges.push_back({it,node});
            }
        }
        else{
            //already visited
            low[node]=min(low[it],low[node]);
            }
        }
    

}
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        //we need to return the edge between connected components i would say
        //kosaraju was for directed graphs yaar ... if we reverse the edges , dosent matter :(

        vector<vector<int>>adj(n);
        for(int i=0;i<connections.size();i++){
            adj[connections[i][0]].push_back(connections[i][1]);
            adj[connections[i][1]].push_back(connections[i][0]);
        }
        vector<int>vis(n,0);
        vector<int>tin(n);
        vector<int>low(n);
        vector<vector<int>>bridges;
        dfs(0,-1,adj,vis,tin,low,bridges);
        return bridges;
    }
};