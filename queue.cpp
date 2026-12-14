#include <iostream>
#define MAX 5
using namespace std;

class Queue {
    public:
        int front;
        int rear;
        int arr[MAX];

        Queue() : front(-1), rear(-1) {}
    
        void enqueue(int data) {
            if(rear == MAX - 1) return;
            if(rear == -1) {
                arr[++rear] = data;
                front++;
                return;
            }
            arr[++rear] = data;
        }

        int dequeue() {
            if(front == -1 || front > rear) return -1;
            int val = arr[front];
            front++;
            return val;
        }

        bool isEmpty() {
            return (front = -1 || front > rear);
        }
        bool isFull() {
            return (rear == MAX - 1);
        }

         void display() {
            for(int i = front; i <= rear; i++) {
                cout << arr[i] << " ";
            }
            cout << "\n";
        }

};

int main() {
    Queue q;
    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);
    q.enqueue(4);
    cout << "Dequeued:" << q.dequeue() << "\n";
    q.display();

    return 0;
}
