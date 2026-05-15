#include <iostream>
#include <stack>
using namespace std;

// Threaded Binary Tree Node
class Node {
public:
    int data;
    Node* left;
    Node* right;

    bool lthread;
    bool rthread;

    Node(int val) {
        data = val;
        left = right = NULL;

        lthread = true;
        rthread = true;
    }
};

class TBT {
    Node* root;

public:
    TBT() {
        root = NULL;
    }

    // Insert Node
    void insert(int key) {

        Node* ptr = root;
        Node* parent = NULL;

        while (ptr != NULL) {

            if (key == ptr->data) {
                cout << "Duplicate value\n";
                return;
            }

            parent = ptr;

            // Move left
            if (key < ptr->data) {

                if (ptr->lthread == false)
                    ptr = ptr->left;
                else
                    break;
            }

            // Move right
            else {

                if (ptr->rthread == false)
                    ptr = ptr->right;
                else
                    break;
            }
        }

        Node* newNode = new Node(key);

        // First node
        if (parent == NULL) {
            root = newNode;
            return;
        }

        // Insert left
        if (key < parent->data) {

            newNode->left = parent->left;
            newNode->right = parent;

            parent->lthread = false;
            parent->left = newNode;
        }

        // Insert right
        else {

            newNode->left = parent;
            newNode->right = parent->right;

            parent->rthread = false;
            parent->right = newNode;
        }
    }

    // Find leftmost node
    Node* leftMost(Node* ptr) {

        if (ptr == NULL)
            return NULL;

        while (ptr->lthread == false)
            ptr = ptr->left;

        return ptr;
    }

    // Inorder Traversal Non-Recursive
    void inorder() {

        Node* curr = leftMost(root);

        while (curr != NULL) {

            cout << curr->data << " ";

            // If thread exists
            if (curr->rthread == true)
                curr = curr->right;

            // Else go right subtree
            else
                curr = leftMost(curr->right); 
        }
    }

    // Preorder Traversal Non-Recursive
    void preorder() {

        Node* curr = root;

        while (curr != NULL) {

            cout << curr->data << " ";

            // Go left child
            if (curr->lthread == false)
                curr = curr->left;

            else {

                // Follow threads
                while (curr != NULL && curr->rthread == true)
                    curr = curr->right;

                if (curr != NULL)
                    curr = curr->right;
            }
        }
    }

    // Recursive Inorder
    void inorderRec(Node* root) {

        if (root == NULL)
            return;

        if (root->lthread == false)
            inorderRec(root->left);

        cout << root->data << " ";

        if (root->rthread == false)
            inorderRec(root->right);
    }

    // Recursive Preorder
    void preorderRec(Node* root) {

        if (root == NULL)
            return;

        cout << root->data << " ";

        if (root->lthread == false)
            preorderRec(root->left);

        if (root->rthread == false)
            preorderRec(root->right);
    }

    // Recursive Postorder
    void postorderRec(Node* root) {

        if (root == NULL)
            return;

        if (root->lthread == false)
            postorderRec(root->left);

        if (root->rthread == false)
            postorderRec(root->right);

        cout << root->data << " ";
    }

    // Non-Recursive Postorder
    void postorderNR() {

        if (root == NULL)
            return;

        stack<Node*> s1, s2;

        s1.push(root);

        while (!s1.empty()) {

            Node* curr = s1.top();
            s1.pop();

            s2.push(curr);

            if (curr->lthread == false)
                s1.push(curr->left);

            if (curr->rthread == false)
                s1.push(curr->right);
        }

        while (!s2.empty()) {

            cout << s2.top()->data << " ";
            s2.pop();
        }
    }

    Node* getRoot() {
        return root;
    }
};

int main() {

    TBT t;
    int choice, val;

    do {

        cout << "\n--- THREADED BINARY TREE ---\n";

        cout << "1. Insert\n";
        cout << "2. Inorder Non-Recursive\n";
        cout << "3. Preorder Non-Recursive\n";
        cout << "4. Inorder Recursive\n";
        cout << "5. Preorder Recursive\n";
        cout << "6. Postorder Recursive\n";
        cout << "7. Postorder Non-Recursive\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter value: ";
            cin >> val;
            t.insert(val);
            break;

        case 2:
            cout << "Inorder: ";
            t.inorder();
            break;

        case 3:
            cout << "Preorder: ";
            t.preorder();
            break;

        case 4:
            cout << "Inorder Recursive: ";
            t.inorderRec(t.getRoot());
            break;

        case 5:
            cout << "Preorder Recursive: ";
            t.preorderRec(t.getRoot());
            break;

        case 6:
            cout << "Postorder Recursive: ";
            t.postorderRec(t.getRoot());
            break;

        case 7:
            cout << "Postorder Non-Recursive: ";
            t.postorderNR();
            break;
        }

        cout << endl;

    } while (choice != 0);

    return 0;
}