
#include <iostream>
using namespace std;

class Heap
{
private:

    int heap[100];// int *heap;
    int heapSize;
    int heapType;  // 1 = MaxHeap, 2 = MinHeap
 // int capacity;

    // COMPARISON FUNCTION
    bool compare(int a, int b)
    {
        if (heapType == 1)
            return a > b;  // MaxHeap

        else
            return a < b;  // MinHeap
    }

    // HEAPIFY UP
    void heapifyUp(int index)
    {
        while (index > 1)
        {
            int parent = index / 2;

            if (compare(heap[index], heap[parent]))
            {
                int temp = heap[index];
                heap[index] = heap[parent];
                heap[parent] = temp;

                index = parent;
            }
            else
            {
                break;
            }
        }
    }

    // HEAPIFY DOWN
    void heapifyDown(int index)
    {
        int best = index;

        int left = 2 * index;
        int right = 2 * index + 1;

        if (left <= heapSize &&
            compare(heap[left], heap[best]))
        {
            best = left;
        }

        if (right <= heapSize &&
            compare(heap[right], heap[best]))
        {
            best = right;
        }

        if (best != index)
        {
            int temp = heap[index];
            heap[index] = heap[best];
            heap[best] = temp;

            heapifyDown(best);
        }
    }

    // FIND INDEX
    int findIndex(int value)
    {
        for (int i = 1; i <= heapSize; i++)
        {
            if (heap[i] == value)
                return i;
        }

        return -1;
    }

public:

    // CONSTRUCTOR
    Heap(int type)// , int cap);
    {
        heapSize = 0;
        heapType = type;
     // capacity=cap;
     //   heap=new int[capacity];
    }

    // INSERT
    void insert(int value)
    {
        if (heapSize == 99)
        {
            cout << "Heap is full." << endl;
            return;
        }

        heapSize++;
        heap[heapSize] = value;

        heapifyUp(heapSize);
    }

    // DELETE ROOT
    void deleteRoot()
    {
        if (heapSize == 0)
        {
            cout << "Heap is empty." << endl;
            return;
        }

        heap[1] = heap[heapSize];
        heapSize--;

        if (heapSize > 0)
            heapifyDown(1);
    }

    // SEARCH
    bool search(int value)
    {
        return findIndex(value) != -1;
    }

    // DELETE SPECIFIC VALUE
    void deleteValue(int value)
    {
        int index = findIndex(value);

        if (index == -1)
        {
            cout << "Value not found." << endl;
            return;
        }

        if (index == heapSize)
        {
            heapSize--;
            return;
        }

        heap[index] = heap[heapSize];
        heapSize--;

        if (index > 1 &&
            compare(heap[index], heap[index / 2]))
        {
            heapifyUp(index);
        }
        else
        {
            heapifyDown(index);
        }
    }

    // GET ROOT VALUE
    void getRoot()
    {
        if (heapSize == 0)
        {
            cout << "Heap is empty." << endl;
            return;
        }

        if (heapType == 1)
            cout << "Maximum value: " << heap[1] << endl;
        else
            cout << "Minimum value: " << heap[1] << endl;
    }

    // UPDATE
    void update(int oldValue, int newValue)
    {
        int index = findIndex(oldValue);

        if (index == -1)
        {
            cout << "Value not found." << endl;
            return;
        }

        heap[index] = newValue;

        if (index > 1 &&
            compare(heap[index], heap[index / 2]))
        {
            heapifyUp(index);
        }
        else
        {
            heapifyDown(index);
        }
    }

    // DISPLAY
    void display()
    {
        for (int i = 1; i <= heapSize; i++)
        {
            cout << heap[i] << " ";
        }

        cout << endl;
    }

    // SIZE
    int size()
    {
        return heapSize;
    }

    // CHECK EMPTY
    bool isEmpty()
    {
        return heapSize == 0;
    }

    // CLEAR
    void clear()
    {
        heapSize = 0;
    }
};

int main()
{
    int choice;

    cout << "Choose Heap Type:" << endl;
    cout << "1. MaxHeap" << endl;
    cout << "2. MinHeap" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice." << endl;
        return 0;
    }

    Heap heap(choice); //  ,100);

    int n, value;

    cout << "How many values do you want to insert? ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter value: ";
        cin >> value;

        heap.insert(value);
    }

    cout << "\nHeap: ";
    heap.display();

    heap.getRoot();

    cout << "\nEnter value to search: ";
    cin >> value;

    if (heap.search(value))
        cout << "Value Found." << endl;
    else
        cout << "Value Not Found." << endl;

    cout << "\nEnter value to delete: ";
    cin >> value;

    heap.deleteValue(value);

    cout << "After Deletion: ";
    heap.display();

    cout << "\nEnter old value and new value to update: ";
    int oldValue, newValue;
    cin >> oldValue >> newValue;

    heap.update(oldValue, newValue);

    cout << "After Update: ";
    heap.display();

    cout << "\nDeleting Root..." << endl;
    heap.deleteRoot();

    cout << "After Deleting Root: ";
    heap.display();

    cout << "Heap Size: " << heap.size() << endl;

    if (heap.isEmpty())
        cout << "Heap is Empty." << endl;
    else
        cout << "Heap is Not Empty." << endl;

    heap.clear();

    cout << "After Clearing: ";
    heap.display();

    return 0;
}
