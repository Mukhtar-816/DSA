#include <iostream>
#include <algorithm> // for max
#include <vector>

using namespace std;

/*
  AVL Tree (Adelson-Velsky and Landis) — self-balancing binary search tree.
  - For every node, |height(left) - height(right)| <= 1.
  - Insert/Delete are followed by rebalancing using rotations.
  - Time complexity:
      Insert/Search/Delete: O(log n)
  - This implementation:
      * Uses raw pointers for nodes (simple to follow).
      * Fully handles LL, RR, LR, RL cases.
      * Includes inorder/preorder/postorder traversals and utility functions.
*/

struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
public:
    AVLTree() : root(nullptr), node_count(0) {}
    ~AVLTree() { destroy(root); }

    // Public API
    void insert(int key) { root = insertNode(root, key); }
    void remove(int key) { root = deleteNode(root, key); }
    bool contains(int key) const { return search(root, key) != nullptr; }
    int size() const { return node_count; }
    int getHeight() const { return height(root); }

    // Traversals
    void inorder() const  { inorderRoot(root);  cout << '\n'; }
    void preorder() const { preorderRoot(root); cout << '\n'; }
    void postorder() const{ postorderRoot(root); cout << '\n'; }

    // Utilities
    int findMin() const;
    int findMax() const;

private:
    Node* root;
    int node_count;

    // Helper: destroy nodes recursively
    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    // Get node height (nullptr -> 0)
    int height(Node* node) const {
        return node ? node->height : 0;
    }

    // Get balance factor = height(left) - height(right)
    int getBalance(Node* node) const {
        return node ? height(node->left) - height(node->right) : 0;
    }

    // Right rotate (LL case)
    Node* rightRotate(Node* y) {
        /*
            y                               x
           / \     Right Rotate (y)       /   \
          x   T3   -------------->      T1    y
         / \                                   / \
        T1  T2                                T2 T3

        After rotation: update heights of y then x.
        */
        Node* x = y->left;
        Node* T2 = x->right;

        // perform rotation
        x->right = y;
        y->left = T2;

        // update heights
        y->height = 1 + max(height(y->left), height(y->right));
        x->height = 1 + max(height(x->left), height(x->right));

        return x; // new root
    }

    // Left rotate (RR case)
    Node* leftRotate(Node* x) {
        /*
           x                            y
          / \     Left Rotate (x)     /   \
         T1  y   -------------->     x    T3
            / \                    / \
           T2 T3                 T1  T2
        */
        Node* y = x->right;
        Node* T2 = y->left;

        // perform rotation
        y->left = x;
        x->right = T2;

        // update heights
        x->height = 1 + max(height(x->left), height(x->right));
        y->height = 1 + max(height(y->left), height(y->right));

        return y; // new root
    }

    // Insert node recursively and rebalance
    Node* insertNode(Node* node, int key) {
        // 1. Normal BST insertion
        if (!node) {
            node_count++;
            return new Node(key);
        }

        if (key < node->key) {
            node->left = insertNode(node->left, key);
        } else if (key > node->key) {
            node->right = insertNode(node->right, key);
        } else {
            // Equal keys not allowed; you can modify to handle duplicates
            return node;
        }

        // 2. Update height
        node->height = 1 + max(height(node->left), height(node->right));

        // 3. Get balance factor
        int balance = getBalance(node);

        // 4. Rebalance if needed
        // Case 1: Left Left (LL)
        if (balance > 1 && key < node->left->key)
            return rightRotate(node);

        // Case 2: Right Right (RR)
        if (balance < -1 && key > node->right->key)
            return leftRotate(node);

        // Case 3: Left Right (LR) -> left rotate on left child, then right rotate on node
        if (balance > 1 && key > node->left->key) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Case 4: Right Left (RL) -> right rotate on right child, then left rotate on node
        if (balance < -1 && key < node->right->key) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        // Node balanced
        return node;
    }

    // Find node with minimum key in subtree (leftmost node)
    Node* minValueNode(Node* node) const {
        Node* current = node;
        while (current && current->left)
            current = current->left;
        return current;
    }

    // Delete node recursively and rebalance
    Node* deleteNode(Node* node, int key) {
        if (!node) return node;

        // 1. Standard BST delete
        if (key < node->key) {
            node->left = deleteNode(node->left, key);
        } else if (key > node->key) {
            node->right = deleteNode(node->right, key);
        } else {
            // Node to be deleted found

            // Node with only one child or no child
            if (!node->left || !node->right) {
                Node* temp = node->left ? node->left : node->right;

                // No child
                if (!temp) {
                    temp = node;
                    node = nullptr;
                } else {
                    // One child: copy contents
                    *node = *temp; // copy value, children, height
                }
                delete temp;
                node_count--;
            } else {
                // Node with two children:
                // Get inorder successor (smallest in the right subtree)
                Node* temp = minValueNode(node->right);
                // Copy successor's key to this node
                node->key = temp->key;
                // Delete the successor
                node->right = deleteNode(node->right, temp->key);
            }
        }

        // If the tree had only one node then return
        if (!node) return node;

        // 2. Update height
        node->height = 1 + max(height(node->left), height(node->right));

        // 3. Get balance factor
        int balance = getBalance(node);

        // 4. Rebalance

        // Left Left Case
        if (balance > 1 && getBalance(node->left) >= 0)
            return rightRotate(node);

        // Left Right Case
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Right Right Case
        if (balance < -1 && getBalance(node->right) <= 0)
            return leftRotate(node);

        // Right Left Case
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    // Search a node with given key
    Node* search(Node* node, int key) const {
        if (!node || node->key == key) return node;
        if (key < node->key) return search(node->left, key);
        return search(node->right, key);
    }

    // Traversals (recursive)
    void inorderRoot(Node* node) const {
        if (!node) return;
        inorderRoot(node->left);
        cout << node->key << " ";
        inorderRoot(node->right);
    }
    void preorderRoot(Node* node) const {
        if (!node) return;
        cout << node->key << " ";
        preorderRoot(node->left);
        preorderRoot(node->right);
    }
    void postorderRoot(Node* node) const {
        if (!node) return;
        postorderRoot(node->left);
        postorderRoot(node->right);
        cout << node->key << " ";
    }

public:
    // Public wrappers for findMin/findMax which assume non-empty tree
    int findMinOrThrow() const {
        if (!root) throw runtime_error("Tree is empty");
        return minValueNode(root)->key;
    }
    int findMaxOrThrow() const {
        if (!root) throw runtime_error("Tree is empty");
        Node* cur = root;
        while (cur->right) cur = cur->right;
        return cur->key;
    }
};

