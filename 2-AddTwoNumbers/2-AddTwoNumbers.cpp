// Last updated: 12/29/2026, 5:38:39 PM
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        int a=0;
        int b=0;
        int c=0;
        ListNode* LF=new ListNode;
        ListNode* lf=LF;
        while (l1!=nullptr || l2!=nullptr){
            a=(l1!=nullptr) ? l1->val : 0;
            b=(l2!=nullptr) ? l2->val : 0;
            lf->val=(a+b+c)%10;
            c=(a+b+c)/10;
            if(l1!=nullptr) l1=l1->next;
            if(l2!=nullptr) l2=l2->next;
            if (c==1 || l1!=nullptr || l2!=nullptr){
                lf->next=new ListNode;
                lf=lf->next;
            }
            
        }
    if (c==1){
        lf->val=1;
        lf->next=nullptr;
    }
    return LF;
    }
};