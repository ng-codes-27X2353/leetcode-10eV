// Last updated: 1/2/2027, 7:11:23 PM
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
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode* l=head;
        ListNode* ls=head;
        int z=0;
        while(ls!=nullptr){
            ls=ls->next;
            z++;
        }
        z-=n;
        if(z==0){
            ListNode* t=head->next;
            delete head;
            return t;
        }
        for(int i=1;i<z;i++){
            l=l->next;
        }
        ListNode* r=l->next;
        l->next=r->next;
        delete(r);
        return head;
    }
};