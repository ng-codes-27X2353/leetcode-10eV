// Last updated: 12/29/2026, 5:38:24 PM
class Solution {
public:
    bool isPalindrome(int x){
    string s=to_string(x);
    bool r=true;
    for(int i=0;i<s.size()/2;i++){
        if(s.at(i)!=s.at(s.size()-i-1)){
            r=false;
        }
    }
    return r;
}
};