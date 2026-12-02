
#include<iostream>
using namespace std;

class HashTableEntry {
public:
    int key;
    int value;

    HashTableEntry(int k, int v) : key(k), value(v) {}
};

class HashMapTable {
private:
    static const int TABLE_SIZE = 11;
    HashTableEntry **table;

public:

    HashMapTable() {
        table = new HashTableEntry*[TABLE_SIZE]();
    }

    int HashFunc(int k) {
        return k % TABLE_SIZE;
    }

    // Insert using Quadratic Probing
    void Insert(int k, int v) {
        int i = 0;
        int hash = HashFunc(k);

        while (table[hash] != NULL && table[hash]->key != k && i < TABLE_SIZE) {
            i++;
            hash = (HashFunc(k) + i * i) % TABLE_SIZE;
        }

        if (i == TABLE_SIZE) {
            cout << "Hash Table is Full!" << endl;
            return;
        }

        if (table[hash] != NULL) {
            delete table[hash];
        }

        table[hash] = new HashTableEntry(k, v);
    }

    // Search using Quadratic Probing
    int SearchKey(int k) {
        int i = 0;
        int hash = HashFunc(k);

        while (table[hash] != NULL && i < TABLE_SIZE) {

            if (table[hash]->key == k) {
                return table[hash]->value;
            }

            i++;
            hash = (HashFunc(k) + i * i) % TABLE_SIZE;
        }

        return -1;
    }

    // Remove using Quadratic Probing
    void Remove(int k) {
        int i = 0;
        int hash = HashFunc(k);

        while (table[hash] != NULL && i < TABLE_SIZE) {

            if (table[hash]->key == k) {
                delete table[hash];
                table[hash] = NULL;
                return;
            }

            i++;
            hash = (HashFunc(k) + i * i) % TABLE_SIZE;
        }
    }

    void PrintTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {

            if (table[i] != NULL) {
                cout << "Index " << i << ": Key="
                     << table[i]->key << ", Value="
                     << table[i]->value << endl;
            }
            else {
                cout << "Index " << i << ": Empty" << endl;
            }
        }
    }

    ~HashMapTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (table[i] != NULL) {
                delete table[i];
            }
        }

        delete[] table;
    }
};

int main() {
    HashMapTable hashTable;

    hashTable.Insert(0, 10);
    hashTable.Insert(2, 20);
    hashTable.Insert(11, 30);

    cout << "Hash Table After Insertions:" << endl;
    hashTable.PrintTable();

    int value = hashTable.SearchKey(2);

    if (value != -1) {
        cout << "Value for key 2: " << value << endl;
    }
    else {
        cout << "Key 2 not found." << endl;
    }

    hashTable.Remove(2);

    cout << "Hash Table After Removal:" << endl;
    hashTable.PrintTable();

    return 0;
}
