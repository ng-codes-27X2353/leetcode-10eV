// Last updated: 12/29/2026, 5:37:49 PM
class Solution {
    public int climbStairs(int n) {
        if(n<3){
            return n;
        }
        int ns=1;
        int nr=2;
        for(int i=2;i<n;i++){
            nr+=ns;
            ns=nr-ns;
        }
        return nr;
    }
}