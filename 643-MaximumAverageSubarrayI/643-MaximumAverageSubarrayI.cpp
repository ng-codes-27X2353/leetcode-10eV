// Last updated: 1/2/2027, 2:17:18 PM
class Solution {
public:
    double findMaxAverage(vector<int>& nums, int k){
        int *l=nums.data(),*r=l,*e=l+nums.size();
        int s=0;
        while(r<l+k)s+=*r++;
        int m=s;
        while(r<e){
            s+=*r++-*l++;
            if(s>m)m=s;
        }
        return (double)m/k;
    }
};
