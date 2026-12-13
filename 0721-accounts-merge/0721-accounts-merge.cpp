class DisjointSet {

private:

    vector<int> parent;

    vector<int> rankValue;

public:

    // Initializes one independent set for every node.

    DisjointSet(int n) {

        parent.resize(n + 1);

        rankValue.assign(n + 1, 0);

        // Make every node its own parent.

        for (int node = 1; node <= n; node++) {

            parent[node] = node;

        }

    }

    // Returns the representative using path compression.

    int findParent(int node) {

        // Base case: node is its own representative.

        if (parent[node] == node) {

            return node;

        }

        // Compress the path while finding the representative.

        parent[node] = findParent(parent[node]);

        return parent[node];

    }

    // Merges two sets using rank balancing.

    void unionByRank(int u, int v) {

        int rootU = findParent(u);

        int rootV = findParent(v);

        // Same representative means both nodes are already connected.

        if (rootU == rootV) {

            return;

        }

        // Keep the higher-rank root as the parent.

        if (rankValue[rootU] < rankValue[rootV]) {

            swap(rootU, rootV);

        }

        // Attach the lower-rank root to the higher-rank root.

        parent[rootV] = rootU;

        // Increase rank only when both ranks are equal.

        if (rankValue[rootU] == rankValue[rootV]) {

            rankValue[rootU]++;

        }

    }

    // Checks whether two nodes share one set.

    bool find(int u, int v) {

        return findParent(u) == findParent(v);

    }

};

class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        //intitally we iterated and made a mapping of things
        int n=accounts.size();
        DisjointSet ds(n);
        unordered_map<string,int>mapmailnode;
        for(int i=0;i<n;i++){
            for(int j=1;j<accounts[i].size();j++){
                string str=accounts[i][j];
                if(mapmailnode.find(str)==mapmailnode.end()){ //means we cant find it
                mapmailnode[str]=i; //then we put it there
                }
                else{
                    //pehle wo mail hamko dikh chuka hai
                    // so us bande ka mapping pehle wale se krdenge like 3 ka 1 parent
                    ds.unionByRank(i,mapmailnode[str]);

                }
            }
        }
        //now disjoint set created and we have the map also
        //take all this mails and put these thiings in a list;
        // and keep putting things in their ultimate parent
        vector<string>mergeMail[n];
        for(auto it: mapmailnode){
            string mail=it.first;
            int node=ds.findParent(it.second);
            mergeMail[node].push_back(mail);

        }
        //we need answer;
        vector<vector<string>>ans;
        for(int i=0;i<n;i++){
            if(mergeMail[i].size()==0)continue;
            else{
              sort(mergeMail[i].begin(),mergeMail[i].end());
              vector<string>temp;
              temp.push_back(accounts[i][0]);
              for(int j=0;j<mergeMail[i].size();j++){
                temp.push_back(mergeMail[i][j]);
              }
              ans.push_back(temp);
            }
        }
       
return ans;
    }
};