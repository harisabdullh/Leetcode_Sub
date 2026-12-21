class Solution {
public:
    int rob(vector<int>& nums) {
        //circular form me arrangd=ed hai
        int n=nums.size();
        if(n==1)return nums[0];
        //define two things , case 1 choose the first home 
        //and do sum till last -1
        //choose second home , sum till last;
        int pre1=nums[0];
        int pre2=0;
        //we choose the first house;
        for(int i=1;i<n-1;i++){
            int pick=nums[i]+pre2;
            int notpick=0+pre1;
            int cur=max(pick,notpick);
            pre2=pre1;
            pre1=cur;
        }
        //dont choose the first idxl
        int p1=nums[1];
        int p2=0;
        for(int i=2;i<n;i++){
            int p=nums[i]+p2;
            int np=0+p1;
            int curidx=max(p,np);
            p2=p1;
            p1=curidx;
        }
        return max(p1,pre1);
    }
};
//TC --O(2N);
// SC--O(1)