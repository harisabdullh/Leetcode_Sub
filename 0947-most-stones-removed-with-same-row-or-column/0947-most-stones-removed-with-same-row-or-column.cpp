class DisjointSet {

private:

    vector<int> parent;
    vector<int> rankValue;
    vector<int> sizeValue;

public:

    DisjointSet(int n) {

        parent.resize(n + 1);
        rankValue.assign(n + 1, 0);
        sizeValue.assign(n + 1, 1);

        for (int node = 1; node <= n; node++) {
            parent[node] = node;
        }
    }

    int findParent(int node) {

        if (parent[node] == node) {
            return node;
        }

        parent[node] = findParent(parent[node]);

        return parent[node];
    }

    void unionByRank(int u, int v) {

        int rootU = findParent(u);
        int rootV = findParent(v);

        if (rootU == rootV) return;

        if (rankValue[rootU] < rankValue[rootV]) {
            swap(rootU, rootV);
        }

        parent[rootV] = rootU;

        if (rankValue[rootU] == rankValue[rootV]) {
            rankValue[rootU]++;
        }
    }

    void unionBySize(int u, int v) {

        int rootU = findParent(u);
        int rootV = findParent(v);

        if (rootU == rootV) return;

        if (sizeValue[rootU] < sizeValue[rootV]) {
            swap(rootU, rootV);
        }

        parent[rootV] = rootU;

        sizeValue[rootU] += sizeValue[rootV];
    }

    bool find(int u, int v) {
        return findParent(u) == findParent(v);
    }

    // Returns the size of the component containing node.
    int getSize(int node) {
        return sizeValue[findParent(node)];
    }

};



class Solution {
public:
    int removeStones(vector<vector<int>>& stones) {
        //we can remove a stone if it is in the row or column of the other stone
        int n=stones.size();
        //we dont know the size of grid so we will first identify it
        int maxr=0;
        int maxc=0;
        for(int i=0;i<stones.size();i++){
            if(stones[i][0]>maxr)maxr=stones[i][0];
            if(stones[i][1]>maxc)maxc=stones[i][1];
        }
        //now we have the dimensions
        DisjointSet ds(maxr+maxc+2);
        //now we need to connect the components
        for(int i=0;i<n;i++){
            int r=stones[i][0];
            int c=stones[i][1]+maxr+1;
            ds.unionBySize(r,c);

        }
        int comp=0;
        for(int i=0;i<maxr+maxc+2;i++){
            if(i==ds.findParent(i) && ds.getSize(i)!=1){
                comp++;
            }
        }
        return n-comp;


    }
};