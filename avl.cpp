#include <iostream>
#include <stack>
using namespace std;

class Node
{
public:
    int data;
    Node *left;
    Node *right;
    int height;

    Node(int val)
    {
        data = val;
        left = right = NULL;
        height = 1;
    }
};

class AVL
{
    Node *root;

public:
    AVL()
    {
        root = NULL;
    }

    // Height
    int getHeight(Node *node)
    {
        if (node == NULL)
            return 0;

        return node->height;
    }

    // Balance Factor
    int getBalance(Node *node)
    {
        if (node == NULL)
            return 0;

        return getHeight(node->left) - getHeight(node->right);
    }

    // Right Rotation
    Node *rightRotate(Node *y)
    {
        Node *x = y->left;
        Node *T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

        return x;
    }

    // Left Rotation
    Node *leftRotate(Node *x)
    {
        Node *y = x->right;
        Node *T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

        return y;
    }

    // Insert Node
    Node *insert(Node *node, int key)
    {
        if (node == NULL)
            return new Node(key);

        if (key < node->data)
            node->left = insert(node->left, key);

        else if (key > node->data)
            node->right = insert(node->right, key);

        else
            return node;

        node->height = 1 + max(getHeight(node->left),
                               getHeight(node->right));

        int balance = getBalance(node);

        // LL Rotation
        if (balance > 1 && key < node->left->data)
            return rightRotate(node);

        // RR Rotation
        if (balance < -1 && key > node->right->data)
            return leftRotate(node);

        // LR Rotation
        if (balance > 1 && key > node->left->data)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // RL Rotation
        if (balance < -1 && key < node->right->data)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    // Recursive Inorder
    void inorder(Node *root)
    {
        if (root != NULL)
        {
            inorder(root->left);
            cout << root->data << " ";
            inorder(root->right);
        }
    }

    // Recursive Preorder
    void preorder(Node *root)
    {
        if (root != NULL)
        {
            cout << root->data << " ";
            preorder(root->left);
            preorder(root->right);
        }
    }

    // Recursive Postorder
    void postorder(Node *root)
    {
        if (root != NULL)
        {
            postorder(root->left);
            postorder(root->right);
            cout << root->data << " ";
        }
    }

    // Non Recursive Inorder
    void inorderNonRec(Node *root)
    {
        stack<Node *> s;
        Node *curr = root;

        while (curr != NULL || !s.empty())
        {
            while (curr != NULL)
            {
                s.push(curr);
                curr = curr->left;
            }

            curr = s.top();
            s.pop();

            cout << curr->data << " ";

            curr = curr->right;
        }
    }

    // Non Recursive Preorder
    void preorderNonRec(Node *root)
    {
        if (root == NULL)
            return;

        stack<Node *> s;
        s.push(root);

        while (!s.empty())
        {
            Node *curr = s.top();
            s.pop();

            cout << curr->data << " ";

            if (curr->right != NULL)
                s.push(curr->right);

            if (curr->left != NULL)
                s.push(curr->left);
        }
    }

    // Non Recursive Postorder
    void postorderNonRec(Node *root)
    {
        if (root == NULL)
            return;

        stack<Node *> s1, s2;

        s1.push(root);

        while (!s1.empty())
        {
            Node *curr = s1.top();
            s1.pop();

            s2.push(curr);

            if (curr->left != NULL)
                s1.push(curr->left);

            if (curr->right != NULL)
                s1.push(curr->right);
        }

        while (!s2.empty())
        {
            cout << s2.top()->data << " ";
            s2.pop();
        }
    }

    // Create AVL Tree
    void create()
    {
        int n, val;

        cout << "Enter number of nodes: ";
        cin >> n;

        cout << "Enter values:\n";

        for (int i = 0; i < n; i++)
        {
            cin >> val;
            root = insert(root, val);
        }
    }

    // Display Traversals
    void display()
    {
        cout << "\nRecursive Traversals\n";

        cout << "Inorder: ";
        inorder(root);

        cout << "\nPreorder: ";
        preorder(root);

        cout << "\nPostorder: ";
        postorder(root);

        cout << "\n\nNon Recursive Traversals\n";

        cout << "Inorder: ";
        inorderNonRec(root);

        cout << "\nPreorder: ";
        preorderNonRec(root);

        cout << "\nPostorder: ";
        postorderNonRec(root);

        cout << endl;
    }
};

int main()
{
    AVL t;

    t.create();

    t.display();

    return 0;
}