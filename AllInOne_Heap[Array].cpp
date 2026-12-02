

#include <iostream>
using namespace std;

class MaxHeap
{
private:

    int heap[100];
    int heapSize;

    // HEAPIFY UP
    void heapifyUp(int index)
    {
        while (index > 1)
        {
            int parent = index / 2;

            if (heap[index] > heap[parent])
            // Min Heap: if (heap[index] < heap[parent])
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
        int largest = index;
        // Min Heap: int smallest = index;

        int left = 2 * index;
        int right = 2 * index + 1;

        if (left <= heapSize &&
            heap[left] > heap[largest])
        // Min Heap:
        // if (left <= heapSize && heap[left] < heap[smallest])
        {
            largest = left;
            // Min Heap: smallest = left;
        }

        if (right <= heapSize &&
            heap[right] > heap[largest])
        // Min Heap:
        // if (right <= heapSize && heap[right] < heap[smallest])
        {
            largest = right;
            // Min Heap: smallest = right;
        }

        if (largest != index)
        // Min Heap: if (smallest != index)
        {
            int temp = heap[index];
            heap[index] = heap[largest];
            heap[largest] = temp;

            // Min Heap:
            // heap[index] = heap[smallest];
            // heap[smallest] = temp;

            heapifyDown(largest);
            // Min Heap: heapifyDown(smallest);
        }
    }

    // SEARCH AND FIND POSITION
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
    MaxHeap()
    {
        heapSize = 0;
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

        if (heapSize == 1)
        {
            heapSize = 0;
            return;
        }

        heap[1] = heap[heapSize];

        heapSize--;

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
            heap[index] > heap[index / 2])
        // Min Heap:
        // if (index > 1 && heap[index] < heap[index / 2])
        {
            heapifyUp(index);
        }
        else
        {
            heapifyDown(index);
        }
    }

    // GET MAXIMUM
    void getMax()
    {
        if (heapSize == 0)
        {
            cout << "Heap is empty." << endl;
            return;
        }

        cout << "Maximum value: " << heap[1] << endl;

        // Min Heap:
        // Rename function to getMin()
        // cout << "Minimum value: " << heap[1] << endl;
    }

    // UPDATE VALUE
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
            heap[index] > heap[index / 2])
        // Min Heap:
        // if (index > 1 && heap[index] < heap[index / 2])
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

    // CLEAR HEAP
    void clear()
    {
        heapSize = 0;
    }

    // DESTRUCTOR
    ~MaxHeap()
    {
        heapSize = 0;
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
