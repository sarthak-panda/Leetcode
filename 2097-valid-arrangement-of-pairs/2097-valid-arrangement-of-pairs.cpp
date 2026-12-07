class Solution {
public:
    void dfs(int u,vector<vector<int>>&adj,vector<int>&res){
        int s=adj[u].size();
        for(int i=s-1;i>=0;i--){
            int v=adj[u].back();
            adj[u].pop_back();
            dfs(v,adj,res);
        }
        res.push_back(u);
    } 
    void dfs_iter(int u,vector<vector<int>>&adj,vector<int>&res){
        stack<int>stk;
        stk.push(u);
        while(!stk.empty()){
            int c=stk.top();
            if(adj[c].size()>0){
                int n=adj[c].back();
                adj[c].pop_back();
                stk.push(n);
            }else{
                stk.pop();
                res.push_back(c);
            }
        }
    } 
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        //EP always exits in this directed graph
        int m=pairs.size();
        int n=m+1, id=0;
        vector<vector<int>>adj(n);
        vector<int>mp(n),outdeg(n,0),indeg(n,0);
        unordered_map<int,int>rev_mp;
        for(auto&p:pairs){
            int u=p[0],v=p[1],uid,vid;

            if(rev_mp.count(u)) uid=rev_mp[u];
            else uid=id,id++,rev_mp[u]=uid,mp[uid]=u;

            if(rev_mp.count(v)) vid=rev_mp[v];
            else vid=id,id++,rev_mp[v]=vid,mp[vid]=v;

            adj[uid].push_back(vid);
            indeg[vid]++,outdeg[uid]++;
        }
        
        int start_id=0;//default if it is EC u can start from anywhere
        //search for only feasible start in case of EP
        for(int i=0;i<n;i++){
            if(outdeg[i]-indeg[i]==1){
                start_id=i;
                break;
            }
        }

        //now just do a dfs and keep removing visited edges
        vector<int>ep;ep.reserve(n);
        dfs_iter(start_id,adj,ep);
        reverse(ep.begin(),ep.end());

        vector<vector<int>>res; res.reserve(m+1);
        for(int i=0;i<ep.size()-1;i++){
            res.push_back({mp[ep[i]],mp[ep[i+1]]});
        }

        return res;
    }
};