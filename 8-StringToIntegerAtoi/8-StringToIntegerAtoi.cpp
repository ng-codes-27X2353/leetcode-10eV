// Last updated: 1/1/2027, 5:16:38 PM
class Solution {
public:
    int myAtoi(string s) {
        int z=0;
        int i=0;
        int l=1;
        int n=s.size();
        while(s[i]==' '&& i<n) i++;
        if(s[i]=='-'||s[i]=='+'){
            if(s[i]=='-')l=-1;
            i++;
        }
        if(s[i]-'0'>9){
            return 0;
        }
        while(i<n && s[i]>='0'&& s[i]<='9'){
            if (z>INT_MAX/10||(z==INT_MAX/10&&s[i]-'0'>7)) {
                return l == 1 ? INT_MAX : INT_MIN;
            }
            z=z*10+(s[i]-'0');
            i++;
        }
        return z*l;
    }
};