// class Solution {
// public:
//     vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
//          int m=wordList.size();
//          vector<vector<string>>ans;
//         queue<pair<string,int>>q;
//         queue<pair<string,int>>q2;
//         unordered_set<string>st(wordList.begin(),wordList.end());
//         q.push({beginWord,1});
     
//         q2.push({beginWord,1});
//         //mark it as visited as we push soemthing in queue
//         st.erase(beginWord);
//         int prev=1;
//         int maxcnt=1;
//         int count=1;
//         while(!q.empty()){
//             string word=q.front().first;
//             int n=word.size();
//             int steps=q.front().second;
//             if(prev==steps){count++;maxcnt=max(maxcnt,count);}
//             else {prev=steps;count=1;}
//             if(word==endWord){break;}
            
//             q.pop();
//             for(int i=0;i<n;i++){
//                 char original=word[i];
//                 for(char j='a';j<='z';j++){
//                     word[i]=j;
//                     if(st.find(word)!=st.end()){
//                         st.erase(word);
//                         q.push({word,steps+1});
//                         q2.push({word,steps+1});
//                     }

//                 }
//                 word[i]=original; // wapas se uko wahi bana do
//             }
//         }
//         if(q.front()!=endWord)return {{}};

        
//         vector<vector<string>>ans(maxcnt);
//         queue<pair<string,int>>q3=q2;
//         int p=q3.front().second;

//         while(!q3.empty()){
//             string tem=q3.front().first;

//             for(int i=0;i<maxcn;i++){
//                 ans[i].push_back(temp);
//             }
//         }
       

//     }
// };

class Solution {
public:

    void dfs(string word, string beginWord,
             unordered_map<string, vector<string>>& parent,
             vector<string>& path,
             vector<vector<string>>& ans) {

        if(word == beginWord) {
            vector<string> temp = path;
            reverse(temp.begin(), temp.end());
            ans.push_back(temp);
            return;
        }

        for(auto it : parent[word]) {
            path.push_back(it);

            dfs(it, beginWord, parent, path, ans);

            path.pop_back();
        }
    }

    vector<vector<string>> findLadders(
        string beginWord,
        string endWord,
        vector<string>& wordList) {

        vector<vector<string>> ans;

        unordered_set<string> st(wordList.begin(), wordList.end());

        if(st.find(endWord) == st.end()) return ans;

        queue<string> q;
        q.push(beginWord);

        st.erase(beginWord);

        unordered_map<string, vector<string>> parent;

        bool found = false;

        // BFS
        while(!q.empty() && !found) {

            int sz = q.size();

            unordered_set<string> used;

            for(int k = 0; k < sz; k++) {

                string word = q.front();
                q.pop();

                string original = word;

                for(int i = 0; i < word.size(); i++) {

                    char ch = word[i];

                    for(char c = 'a'; c <= 'z'; c++) {

                        word[i] = c;

                        if(st.find(word) != st.end()) {

                            parent[word].push_back(original);

                            used.insert(word);

                            if(word == endWord) {
                                found = true;
                            }
                        }
                    }

                    word[i] = ch;
                }
            }

            // Remove words only after processing the entire level
            for(auto it : used) {
                st.erase(it);
                q.push(it);
            }
        }

        // DFS to construct all shortest paths
        if(found) {
            vector<string> path;
            path.push_back(endWord);

            dfs(endWord, beginWord, parent, path, ans);
        }

        return ans;
    }
};