// Small demo / unit test in main()
int main() {
    AVLTree tree;

    // Insert elements — chosen to trigger different rotations
    vector<int> keys = {30, 20, 40, 10, 25, 35, 50, 5, 15, 27, 26};
    cout << "Inserting: ";
    for (int k : keys) {
        cout << k << " ";
        tree.insert(k);
    }
    cout << "\n\n";

    cout << "Inorder (sorted): ";
    tree.inorder();       // should be sorted

    cout << "Preorder (structure): ";
    tree.preorder();

    cout << "Postorder: ";
    tree.postorder();

    cout << "Size: " << tree.size() << '\n';
    cout << "Height: " << tree.getHeight() << '\n';

    // Trigger a deletion that will exercise rebalancing cases
    cout << "\nDeleting 20 (node with two children) ...\n";
    tree.remove(20);

    cout << "Inorder after deletion: ";
    tree.inorder();

    cout << "Preorder after deletion: ";
    tree.preorder();

    // Search examples
    cout << "\nContains 25? " << (tree.contains(25) ? "Yes" : "No") << '\n';
    cout << "Contains 20? " << (tree.contains(20) ? "Yes" : "No") << '\n';

    // Remove a leaf
    cout << "\nDeleting 5 (leaf) ...\n";
    tree.remove(5);
    cout << "Inorder: ";
    tree.inorder();

    // Remove node with one child
    cout << "\nDeleting 30 (node with one child or two depending on updates) ...\n";
    tree.remove(30);
    cout << "Inorder: ";
    tree.inorder();

    cout << "\nFinal size: " << tree.size() << '\n';
    cout << "Final height: " << tree.getHeight() << '\n';

    return 0;
}
