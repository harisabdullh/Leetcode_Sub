#include<bits/stdc++.h>
class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int m=heights.size();
        int n=heights[0].size();
        priority_queue<pair<int,pair<int,int>>,vector<pair<int,pair<int,int>>>,greater<pair<int,pair<int,int>>>>pq;
        int maxeff=0;
        vector<vector<int>>diff(m,vector<int>(n,1e9));
        pq.push({0,{0,0}});
        diff[0][0]=0;
        while(!pq.empty()){
            int r=pq.top().second.first;
            int c=pq.top().second.second;
            int d=pq.top().first;
            pq.pop();
            // if(r==m-1 && c==n-1)return d;
            //check in four direction
            int delr[4]={-1,0,+1,0};
            int delc[4]={0,+1,0,-1};
            for(int i=0;i<4;i++){
                int cr=r+delr[i];
                int cc=c+delc[i];
                if(cr>=0 && cr<m && cc>=0 && cc<n){
                    int neweff=max(abs(heights[r][c]-heights[cr][cc]),d);
                    if(neweff<diff[cr][cc]){
                        diff[cr][cc]=neweff;
                        pq.push({neweff,{cr,cc}});
                    }
                    
                }
            }


        }
       
        return diff[m-1][n-1];


    }
};