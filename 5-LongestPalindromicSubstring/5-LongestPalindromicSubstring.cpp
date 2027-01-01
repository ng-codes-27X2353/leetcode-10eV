// Last updated: 1/1/2027, 3:03:37 PM
class Solution {
public:
    string longestPalindrome(string s) {
        //Manacher's Algorithm
        int n=s.size();
    string t="#";
    for(auto a:s){
        t+=a;
        t+="#";
    }
    vector<int> p(2*n+1,0);
    int c=0,r=0;
    int lc=0;
    int ll=0;
    for(int i=0;i<t.size();i++){
        int mirror=2*c-i;
        if(r>i){
            p[i]=min(p[mirror],r-i);
        }
        int a=i+p[i]+1;
        int b=i-p[i]-1;
        while(b>=0 &&a<t.size() && t[a]==t[b]){
            b--;
            a++;
            p[i]++;
        }
        if(p[i]>ll){
            ll=p[i];
            lc=i;
        }
        if(i+p[i]>r){
            c=i;
            r=i+p[i];
        }
    }
    return s.substr((lc-ll)/2,ll);;
    }
};