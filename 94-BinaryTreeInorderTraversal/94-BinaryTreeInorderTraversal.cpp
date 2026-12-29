// Last updated: 12/29/2026, 5:37:24 PM
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> v;
        stack<TreeNode*> st;
        TreeNode* r = root;
        while (r != nullptr || !st.empty()){
            while (r != nullptr) {
                st.push(r);
                r = r->left;
            }
            r = st.top();
            st.pop();
            v.push_back(r->val);
            r = r->right;
        }
        return v;
    }
};