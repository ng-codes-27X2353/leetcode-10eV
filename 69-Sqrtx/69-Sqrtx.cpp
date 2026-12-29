// Last updated: 12/29/2026, 5:37:22 PM
class Solution {
public:
    int mySqrt(int x) {
        for(int i=1;i<=x;i++){
            if (x < 2) {
            return x;
        }

        int l = 1;
        int r = x / 2;
        int ans = 1;

        while (l <= r) {
            int m = l + (r - l) / 2;
            if (m <= x / m) {
                ans = m;
                l = m + 1;
            } else {
                r = m - 1;
            }
        }

        return ans;
        }
        return 0;
    }
};