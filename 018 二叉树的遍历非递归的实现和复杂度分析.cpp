#include <iostream>
#include <vector>
#include <stack>
using namespace std;

// 二叉树节点
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int v) {
        val = v;
        left = nullptr;
        right = nullptr;
    }
};

// 先序遍历：根 -> 左 -> 右
void preOrder(TreeNode* head) {
    if (head == nullptr) return;

    stack<TreeNode*> st;
    st.push(head);

    while (!st.empty()) {
        head = st.top();
        st.pop();

        cout << head->val << " ";

        if (head->right != nullptr)
            st.push(head->right);

        if (head->left != nullptr)
            st.push(head->left);
    }

    cout << endl;
}

// 中序遍历：左 -> 根 -> 右
void inOrder(TreeNode* head) {
    if (head == nullptr) return;

    stack<TreeNode*> st;

    while (!st.empty() || head != nullptr) {
        if (head != nullptr) {
            st.push(head);
            head = head->left;
        } else {
            head = st.top();
            st.pop();

            cout << head->val << " ";

            head = head->right;
        }
    }

    cout << endl;
}

// 后序遍历：两个栈
void posOrderTwoStacks(TreeNode* head) {
    if (head == nullptr) return;

    stack<TreeNode*> st;
    stack<TreeNode*> collect;

    st.push(head);

    while (!st.empty()) {
        head = st.top();
        st.pop();

        collect.push(head);

        if (head->left != nullptr)
            st.push(head->left);

        if (head->right != nullptr)
            st.push(head->right);
    }

    while (!collect.empty()) {
        cout << collect.top()->val << " ";
        collect.pop();
    }

    cout << endl;
}

// 后序遍历：一个栈
void posOrderOneStack(TreeNode* h) {
    if (h == nullptr) return;

    stack<TreeNode*> st;
    st.push(h);

    while (!st.empty()) {
        TreeNode* cur = st.top();

        if (cur->left != nullptr &&
            h != cur->left &&
            h != cur->right) {

            st.push(cur->left);

        } else if (cur->right != nullptr &&
                   h != cur->right) {

            st.push(cur->right);

        } else {
            cout << cur->val << " ";
            h = st.top();
            st.pop();
        }
    }

    cout << endl;
}

// 先序遍历：返回vector
vector<int> preorderTraversal(TreeNode* head) {
    vector<int> ans;

    if (head == nullptr) return ans;

    stack<TreeNode*> st;
    st.push(head);

    while (!st.empty()) {
        head = st.top();
        st.pop();

        ans.push_back(head->val);

        if (head->right != nullptr)
            st.push(head->right);

        if (head->left != nullptr)
            st.push(head->left);
    }

    return ans;
}

// 中序遍历：返回vector
vector<int> inorderTraversal(TreeNode* head) {
    vector<int> ans;
    stack<TreeNode*> st;

    while (!st.empty() || head != nullptr) {
        if (head != nullptr) {
            st.push(head);
            head = head->left;
        } else {
            head = st.top();
            st.pop();

            ans.push_back(head->val);

            head = head->right;
        }
    }

    return ans;
}

// 后序遍历：两个栈
vector<int> postorderTraversalTwoStacks(TreeNode* head) {
    vector<int> ans;

    if (head == nullptr) return ans;

    stack<TreeNode*> st;
    stack<TreeNode*> collect;

    st.push(head);

    while (!st.empty()) {
        head = st.top();
        st.pop();

        collect.push(head);

        if (head->left != nullptr)
            st.push(head->left);

        if (head->right != nullptr)
            st.push(head->right);
    }

    while (!collect.empty()) {
        ans.push_back(collect.top()->val);
        collect.pop();
    }

    return ans;
}

// 后序遍历：一个栈
vector<int> postorderTraversalOneStack(TreeNode* h) {
    vector<int> ans;

    if (h == nullptr) return ans;

    stack<TreeNode*> st;
    st.push(h);

    while (!st.empty()) {
        TreeNode* cur = st.top();

        if (cur->left != nullptr &&
            h != cur->left &&
            h != cur->right) {

            st.push(cur->left);

        } else if (cur->right != nullptr &&
                   h != cur->right) {

            st.push(cur->right);

        } else {
            ans.push_back(cur->val);
            h = st.top();
            st.pop();
        }
    }

    return ans;
}

int main() {
    TreeNode* head = new TreeNode(1);

    head->left = new TreeNode(2);
    head->right = new TreeNode(3);

    head->left->left = new TreeNode(4);
    head->left->right = new TreeNode(5);

    head->right->left = new TreeNode(6);
    head->right->right = new TreeNode(7);

    preOrder(head);
    cout << "先序遍历非递归版" << endl;

    inOrder(head);
    cout << "中序遍历非递归版" << endl;

    posOrderTwoStacks(head);
    cout << "后序遍历非递归版 - 2个栈实现" << endl;

    posOrderOneStack(head);
    cout << "后序遍历非递归版 - 1个栈实现" << endl;

    return 0;
}