#include <iostream>
using namespace std;

class Node {
public:
    int vertex;
    int weight;
    Node* next;
};

const int V = 6;
const int INF = 9999;
Node* graph[V];

void insert(int u, int v, int w) {
    Node* n = new Node;
    n->vertex = v;
    n->weight = w;
    n->next = graph[u];
    graph[u] = n;
}

void addEdge(int u, int v, int w) {
    insert(u, v, w);
    insert(v, u, w);
}

void primMST() {
    int key[V];
    int parent[V];
    bool inMST[V];

    for (int i = 0; i < V; i++) {
        key[i] = INF;
        inMST[i] = false;
    }
    key[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < V - 1; count++) {
        int u = -1;
        for (int v = 0; v < V; v++) {
            if (!inMST[v] && (u == -1 || key[v] < key[u])) {
                u = v;
            }
        }
        inMST[u] = true;

        Node* temp = graph[u];
        while (temp != nullptr) {
            int v = temp->vertex;
            int w = temp->weight;
            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
            }
            temp = temp->next;
        }
    }

    int total = 0;
    cout << "Edge   Weight" << endl;
    for (int i = 1; i < V; i++) {
        cout << parent[i] << "-" << i << "   " << key[i] << endl;
        total += key[i];
    }
    cout << total << endl;
}

int main() {
    addEdge(0, 1, 4);
    addEdge(0, 2, 2);
    addEdge(1, 2, 1);
    addEdge(1, 3, 5);
    addEdge(2, 3, 8);
    addEdge(2, 4, 10);
    addEdge(3, 4, 2);
    addEdge(3, 5, 6);
    addEdge(4, 5, 3);

    primMST();
    return 0;
}
