class Solution {
public:
    int strStr(string haystack, string needle) {
        int n=needle.size();
        int m=haystack.size();
        for(int i=0;i<=m-n;i++){
            string temp(haystack.begin()+i,haystack.begin()+i+n);
            if(temp==needle)return i;
        }
        return -1;
    }
};