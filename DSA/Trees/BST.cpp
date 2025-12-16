#include <iostream>
using namespace std;

class Node {
public:
    int key;
    Node *left;
    Node *right;

    Node(int key) : key(key), left(NULL), right(NULL) {}

    // Insert
    static Node* Insert(Node *root, int key) {
        if (root == NULL)
            return new Node(key);

        if (key < root->key)
            root->left = Insert(root->left, key);
        else if (key > root->key)
            root->right = Insert(root->right, key);

        return root;
    }

    // Traversals
    static void PostOrder(Node *root) {
        if (root == NULL) return;
        PostOrder(root->left);
        PostOrder(root->right);
        cout << root->key << " ";
    }

    static void PreOrder(Node *root) {
        if (root == NULL) return;
        cout << root->key << " ";
        PreOrder(root->left);
        PreOrder(root->right);
    }

    static void InOrder(Node *root) {
        if (root == NULL) return;
        InOrder(root->left);
        cout << root->key << " ";
        InOrder(root->right);
    }

    // Search
    static bool SearchNode(Node *root, int key) {
        if (root == NULL) return false;

        if (key == root->key)
            return true;
        else if (key > root->key)
            return SearchNode(root->right, key);
        else
            return SearchNode(root->left, key);
    }

    // Find Minimum
    static int findMin(Node *root) {
        if (root == NULL) return -1;
        while (root->left != NULL)
            root = root->left;
        return root->key;
    }

    // Find Maximum
    static int findMax(Node *root) {
        if (root == NULL) return -1;
        while (root->right != NULL)
            root = root->right;
        return root->key;
    }

    // Delete (Hibbard deletion)
    static Node* Delete(Node *root, int key) {
        if (root == NULL) return NULL;

        if (key < root->key)
            root->left = Delete(root->left, key);
        else if (key > root->key)
            root->right = Delete(root->right, key);
        else {
            // Case 1: No children
            if (root->left == NULL && root->right == NULL) {
                delete root;
                return NULL;
            }
            // Case 2: One child
            else if (root->left == NULL) {
                Node* temp = root->right;
                delete root;
                return temp;
            } else if (root->right == NULL) {
                Node* temp = root->left;
                delete root;
                return temp;
            }
            // Case 3: Two children
            else {
                Node* minNode = root->right;
                while (minNode->left != NULL)
                    minNode = minNode->left;
                root->key = minNode->key;
                root->right = Delete(root->right, minNode->key);
            }
        }
        return root;
    }
};

int main() {
    Node *root = NULL;

    root = Node::Insert(root, 3);
    root = Node::Insert(root, 5);
    root = Node::Insert(root, 2);
    root = Node::Insert(root, 4);

    cout << "Postorder traversal: ";
    Node::PostOrder(root);
    cout << endl;

    cout << "Preorder traversal: ";
    Node::PreOrder(root);
    cout << endl;

    cout << "Inorder traversal: ";
    Node::InOrder(root);
    cout << endl;

    cout << "\nDeleting node 3 (root)...\n";
    root = Node::Delete(root, 3);

    cout << "Inorder after deletion: ";
    Node::InOrder(root);
    cout << endl;

    cout << "\nMinimum is: " << Node::findMin(root);
    cout << "\nMaximum is: " << Node::findMax(root) << endl;

    return 0;
}
