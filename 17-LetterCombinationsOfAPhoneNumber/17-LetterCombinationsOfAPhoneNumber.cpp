// Last updated: 1/2/2027, 2:17:44 PM
class Solution {
public:
    vector<string> v={"abc","def","ghi","jkl","mno","pqrs","tuv","wxyz"};
    vector<string> vr;
    void ll(string d,int i,string s){
        if(i==d.size()){
            vr.push_back(s);
            return;
        }
        for(int j=0;j<v[d[i]-'2'].size();j++){
            string z=s+v[d[i]-'2'][j];
            ll(d,i+1,z);
        }
    }
    vector<string> letterCombinations(string digits) {
        vr.clear();
        if(digits.empty())return vr;
        ll(digits,0,"");
        return vr;
    }
};