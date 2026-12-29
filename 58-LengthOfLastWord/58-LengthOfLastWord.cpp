// Last updated: 12/29/2026, 5:37:44 PM
class Solution {
public:
    int lengthOfLastWord(string s) {
        int a=0;
    for(int i=0;i<s.size();i++){
        if(i==0 && s[i]!=0){
            a++;
        }
        else{
        if(s[i]!=' ' && s[i-1]==' '){
            a=0;
        }
        if(s[i]!=' '){
            a++;
        }}
    }
    return a;
    }
};