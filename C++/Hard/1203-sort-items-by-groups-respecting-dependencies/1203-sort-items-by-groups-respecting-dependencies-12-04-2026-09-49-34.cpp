void build_topo_order(int n,const vector<vector<int>>& adj,vector<int>& indeg, vector<int>&res){
    queue<int>q;
    for(int i=0;i<n;i++){
        if(indeg[i]==0) q.push(i);
    }
    while(!q.empty()){
        int c=q.front();
        q.pop();
        res.push_back(c);
        for(auto&neigh:adj[c]){
            indeg[neigh]--;
            if(indeg[neigh]==0){
                q.push(neigh);
            }
        }
    }
}

class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        //build group graph and group indegrees
        //max  number of groups can be n only
        //for group id's -1 we will start allocating groups from n-1 down to 0
        int missing_group_id=n-1;
        for(int i=0;i<n;i++){
            if(group[i]==-1) group[i]=missing_group_id,missing_group_id--;
        }
        vector<vector<int>>group_adj(n);
        vector<int>group_indeg(n,0);
        //build item graph and item indegrees
        vector<vector<int>>item_adj(n);
        vector<int>item_indeg(n,0);
        for(int i=0;i<n;i++){
            for(int j=0;j<beforeItems[i].size();j++){
                item_adj[beforeItems[i][j]].push_back(i);
                int grp_id_pre=group[beforeItems[i][j]];
                int grp_id_succ=group[i];
                if(grp_id_pre!=grp_id_succ){
                    group_adj[grp_id_pre].push_back(grp_id_succ);
                    group_indeg[grp_id_succ]++;
                }
            }
            item_indeg[i]+=beforeItems[i].size();
        }
        vector<int>item_order; item_order.reserve(n);
        vector<int>group_order; group_order.reserve(n);
        // if there were some cyclews the topo list
        // will not cover all of length and no 
        // waay to follow before items order
        build_topo_order(n,item_adj,item_indeg,item_order);
        if(item_order.size()<n) return {};
        build_topo_order(n,group_adj,group_indeg,group_order);
        if(group_order.size()<n) return {};
        //iterate item order and append in group ordering fashion (mik video)
        vector<vector<int>>per_group_items(n);
        for(auto&item:item_order){
            per_group_items[group[item]].push_back(item);
        }
        vector<int>res; res.reserve(n);
        for(auto&group: group_order){
            for(auto&x: per_group_items[group]){
                res.push_back(x);
            }
        }
        return res;
        //reflect: item order was useful only for mainting order within group, that group order delibrately missed
    }
};