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
            if(((rear + 1) % MAX) == front) return;
            if(rear == -1) {
                rear = 0;
                front = 0;
                arr[rear] = data;
                return;
            }
            rear = (rear + 1) % MAX;
            arr[rear] = data;
        }

        int dequeue() {
            if(front == -1) return -1;
            int val = arr[front];
            if(front == rear) {
                front = -1;
                rear = -1;
            }
            else {
                front = (front + 1) % MAX;
            }
            return val;
        }

        bool isEmpty() {
            return (front == -1);
        }
        bool isFull() {
            return (((rear + 1) % MAX) == front);
        }

         void display() {
            int i = front;
            while(true) {
                cout << arr[i] << " ";
                if(i == rear) break;
                i = (i + 1) % MAX;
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
