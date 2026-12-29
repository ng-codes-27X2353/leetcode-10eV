// Last updated: 12/29/2026, 5:37:28 PM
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
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode* r=head;
        while (r != nullptr && r->next != nullptr){
            if(r->val==r->next->val){
                ListNode* z=r->next;
                r->next=r->next->next;
                delete(z);
            }
            else{
                r=r->next;
            }
        }
        return head;
    }
};