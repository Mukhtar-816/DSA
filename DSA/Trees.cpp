#include <iostream>
using namespace std;

class Node
{
public:
    int key;
    int height;
    Node *left;
    Node *right;

    Node(int _key)
    {
        key = _key;
        height = 1; // leaf node height = 1
        left = right = nullptr;
    }
};

class Tree
{
public:
    Tree() {}

    int getHeight(Node *root)
    {
        return root ? root->height : 0;
    }

    int getBalance(Node *root)
    {
        if (!root) return 0;
        return getHeight(root->left) - getHeight(root->right);
    }

    Node *InsertKey(Node *root, int key)
    {
        if (!root)
            return new Node(key);

        if (key < root->key)
            root->left = InsertKey(root->left, key);
        else if (key > root->key)
            root->right = InsertKey(root->right, key);
        else
            return root;

        // Update height
        root->height = 1 + max(getHeight(root->left), getHeight(root->right));

        // Compute balance factor
        int balance = getBalance(root);

        // ======= Rotation Cases =======
        // LL Case: balance > 1 && key < root->left->key
        // RR Case: balance < -1 && key > root->right->key
        // LR Case: balance > 1 && key > root->left->key
        // RL Case: balance < -1 && key < root->right->key
        // ===============================

        return root;
    }

    Node *DeleteKey(Node *root, int key)
    {
        if (!root)
            return nullptr;

        if (key < root->key)
            root->left = DeleteKey(root->left, key);
        else if (key > root->key)
            root->right = DeleteKey(root->right, key);
        else
        {
            if (!root->left || !root->right)
            {
                Node *temp = root->left ? root->left : root->right;
                delete root;
                return temp;
            }
            else
            {
                Node *temp = root->right;
                while (temp->left)
                    temp = temp->left;

                root->key = temp->key;
                root->right = DeleteKey(root->right, temp->key);
            }
        }

        // Update height
        root->height = 1 + max(getHeight(root->left), getHeight(root->right));

        // Compute balance factor
        int balance = getBalance(root);

       root = balanceTree(root, key);

        return root;
    };

    Node *balanceTree(Node *root, int key) {
        if (getBalance(root) > 1 && root->left->key < key)
        {
            // LeftRotation then RightRotation  
        }
        else if (getBalance(root) > 1 && root->left->key > key)
        {
            // Right Rotation
        }
        else if (getBalance(root) < -1 && root->right->key < key)
        {
            // Left Rotation
        }
        else if (getBalance(root) < -1 && root->right->key > key)
        {
            //  right rotation then Left Rotation 
        }
    };

    void PreOrder(Node *root)
    {
        if (!root)
            return;
        cout << root->key << ", ";
        PreOrder(root->left);
        PreOrder(root->right);
    }

    void InOrder(Node *root)
    {
        if (!root)
            return;
        InOrder(root->left);
        cout << root->key << ", ";
        InOrder(root->right);
    }

    void PostOrder(Node *root)
    {
        if (!root)
            return;
        PostOrder(root->left);
        PostOrder(root->right);
        cout << root->key << ", ";
    }
};

int main()
{
    Tree T;
    Node *root = nullptr;

    root = T.InsertKey(root, 3);
    root = T.InsertKey(root, 5);
    root = T.InsertKey(root, 10);
    root = T.InsertKey(root, 7);

    cout << "PreOrder: ";
    T.PreOrder(root);
    cout << "\n";

    root = T.DeleteKey(root, 5);

    cout << "PreOrder after delete: ";
    T.PreOrder(root);
    cout << "\n";

    cout << "InOrder: ";
    T.InOrder(root);
    cout << "\n";

    cout << "PostOrder: ";
    T.PostOrder(root);
    cout << "\n";
}
