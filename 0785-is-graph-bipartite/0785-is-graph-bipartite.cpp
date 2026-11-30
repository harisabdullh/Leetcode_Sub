class Solution {
public:
bool dfs(vector<vector<int>>graph, vector<int>&color, int node,int clr){
    color[node]=clr;
            
    for(auto it:graph[node]){
    
        if(color[it]==-1){
            // if(clr==1)clr=0;
            // else{clr=1;}
            // dfs(graph,color,it,clr);
            if(!dfs(graph,color,it,1-clr))return false;
        }
        else if(color[it]==clr)return false;
    }
    return true;
}
    bool isBipartite(vector<vector<int>>& graph) {
        int n=graph.size();
        vector<int>color(n,-1);
        for(int i=0;i<n;i++){
            if(color[i]==-1){
                if(!dfs(graph,color,i,0)){
                    return false;
                }
            }
        }
        return true;

    }
};