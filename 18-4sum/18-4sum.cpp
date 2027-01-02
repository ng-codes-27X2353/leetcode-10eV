// Last updated: 1/2/2027, 6:51:52 PM
class Solution {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        vector<vector<int>> v;
        int s;
        int n=nums.size();
        sort(nums.begin(),nums.end());
        for(int i=0;i<n-3;i++){
            if(i>0 && nums[i]==nums[i-1]) continue;
            if((long long)nums[i]+nums[i+1]+nums[i+2]+nums[i+3]>target) break;
            if((long long)nums[i]+nums[n-3]+nums[n-2]+nums[n-1]<target) continue;
            for(int j=i+1;j<n-2;j++){
                if(j>i+1 && nums[j]==nums[j-1]) continue;
                for(int k=j+1;k<n-1;k++){
                    if(k>j+1 && nums[k]==nums[k-1]) continue;
                    long long s=(long long)nums[i]+nums[j]+nums[k];
                    if(binary_search(nums.begin()+k+1,nums.end(),target-s)){
                        v.push_back({nums[i],nums[j],nums[k],(int)(target-s)});
                    }
                }
            }
        }
        return v;
    }
};