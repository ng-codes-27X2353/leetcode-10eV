// Last updated: 12/29/2026, 5:38:43 PM
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        map<int,int> mp;
        int diff;
        for (int i = 0; i < nums.size(); i++) {
            diff=target-nums[i];
            if (mp.contains(diff)){
                return {mp[diff],i};
            }
            else{
                mp[nums[i]]=i;
            }
        }
        return {};
    }
};