// Last updated: 1/1/2027, 10:46:49 PM
class Solution {
public:
    int maxArea(vector<int>& height) {
        int j=height.size()-1;
        int z=0,r;
        int i=0;
        while(i<j){
            if(height[i]<height[j]){
                r=height[i]*(j-i);
                i++;
            }
            else{
                r=height[j]*(j-i);
                j--;
            }
            z=max(z,r);
        }
        return z;
    }
};