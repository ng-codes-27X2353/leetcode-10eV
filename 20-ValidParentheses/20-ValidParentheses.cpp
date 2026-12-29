// Last updated: 12/29/2026, 5:38:17 PM
class Solution {
public:
    bool isValid(string s) {
    stack<char> st;
    map<char,char> m;
    m[')']='(';
    m['}']='{';
    m[']']='[';
    for(int i=0;i<s.size();i++){
        if(st.size()==0 && (s.at(i)==')' || s.at(i)=='}' || s.at(i)==']')){
            st.push(s.at(i));
            break;
        }
        if(s.at(i)=='(' || s.at(i)=='{' || s.at(i)=='['){
            st.push(s.at(i));
        }
        else if(st.top()==m[s.at(i)]){
            st.pop();
        }
        else{
            break;
        }
    }
    return st.size()==0;
    }
};