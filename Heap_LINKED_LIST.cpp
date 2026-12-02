#include <iostream>
using namespace std;

// Node Class
class Node
{
public:
    int data;
    Node* left;
    Node* right;

    Node(int value)
    {
        data = value;
        left = NULL;
        right = NULL;
    }
};

// Max Heap Class
class MaxHeap
{
private:

    Node* root;

    // Count Total Nodes
    int countNodes(Node* current)
    {
        if (current == NULL)
            return 0;

        return 1 + countNodes(current->left)
                 + countNodes(current->right);
    }

    // Find Node Using Level Order Index
    Node* getNode(int index)
    {
        if (root == NULL || index < 1)
            return NULL;

        Node* current = root;

        int path[32];
        int length = 0;

        while (index > 1)
        {
            path[length++] = index % 2;
            index = index / 2;
        }

        for (int i = length - 1; i >= 0; i--)
        {
            if (current == NULL)
                return NULL;

            if (path[i] == 0)
                current = current->left;
            else
                current = current->right;
        }

        return current;
    }

    // Heapify Up
    void heapifyUp(int index)
    {
        while (index > 1)
        {
            Node* child = getNode(index);
            Node* parent = getNode(index / 2);

            if (child->data > parent->data)
            {
                int temp = child->data;
                child->data = parent->data;
                parent->data = temp;

                index = index / 2;
            }
            else
            {
                break;
            }
        }
    }

    // Heapify Down
    void heapifyDown(Node* current)
    {
        if (current == NULL)
            return;

        Node* largest = current;

        if (current->left != NULL &&
            current->left->data > largest->data)
        {
            largest = current->left;
        }

        if (current->right != NULL &&
            current->right->data > largest->data)
        {
            largest = current->right;
        }

        if (largest != current)
        {
            int temp = current->data;
            current->data = largest->data;
            largest->data = temp;

            heapifyDown(largest);
        }
    }

    // Search and Find Position
    int findIndex(Node* current, int value, int index)
    {
        if (current == NULL)
            return -1;

        if (current->data == value)
            return index;

        int found = findIndex(current->left, value, index * 2);

        if (found != -1)
            return found;

        return findIndex(current->right, value, index * 2 + 1);
    }

    // Clear Tree Helper
    void clearTree(Node* current)
    {
        if (current == NULL)
            return;

        clearTree(current->left);
        clearTree(current->right);

        delete current;
    }

    
public:

    // Constructor
    MaxHeap()
    {
        root = NULL;
    }

    // INSERT
    void insert(int value)
    {
        Node* newNode = new Node(value);

        int size = countNodes(root) + 1;

        if (root == NULL)
        {
            root = newNode;
            return;
        }

        Node* parent = getNode(size / 2);

        if (size % 2 == 0)
            parent->left = newNode;
        else
            parent->right = newNode;

        heapifyUp(size);
    }

    // DELETE ROOT
    void deleteRoot()
    {
        if (root == NULL)
        {
            cout << "Heap is empty." << endl;
            return;
        }

        int size = countNodes(root);

        if (size == 1)
        {
            delete root;
            root = NULL;
            return;
        }

        Node* lastNode = getNode(size);
        Node* parent = getNode(size / 2);

        root->data = lastNode->data;

        if (size % 2 == 0)
            parent->left = NULL;
        else
            parent->right = NULL;

        delete lastNode;

        heapifyDown(root);
    }

    // SEARCH
    bool search(int value)
    {
        return findIndex(root, value, 1) != -1;
    }

    // DELETE SPECIFIC VALUE
    void deleteValue(int value)
    {
        int index = findIndex(root, value, 1);

        if (index == -1)
        {
            cout << "Value not found." << endl;
            return;
        }

        int size = countNodes(root);

        if (size == 1)
        {
            delete root;
            root = NULL;
            return;
        }

        Node* target = getNode(index);
        Node* lastNode = getNode(size);

        if (target == lastNode)
        {
            Node* parent = getNode(size / 2);

            if (size % 2 == 0)
                parent->left = NULL;
            else
                parent->right = NULL;

            delete lastNode;
            return;
        }

        target->data = lastNode->data;

        Node* parent = getNode(size / 2);

        if (size % 2 == 0)
            parent->left = NULL;
        else
            parent->right = NULL;

        delete lastNode;

        if (index > 1 &&
            target->data > getNode(index / 2)->data)
        {
            heapifyUp(index);
        }
        else
        {
            heapifyDown(target);
        }
    }

    // GET MAXIMUM
    void getMax()
    {
        if (root == NULL)
        {
            cout << "Heap is empty." << endl;
            return;
        }

        cout << "Maximum value: " << root->data << endl;
    }

    // UPDATE VALUE
    void update(int oldValue, int newValue)
    {
        int index = findIndex(root, oldValue, 1);

        if (index == -1)
        {
            cout << "Value not found." << endl;
            return;
        }

        Node* current = getNode(index);

        current->data = newValue;

        if (index > 1 &&
            current->data > getNode(index / 2)->data)
        {
            heapifyUp(index);
        }
        else
        {
            heapifyDown(current);
        }
    }

    // DISPLAY
    void display()
    {
        int size = countNodes(root);

        for (int i = 1; i <= size; i++)
        {
            cout << getNode(i)->data << " ";
        }

        cout << endl;
    }

    // SIZE
    int size()
    {
        return countNodes(root);
    }

    // CHECK EMPTY
    bool isEmpty()
    {
        return root == NULL;
    }

    // CLEAR HEAP
    void clear()
    {
        clearTree(root);
        root = NULL;
    }

    // DESTRUCTOR
    ~MaxHeap()
    {
        clearTree(root);
        root = NULL;
    }
};

int main()
{
    MaxHeap heap;

    // Insertion
    heap.insert(10);
    heap.insert(5);
    heap.insert(3);
    heap.insert(2);
    heap.insert(4);
    heap.insert(15);

    cout << "Initial Heap: ";
    heap.display();

    // Maximum
    heap.getMax();

    // Search
    if (heap.search(5))
        cout << "5 Found" << endl;
    else
        cout << "5 Not Found" << endl;

    // Insert
    heap.insert(20);

    cout << "After Insertion: ";
    heap.display();

    // Delete Root
    heap.deleteRoot();

    cout << "After Deleting Root: ";
    heap.display();

    // Delete Specific Value
    heap.deleteValue(4);

    cout << "After Deleting 4: ";
    heap.display();

    // Update
    heap.update(5, 25);

    cout << "After Updating 5 to 25: ";
    heap.display();

    // Size
    cout << "Heap Size: " << heap.size() << endl;

    // Check Empty
    if (heap.isEmpty())
        cout << "Heap is Empty" << endl;
    else
        cout << "Heap is Not Empty" << endl;

    // Clear
    heap.clear();

    cout << "After Clearing: ";
    heap.display();

    return 0;
}
