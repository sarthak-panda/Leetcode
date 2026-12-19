class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n=nums.size();
        //extending by len 1
        int result=3,len=2;
        for(int i=2;i<n;i++){
            if(nums[i]-nums[i-1]==nums[i-1]-nums[i-2]) len++;
            else len=2;
            result=max(result,min(len+1,n));
        }
        //merging two consequtives
        for(int i=1;i<=(n-2);i++){
            int gap=nums[i+1]-nums[i-1];
            if(gap%2) continue;
            int d=gap/2;
            int expected=nums[i-1]+d;
            if(nums[i]==expected) continue;
            int left=1,right=1;
            for(int j=i-1;(j>=1 && nums[j]-nums[j-1]==d);j--) left++;
            for(int j=i+1;(j<=(n-2) && nums[j+1]-nums[j]==d);j++) right++;
            result=max(result,left+1+right);
        }
        return result;
    }
};