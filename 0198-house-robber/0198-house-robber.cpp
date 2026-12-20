class Solution {
public:
int solve(vector<int>nums, int idx,vector<int>&dp){
    if(idx>=nums.size())return 0;
    if(dp[idx]!=-1)return dp[idx];
    int left=solve(nums,idx+2,dp)+nums[idx]; //take it so we cant take the next
    int right=solve(nums,idx+1,dp)+0;   // leave it so we can take the next also
    return dp[idx]=max(left,right);
}
    int rob(vector<int>& nums) {
       //we need tp try all combinations.. recursion i would say 
    // return solve(nums,0);
    int n=nums.size();
    //the solution is running , lets convert it into dp
        
    vector<int>dp(n,-1);
    return solve(nums,0,dp);
    //dp solution TC-O(N)   and sc-O(2n);
    

       
    }
    
};