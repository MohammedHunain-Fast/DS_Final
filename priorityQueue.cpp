#include <iostream>
using namespace std;

class PriorityQueue {
private:
    int arr[100];
    int size;

    void heapifyDown(int i) {
        while (i <= size) {
            int left = 2 * i;
            int right = 2 * i + 1;
            int largest = i;

            if (left <= size && arr[left] > arr[largest]) {
                largest = left;
            }
            if (right <= size && arr[right] > arr[largest]) {
                largest = right;
            }

            if (largest != i) {
                swap(arr[i], arr[largest]);
                i = largest;
            } else {
                break;
            }
        }
    }

public:
    PriorityQueue() {
        arr[0] = -1;
        size = 0;
    }

    // Insert element with priority (push)
    void push(int val) {
        if (size >= 99) return; // Prevent overflow

        size++;
        int idx = size;
        arr[idx] = val;

        while (idx > 1) {
            int parent = idx / 2;
            if (arr[parent] < arr[idx]) {
                swap(arr[parent], arr[idx]);
                idx = parent;
            } else {
                break;
            }
        }
    }

    // Remove highest-priority element (pop)
    void pop() {
        if (empty()) return;

        arr[1] = arr[size];
        size--;
        heapifyDown(1);
    }

    // Return highest-priority element without removing it (top)
    int top() {
        if (empty()) return -1;
        return arr[1];
    }

    bool empty() {
        return size == 0;
    }

    int getSize() {
        return size;
    }
};

int main() {
    PriorityQueue pq;
    pq.push(50);
    pq.push(55);
    pq.push(53);
    pq.push(52);
    pq.push(54);

    cout << "Top priority: " << pq.top() << endl; // 55

    while (!pq.empty()) {
        cout << pq.top() << " ";
        pq.pop();
    }
    cout << endl; // Outputs: 55 54 53 52 50

    return 0;
}
