// Last updated: 12/29/2026, 5:38:21 PM
class Solution {
public:
    map<char,int> m={{'I',1},{'V',5},{'X',10},{'L',50},{'C',100},{'D',500},{'M',1000}};
    int romanToInt(string s) {
        int r=0;
    for(int i=0;i<s.size();i++){
        if(i!=0){
            if(m[s.at(i)]>m[s.at(i-1)]){
                r-=m[s.at(i-1)];
                r+=m[s.at(i)]-m[s.at(i-1)];
            }
            else{
                r+=m[s.at(i)];
            }
        }
        if(i==0){
            r+=m[s.at(i)];
        }
    }
    return r;
    }
};