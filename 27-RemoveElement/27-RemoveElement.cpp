// Last updated: 12/29/2026, 5:38:01 PM
class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        int r=0;
        int c=0;
        for(int i=0;i<nums.size();i++){
            if(nums[i]!=val){
                c++;
                nums[r]=nums[i];
                r++;
            }
        }
        return c;
    }
};