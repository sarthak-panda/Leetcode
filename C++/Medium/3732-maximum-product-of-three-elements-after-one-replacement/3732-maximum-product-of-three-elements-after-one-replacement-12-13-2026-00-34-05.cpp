typedef long long ll;
const ll maxi=100000;
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n=nums.size();
        sort(nums.begin(),nums.end());
        ll p1=1LL*nums[n-1]*nums[n-2];
        ll p2=1LL*nums[0]*nums[1];
        ll p3=1LL*nums[0]*nums[n-1];
        return max({p1*maxi,p2*maxi,-1LL*p3*maxi});
    }
};