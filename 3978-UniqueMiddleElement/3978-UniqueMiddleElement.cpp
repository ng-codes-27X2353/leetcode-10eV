// Last updated: 1/1/2027, 1:50:47 PM
class Solution {
public:
    bool isMiddleElementUnique(vector<int>& nums) {
        int n=nums.size();
        int i=0;
        int t=nums[n/2];
        while(nums[i]!=t&& nums[n-i-1]!=t){
            i++;
        }
        return (i==(n-i-1));
    }
};