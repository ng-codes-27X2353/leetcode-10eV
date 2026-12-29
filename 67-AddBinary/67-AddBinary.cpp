// Last updated: 12/29/2026, 5:37:39 PM
class Solution {
public:
    string addBinary(string a, string b) {
    string o= "";
        int i=a.size()-1;
        int j=b.size()-1;
        int r = 0;
        while (i >= 0 || j >= 0 || r) {
            int z = r;
            if (i >= 0) {
                z += a[i] - '0';
                i--;
            }
            if (j >= 0) {
                z += b[j] - '0';
                j--;
            }
            o += (z % 2) + '0';
            r = z / 2;
        }
        reverse(o.begin(), o.end());
        return o;
    }
};