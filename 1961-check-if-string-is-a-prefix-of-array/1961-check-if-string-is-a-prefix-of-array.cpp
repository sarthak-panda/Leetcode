class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int tw=words.size();
        int idx=0;
        int sl=s.size();
        for(int i=0;i<tw;i++){
            for(int j=0;j<words[i].size();j++){
                if(s[idx]!=words[i][j]) return false;
                idx++;
                if(idx==sl) return (j==(words[i].size()-1));
            }
        }
        return false;
    }
};