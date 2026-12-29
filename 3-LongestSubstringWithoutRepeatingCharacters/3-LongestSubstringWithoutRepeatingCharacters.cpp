// Last updated: 12/29/2026, 5:38:36 PM
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        if (s.length()<2){
            return s.length();
        }
        int ml=0;
        int temp=0;
        vector <char> v={};
        for (int i=0;i<s.length();i++){
            if(find(v.begin(),v.end(),s[i])==v.end()){
                temp++;
                v.push_back(s[i]);
            }
            else{
                while(find(v.begin(),v.end(),s[i])!=v.end()){
                    v.erase(v.begin());
                    temp--;
                }
                v.push_back(s[i]);
                temp++;
            }
            ml=max(ml,temp);
        }
        return ml;
    }
};