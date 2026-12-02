class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& pre) {
        //create adjacency list first
         // detect a cycle , if there is a cycle then return false  , else return true
        int V=numCourses;
        vector<int>indegree(V,0);
        //we are given a adjacency list we can say
        // indegree bole to kitne usko incoming edges hai
        for(int i=0;i<pre.size();i++){
            indegree[pre[i][0]]++;
        }
        //i think we need a adjacency list
        vector<vector<int>>adj(V);
        for(int i=0;i<pre.size();i++){
            adj[pre[i][1]].push_back(pre[i][0]);
        }
        //now we have a adjacency list

        queue<int>q;
        for(int i=0;i<V;i++){
            if(indegree[i]==0)q.push(i);
        }
        vector<int>topo;
        while(!q.empty()){
            int x=q.front();
            topo.push_back(x);
            q.pop();
            for(auto it: adj[x]){
                indegree[it]--;
                if(indegree[it]==0)q.push(it);
            }
        }
        if(topo.size()==V)return topo; // no cycle
        return {};
        


    }
};