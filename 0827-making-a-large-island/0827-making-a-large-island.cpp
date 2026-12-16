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
    int largestIsland(vector<vector<int>>& grid) {
        int n=grid.size();
        //to return the size of the largest island
        //define a 2d disjoint set
        DisjointSet ds(n*n);
        //connect all the components
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(grid[i][j]==1){
                    //we need to connect it to adjacents
                    int cell=i*n+j;
                    int up=cell-n;
                    int dn=cell+n;
                    int l=cell-1;
                    int r=cell+1;
                    //checck is it valid 
                    if(up>=0 && i>=0 && grid[i-1][j]==1 && ds.findParent(up)!=ds.findParent(cell) ){ //dono ke parents alag hain to connect krenge
                    ds.unionBySize(cell,up);

                    }
                    if(dn<n*n && i+1<n && grid[i+1][j]==1 && ds.findParent(dn)!=ds.findParent(cell)){
                        ds.unionBySize(cell,dn);
                    }
                    if(l>=0 && j-1>=0 && grid[i][j-1]==1 && ds.findParent(l)!=ds.findParent(cell)){
                        ds.unionBySize(cell,l);
                    }
                    if(r<n*n && j+1<n && grid[i][j+1]==1 && ds.findParent(r)!=ds.findParent(cell)){
                        ds.unionBySize(cell,r);
                    }
                }
            }
        }
        //now we have onnected all the components 
        int ans=0;
        //now iterate anf if we find a zero we will do a check there
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(grid[i][j]==0){
                    //put neighbours in the set;
                    set<int>st;
                    int cell=i*n+j;
                    int up=cell-n;
                    int dn=cell+n;
                    int l=cell-1;
                    int r=cell+1;
                    //check insert parent
                    //correct ... i am adding neighbours whose value is zero also in the set , which are
                    //contributing 1 as intials size is 1 for all elements
                    if(i-1>=0 && up>=0 && grid[i-1][j]==1){
                        st.insert(ds.findParent(up));
                    }
                    if(dn<n*n && i+1<n && grid[i+1][j]==1){
                        st.insert(ds.findParent(dn));
                    }
                    if(l>=0 && j-1>=0 && grid[i][j-1]==1){
                        st.insert(ds.findParent(l));
                    }
                    if(r<n*n && j+1<n && grid[i][j+1]==1){
                        st.insert(ds.findParent(r));
                    }
                    int sum=1;//khudka pehle h +1 krdiya
                    for(auto it :st){
                        
                        sum+=ds.getSize(it);
                    }
                    ans=max(ans,sum);
                }
            }
        }
        for(int i=0;i<n*n;i++){  //if the grid contains only one
    ans=max(ans,ds.getSize(i));
}
        return ans;
        
    }
};