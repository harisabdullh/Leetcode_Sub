class Solution {
public:
int f(int idx,int n,vector<int>&nums,int target,vector<vector<int>>&dp,int offset){
    // if(idx==n)return 0;
    // if(sum==target){        //this is wrong i m returning whenerv i found my target , but return after checking
    //all idxxxx
    //     return 1
    // }
    if(target + offset < 0 || target + offset >= 2*offset + 1)
        return 0;
    if(idx==n){

        if(target==0){
            return 1;
        }
        else {
            return 0;
        }
    }
    if(dp[idx][target+offset]!=-1)return dp[idx][target+offset];
    int plus=f(idx+1,n,nums,target-nums[idx],dp,offset);
    int minus=f(idx+1,n,nums,nums[idx]+target,dp,offset);
    return dp[idx][target+offset]=plus+minus;
}
    int findTargetSumWays(vector<int>& nums, int target) {
        //to return total number of expressions which concatenate to give target
        //i need to start from idx=0;
        int n=nums.size();
        
        int sum = accumulate(nums.begin(), nums.end(), 0);

        if(abs(target) > sum) return 0;

        vector<vector<int>> dp(n, vector<int>(2*sum+1, -1));

        return f(0, n, nums, target, dp, sum);
      
    }
};