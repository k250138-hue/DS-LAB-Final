
#include <iostream>
using namespace std;

class Node {
public:
    int data;
    int height;
    Node* left;
    Node* right;
                            
    Node(int value) {
        data = value;
        height = 0;
        left = NULL;
        right = NULL;
    }
};

class AVLTree {
private:
    Node* root;

    // Get the height of a node
    int nodeHeight(Node* node) {
        if (node == NULL) {
            return -1;
        }

        return node->height;
    }

    // Update the height of a node
    void updateHeight(Node* node) {
        int leftHeight = nodeHeight(node->left);
        int rightHeight = nodeHeight(node->right);

        if (leftHeight > rightHeight) {
            node->height = 1 + leftHeight;
        }
        else {
            node->height = 1 + rightHeight;

        }
    }

    // Calculate the balance factor
    int getBalance(Node* node) {
        if (node == NULL) {
            return 0;
        }

        return nodeHeight(node->left) -
               nodeHeight(node->right);
    }

    // Right rotation
    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    // Left rotation
    Node* rotateLeft(Node* y) {
        Node* x = y->right;
        Node* temp = x->left;

        x->left = y;
        y->right = temp;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    // Insert a new value into AVL Tree
    Node* insertNode(Node* node, int value) {

        if (node == NULL) {
            return new Node(value);
        }

        if (value < node->data) {
            node->left = insertNode(node->left, value);
        }
        else if (value > node->data) {
            node->right = insertNode(node->right, value);
        }
        else {
            return node;
        }

        updateHeight(node);

        int balance = getBalance(node);

        // Case 1: LL Rotation
        if (balance > 1 && value < node->left->data) {
            return rotateRight(node);
        }

        // Case 2: RR Rotation
        if (balance < -1 && value > node->right->data) {
            return rotateLeft(node);
        }

        // Case 3: LR Rotation
        if (balance > 1 && value > node->left->data) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // Case 4: RL Rotation
        if (balance < -1 && value < node->right->data) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    // Search for a value
    bool searchNode(Node* node, int value) {
        if (node == NULL) {
            return false;
        }

        if (node->data == value) {
            return true;
        }

        if (value < node->data) {
            return searchNode(node->left, value);
        }

        return searchNode(node->right, value);
    }

    // Inorder traversal
    void inorder(Node* node) {
        if (node == NULL) {
            return;
        }

        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    // Preorder traversal
    void preorder(Node* node) {
        if (node == NULL) {
            return;
        }

        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    // Postorder traversal
    void postorder(Node* node) {
        if (node == NULL) {
            return;
        }

        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    // Find minimum value
    Node* findMin(Node* node) {
        while (node != NULL && node->left != NULL) {
            node = node->left;
        }

        return node;
    }

    // Find maximum value
    Node* findMax(Node* node) {
        while (node != NULL && node->right != NULL) {
            node = node->right;
        }

        return node;
    }

    // Delete a value from AVL Tree
    Node* deleteNode(Node* node, int value) {

        if (node == NULL) {
            return NULL;
        }

        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        }
        else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        }
        else {

            // Case 1: No child
            // Case 2: Only one child
            if (node->left == NULL || node->right == NULL) {

                Node* temp;

                if (node->left != NULL) {
                    temp = node->left;
                }
                else {
                    temp = node->right;
                }

                if (temp == NULL) {
                    delete node;
                    return NULL;
                }
                else {
                    Node* oldNode = node;
                    node = temp;
                    delete oldNode;
                }
            }

            // Case 3: Two children
            else {
                Node* temp = findMin(node->right);

                node->data = temp->data;

                node->right = deleteNode(
                    node->right, temp->data
                );
            }
        }

        if (node == NULL) {
            return NULL;
        }

        // Update height
        updateHeight(node);

        int balance = getBalance(node);

        // Case 1: LL Rotation
        if (balance > 1 && getBalance(node->left) >= 0) {
            return rotateRight(node);
        }

        // Case 2: LR Rotation
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // Case 3: RR Rotation
        if (balance < -1 && getBalance(node->right) <= 0) {
            return rotateLeft(node);
        }

        // Case 4: RL Rotation
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    // Delete all nodes
    void deleteTree(Node* node) {
        if (node == NULL) {
            return;
        }

        deleteTree(node->left);
        deleteTree(node->right);

        delete node;
    }

    // Level-order traversal
    void levelOrder() {
        if (root == NULL) {
            return;
        }

        Node* queue[100];
        int front = 0;
        int rear = 0;

        queue[rear++] = root;

        while (front < rear) {
            Node* temp = queue[front++];

            cout << temp->data << " ";

            if (temp->left != NULL) {
                queue[rear++] = temp->left;
            }

            if (temp->right != NULL) {
                queue[rear++] = temp->right;
            }
        }
    }

public:

    AVLTree() {
        root = NULL;
    }

    ~AVLTree() {
        deleteTree(root);
    }

    // Create AVL Tree
    void create() {
        int n, value;

        cout << "How many values? ";
        cin >> n;

        if (n < 0 || n > 100) {
            cout << "Invalid number of values." << endl;
            return;
        }

        deleteTree(root);
        root = NULL;

        for (int i = 0; i < n; i++) {
            cout << "Enter value: ";
            cin >> value;

            insert(value);
        }
    }

    // Insert
    void insert(int value) {
        root = insertNode(root, value);
    }

    // Search
    bool search(int value) {
        return searchNode(root, value);
    }

    // Update
    void update(int oldValue, int newValue) {

        if (!search(oldValue)) {
            cout << oldValue << " not found in AVL Tree." << endl;
            return;
        }

        if (oldValue == newValue) {
            cout << "Value is unchanged." << endl;
            return;
        }

        if (search(newValue)) {
            cout << newValue << " already exists in AVL Tree." << endl;
            return;
        }

        root = deleteNode(root, oldValue);
        root = insertNode(root, newValue);

        cout << "Value updated successfully." << endl;
    }

    // Display sorted values
    void sort() {
        inorder(root);
        cout << endl;
    }

    // Display preorder
    void displayPreorder() {
        preorder(root);
        cout << endl;
    }

    // Display postorder
    void displayPostorder() {
        postorder(root);
        cout << endl;
    }

    // Display level order
    void displayLevelOrder() {
        levelOrder();
        cout << endl;
    }

    // Find minimum
    void minNode() {
        if (root == NULL) {
            cout << "AVL Tree is empty." << endl;
            return;
        }

        cout << "Minimum node: "
             << findMin(root)->data << endl;
    }

    // Find maximum
    void maxNode() {
        if (root == NULL) {
            cout << "AVL Tree is empty." << endl;
            return;
        }

        cout << "Maximum node: "
             << findMax(root)->data << endl;
    }

    // Get the height of the entire tree
    int getTreeHeight() {
        return nodeHeight(root);
    }

    // Delete
    void remove(int value) {
        root = deleteNode(root, value);
    }
};

int main() {

    AVLTree tree;

    int values[] = {
        16, 5, 7, 20, 3, 11, 4, 18, 48, 56, 36
    };

    int n = sizeof(values) / sizeof(values[0]);

    // 1. Build AVL Tree
    for (int i = 0; i < n; i++) {
        tree.insert(values[i]);
    }

    cout << "Sorted values: ";
    tree.sort();

    // 2. Search for 11
    int key = 11;

    if (tree.search(key)) {
        cout << key << " found in AVL Tree." << endl;
    }
    else {
        cout << key << " not found in AVL Tree." << endl;
    }

    // 3. Insert 13
    tree.insert(13);

    cout << "After inserting 13: ";
    tree.sort();

    // 4. Delete 20
    tree.remove(20);

    cout << "After deleting 20: ";
    tree.sort();

    // 5. Traversals
    cout << "Pre-order traversal: ";
    tree.displayPreorder();

    cout << "Post-order traversal: ";
    tree.displayPostorder();

    cout << "Level-order traversal: ";
    tree.displayLevelOrder();

    // 6. Minimum and maximum
    tree.minNode();
    tree.maxNode();

    // 7. Height
    cout << "Tree height: "
         << tree.getTreeHeight() << endl;

    // 8. Update
    cout << "Updating 11 to 14: ";
    tree.update(11, 14);

    cout << "After updating: ";
    tree.sort();

    return 0;
}
