class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n=s.size(),m=sub.size();
        unordered_map<char,unordered_set<char>>mp;
        for(const auto&v:mappings){
            mp[v[0]].insert(v[1]);
        }
        for(int i=0;i<=n-m;i++){
            bool found=true;
            for(int j=0;j<m;j++){
                if(s[i+j]!=sub[j] && !(mp.count(sub[j]) && mp[sub[j]].count(s[i+j]))){
                    found=false;
                    break;
                }
            }
            if(found) return true;
        }
        return false;
    }
};