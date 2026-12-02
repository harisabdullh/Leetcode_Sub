class Solution {
public:
 vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n=graph.size();
        //we are given a adjacency list
        vector<int>ans;
     
        //BFS approach
        //indegree
        vector<int>indegree(n,0);
        //first reverse the graph
        vector<vector<int>>revgraph(n);
        for(int i=0;i<n;i++){
            for(int j=0;j<graph[i].size();j++){
                revgraph[graph[i][j]].push_back(i);
            }
        }
        queue<int>q;
        // for(int i=0;i<n;i++){
        //     for(int j=0;j<revgraph[i].size();j++){
        //         cout<<revgraph[i][j]<<" ";
        //     }
        //     cout<<'\n';
        // }
        //indegreee
        //jiska indegree zero hoga usko queue me push krdo
        // indegree zero jab hoga jab uska koi neighbour nahi hoga
        for(int i=0;i<revgraph.size();i++){
            for(int j=0;j<revgraph[i].size();j++){
                indegree[revgraph[i][j]]++;
            }

        }
        for(int i=0;i<n;i++){
            if(indegree[i]==0)q.push(i);
        }
        while(!q.empty()){
            int x=q.front();
            q.pop();
            for(auto it: revgraph[x]){
             indegree[it]--;
             if(indegree[it]==0){
                q.push(it);
             }
            }
            ans.push_back(x);
        }
        sort(ans.begin(),ans.end());
        return ans;

    }



//DFS approach
  bool issafe(vector<vector<int>>& graph, int node, vector<int>& vis) {

        if(vis[node] == 1) return false; // Cycle detected

        if(vis[node] == 2) return true;  // Already safe

        if(vis[node] == 3) return false; // Already unsafe

        vis[node] = 1;

        for(auto it : graph[node]) {

            if(!issafe(graph, it, vis)) {
                vis[node] = 3;
                return false;
            }
        }

        vis[node] = 2;
        return true;
    }
    // vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
    //     int n=graph.size();
    //     //we are given a adjacency list
    //     vector<int>vis(n,0);
    //     vector<int>ans;
     
    //     for(int i=0;i<n;i++){
    //         if(issafe(graph,i,vis)){
    //             ans.push_back(i);
    //         }
    //     }
    //     sort(ans.begin(),ans.end());
    //     return ans;

    // }
};