// Last updated: 12/29/2026, 6:44:03 PM
class Solution {
public:
    int largestInteger(int num) {
        string s=to_string(num);
        int n=s.size();
        vector<char> v1,v2;
        for(int i=0;i<n;i++){
            if(s[i]%2==0){
                v1.push_back(s[i]);
            }
            else v2.push_back(s[i]);
        }
        sort(v1.begin(),v1.end(),greater<>());
        sort(v2.begin(),v2.end(),greater<>());
        int j=0;int k=0;
        for(int i=0;i<n;i++){
            if(s[i]%2==0){
                s[i]=v1[j];
                j++;
            }
            else{
                s[i]=v2[k];
                k++;
            }
        }
    return stoi(s);
    }
};