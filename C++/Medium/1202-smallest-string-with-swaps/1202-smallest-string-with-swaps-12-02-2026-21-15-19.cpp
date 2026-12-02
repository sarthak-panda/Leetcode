struct DSU{
    vector<int>parent,rank;
    vector<array<int,26>>g_freq;
    DSU(int n,string&s):parent(n,0),rank(n,0),g_freq(n){
        iota(parent.begin(),parent.end(),0);
        for(int i=0;i<n;i++){
            g_freq[i][s[i]-'a']+=1;
        }
    }
    int find(int x){
        if(x!=parent[x]) parent[x]=find(parent[x]);
        return parent[x];
    }
    bool unite(int  x,int y){
        x=find(x),y=find(y);
        if(x==y) return false;
        if(rank[y]>rank[x]) swap(x,y);
        parent[y]=x;
        for(int i=0;i<26;i++){
            g_freq[x][i]+=g_freq[y][i];
        }
        if(rank[x]==rank[y]) rank[x]++;
        return true;
    }
};
class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n=s.size();
        DSU d(n,s);
        int l=pairs.size();
        for(int i=0;i<l;i++){
            d.unite(pairs[i][0],pairs[i][1]);
        }
        //all the elements with same parent are in saame group
        vector<int>ptrs(n,0);
        for(int i=0;i<n;i++){
            int grp_id=d.find(i);
            int curr_ptr_of_grp=ptrs[grp_id];
            while(d.g_freq[grp_id][curr_ptr_of_grp]==0){
                curr_ptr_of_grp++;
            }
            char c=(curr_ptr_of_grp+'a');
            d.g_freq[grp_id][curr_ptr_of_grp]--;
            s[i]=c; ptrs[grp_id]=curr_ptr_of_grp;
        }
        return s;
    }
};