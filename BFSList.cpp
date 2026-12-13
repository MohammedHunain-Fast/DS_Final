#include <iostream>
#include <queue>
using namespace std;

const int V = 5;

struct Node {
    int vertex;
    Node* next;
};

Node* adj[V];
bool visited[V];

Node* createNode(int v) {
    Node* newNode = new Node();
    newNode->vertex = v;
    newNode->next = nullptr;
    return newNode;
}

void addEdge(int u, int v) {
    // Insert v at the head of u's list
    Node* newNode = createNode(v);
    newNode->next = adj[u];
    adj[u] = newNode;

    // Insert u at the head of v's list
    newNode = createNode(u);
    newNode->next = adj[v];
    adj[v] = newNode;
}

void BFS(int start) {
    queue<int> q;
    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << u << " ";

        Node* temp = adj[u];
        while (temp != nullptr) {
            int v = temp->vertex;
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
            temp = temp->next;
        }
    }
}

int main() {
    addEdge(0, 1);
    addEdge(0, 4);
    addEdge(1, 2);
    addEdge(1, 3);
    addEdge(1, 4);
    addEdge(2, 3);
    addEdge(3, 4);

    BFS(0);
    return 0;
}
