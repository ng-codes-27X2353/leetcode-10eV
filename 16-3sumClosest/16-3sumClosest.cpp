// Last updated: 1/1/2027, 11:58:10 PM
class Solution {
public:
    int threeSumClosest(vector<int>& a, int target) {
        sort(a.begin(),a.end());
        int n=a.size(),z=a[0]+a[1]+a[2];
        for(int i=0;i<n-2;i++){
            if(i>0&&a[i]==a[i-1])continue;
            int l=i+1,r=n-1;
            while(l<r){
                int s=a[i]+a[l]+a[r];
                if(s==target)return target;
                if(abs(s-target)<abs(z-target))z=s;
                if(s<target)l++;
                else r--;
            }
        }
        return z;
    }
};