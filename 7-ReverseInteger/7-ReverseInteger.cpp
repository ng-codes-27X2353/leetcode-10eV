// Last updated: 1/1/2027, 4:50:10 PM
class Solution {
public:
    int reverse(int x) {
        int z=0;
        while(x!=0){
            if (z>INT_MAX/10||z<INT_MIN/10)return 0;
            z=z*10+x%10;
            x/=10;
        }
        return z;
    }
};