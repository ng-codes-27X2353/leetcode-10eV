// Last updated: 12/29/2026, 5:37:57 PM
class Solution {
public:
    int strStr(string haystack, string needle) {
        if(haystack.size()<needle.size()){
            return -1;
        }
        else{
            bool b=true;
            for(int i=0;i<haystack.size()-needle.size()+1;i++){
                if(haystack.substr(i,needle.size())==needle){
                    b=false;
                    return i;
                }
            }
            return -1;
        }
    }
};