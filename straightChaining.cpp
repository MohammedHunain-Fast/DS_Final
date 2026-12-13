#include <iostream>
using namespace std;

class Node {
public:
    int key, value;
    Node* next;
    Node(int k, int v) : key(k), value(v), next(nullptr) {}
};

class HashTable {
private:
    int size;
    int count;
    Node** table;

    int hashFunc(int k) {
        return k % size;
    }

    void resize() {
        int oldSize = size;
        size *= 2;
        Node** newTable = new Node*[size]();

        for (int i = 0; i < oldSize; i++) {
            Node* curr = table[i];
            while (curr != nullptr) {
                Node* next = curr->next;
                int idx = hashFunc(curr->key);
                curr->next = newTable[idx];
                newTable[idx] = curr;
                curr = next;
            }
        }
        delete[] table;
        table = newTable;
    }

public:
    HashTable(int s = 10) : size(s), count(0) {
        table = new Node*[size]();
    }

    void insert(int k, int v) {
        int idx = hashFunc(k);
        Node* n = new Node(k, v);
        n->next = table[idx];
        table[idx] = n;
        count++;

        if ((double)count / size > 0.7) {
            resize();
        }
    }

    int search(int k) {
        Node* curr = table[hashFunc(k)];
        while (curr != nullptr) {
            if (curr->key == k) return curr->value;
            curr = curr->next;
        }
        return -1;
    }

    void remove(int k) {
        int idx = hashFunc(k);
        Node* curr = table[idx];
        Node* prev = nullptr;

        while (curr != nullptr && curr->key != k) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == nullptr) return;

        if (prev == nullptr) table[idx] = curr->next;
        else prev->next = curr->next;

        delete curr;
        count--;
    }

    void print() {
        for (int i = 0; i < size; i++) {
            cout << i << ": ";
            Node* curr = table[i];
            while (curr != nullptr) {
                cout << "(" << curr->key << "," << curr->value << ") -> ";
                curr = curr->next;
            }
            cout << "NULL" << endl;
        }
    }

    ~HashTable() {
        for (int i = 0; i < size; i++) {
            Node* curr = table[i];
            while (curr != nullptr) {
                Node* next = curr->next;
                delete curr;
                curr = next;
            }
        }
        delete[] table;
    }
};

int main() {
    HashTable ht;
    ht.insert(0, 10);
    ht.insert(10, 20);
    ht.insert(20, 40);
    ht.insert(29, 30);

    ht.print();
    cout << "Search 20: " << ht.search(20) << endl;

    ht.remove(10);
    ht.print();
    return 0;
}
