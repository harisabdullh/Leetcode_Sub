class Solution {
public:
    int uniqueMorseRepresentations(vector<string>& words) {
        map<string,int>mpp;
        vector<string>code={".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",".--","-..-","-.--","--.."};
        int n=words.size();
        for(int i=0;i<n;i++){
            string s="";
            for(int j=0;j<words[i].size();j++){
                s+=code[words[i][j]-'a'];
            }
            mpp[s]++;
        }
        return mpp.size();
    }
};