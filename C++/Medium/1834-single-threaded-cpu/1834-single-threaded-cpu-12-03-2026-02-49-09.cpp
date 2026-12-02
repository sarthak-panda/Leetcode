typedef array<int,2> a2;
typedef array<int,3> a3;
typedef long long ll;

class Solution {
public:
    vector<int> getOrder(vector<vector<int>>& tasks) {
        int n=tasks.size();
        priority_queue<a3,vector<a3>,greater<a3>>pq;
        vector<a3>v(n);
        for(int i=0;i<n;i++){
            v[i]={tasks[i][0],tasks[i][1],i};
        }
        sort(v.begin(),v.end());
        int progress=0;
        vector<int>res={};
        pq.push({v[0][1],v[0][2],0});
        ll curr_starting=v[0][0];
        while(res.size()<n){
            if(pq.empty()){//this happens when start+end does not overlap further
                progress++;
                curr_starting=max(curr_starting,(ll)v[progress][0]);
                pq.push({v[progress][1],v[progress][2],progress});
            }
            ll end_timing=curr_starting+(pq.top())[0];
            curr_starting=max(curr_starting,end_timing);
            res.push_back((pq.top())[1]);
            pq.pop();
            auto it=upper_bound(v.begin(),v.end(),end_timing,[](const int&x,const auto&a){
                return a[0]>x;
            });
            int it_d=distance(v.begin(),it);
            it_d--;
            for(int i=progress+1;i<=it_d;i++){
                pq.push({v[i][1],v[i][2],i});
            }
            progress=max(progress,it_d);
        }
        return res;
    } 
};