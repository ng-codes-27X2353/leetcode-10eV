// Last updated: 12/29/2026, 5:37:59 PM
class Solution {
public:
    int climbStairs(int n) {
        if(n<=2){
            return n;
        }
        int r=1;
        int rz=2;
        for(int i=2;i<n;i++){
            rz+=r;
            r=rz-r;
        }
        return rz;
    }
};