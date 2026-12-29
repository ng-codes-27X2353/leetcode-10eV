// Last updated: 12/29/2026, 5:38:19 PM
class Solution {
public:
string longestCommonPrefix(vector<string>& strs) {
    int r=strs[0].size();
    string rs=strs[0];
    for(int i=1;i<strs.size();i++){
        int n=0;
        for(int j=0;j<strs[i].size();j++){
            if(strs[i][j]==rs[j]){
                n++;
            }
            else{
                break;
            }
        }
        if (n < r) r = n;
        if (r == 0) return "";
    }
    return rs.substr(0,r);
}
};