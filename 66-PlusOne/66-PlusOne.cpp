// Last updated: 12/29/2026, 5:37:43 PM
class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        vector<int> vr(digits.size(),9);
    vector<int> vs={1};
    for(int i=0;i<vr.size();i++){
        vs.push_back(0);
    }
    if(vr==digits){
        return vs;
    }
    int i=digits.size()-1;
    while(digits[i]==9 && i!=0){
        digits[i]=0;
        i--;
    }

    if(digits[i]<9){
        digits[i]++;
    }
    return digits;
    }
};