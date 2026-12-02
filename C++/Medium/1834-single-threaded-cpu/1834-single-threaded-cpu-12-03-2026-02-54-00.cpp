class Solution {
public:
    vector<int> getOrder(vector<vector<int>>& tasks) {
        int n = tasks.size();

        vector<array<int,3>> v(n);
        for(int i=0;i<n;i++)
            v[i] = {tasks[i][0], tasks[i][1], i};

        sort(v.begin(), v.end());

        // {processingTime, originalIndex}
        priority_queue<pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>> pq;

        vector<int> res;
        long long time = 0;
        int i = 0;

        while(i<n || !pq.empty()) {

            // CPU is idle: jump to next task's arrival.
            if(pq.empty())
                time = max(time, (long long)v[i][0]);

            // Add all tasks available at current time.
            while(i<n && v[i][0]<=time) {
                pq.push({v[i][1], v[i][2]});
                i++;
            }

            // Execute the task with minimum processing time.
            auto [duration, idx] = pq.top();
            pq.pop();

            res.push_back(idx);
            time += duration;
        }

        return res;
    }
};