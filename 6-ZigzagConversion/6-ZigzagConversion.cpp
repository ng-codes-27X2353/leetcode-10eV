// Last updated: 1/1/2027, 4:32:34 PM
class Solution {
public:
    string convert(string s, int numRows) {
        if(numRows==1||numRows>=s.size()) return s;
        string sf="";
        int l=2*numRows-2;
        for(int i=0;i<numRows;i++){
            bool m=(i!=0&&i!=numRows-1);
            for(int j=i;j<s.size();j+=l) {
                sf+=s[j];
                if (m&& j+l-2*i<s.size()) {
                    sf+=s[j+l-2*i];
                }
            }
        }
        return sf;
    }
};