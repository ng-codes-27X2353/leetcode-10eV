// Last updated: 12/29/2026, 7:42:05 PM
class Solution {
public:
    long long putMarbles(vector<int>& weights, int k) {
        vector<int> v;
        for(int i=0;i<weights.size()-1;i++){
            v.push_back(weights[i]+weights[i+1]);
        }
        long long s=0;
        sort(v.begin(),v.end());
        int l=v.size();
        for(int i=0;i<k-1;i++){
            s+=v[l-i-1]-v[i];
        }
        return s;
    }
};