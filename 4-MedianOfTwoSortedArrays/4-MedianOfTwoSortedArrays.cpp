// Last updated: 12/29/2026, 5:38:30 PM
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        vector<int> v=nums1;
        v.insert(v.end(),nums2.begin(),nums2.end());
        sort(v.begin(),v.end());
        int a=v.size();
        if (a%2==1){
            return double(v[a/2]);
        }
        return (v[a/2]+v[a/2-1])/2.0;
    }
};