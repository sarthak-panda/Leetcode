typedef long long ll;
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        ll s=accumulate(nums.begin(),nums.end(),0LL);
        ll ps=0,md=LLONG_MAX;int n=nums.size(),res=-1;
        for(int i=0;i<n;i++){
            ps+=nums[i];
            ll la=ps/(i+1),ra=(i==n-1)?0:(s-ps)/(n-i-1);
            int cd=abs(la-ra);
            if(cd<md) md=cd,res=i;
            else continue;
            //cout<<ps<<" "<<la<<" "<<s-ps<<" "<<n-i-1<<" "<<ra<<" "<<cd<<endl;
        }
        return res;
    }
};