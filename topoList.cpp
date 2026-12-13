#include <iostream>
#include <queue>
using namespace std;


class Node {
	public:
		int vertex;
		Node* next;
};

const int V = 5;
Node* graph[V];

void insert(int u, int v) {
	Node* n = new Node;
	n -> vertex = v;
	n -> next = graph[u];
	graph[u] = n;
}

void addEdge(int u, int v) {
	insert(u, v);
}

void topoSort() {
	int indegree[V] = {0};
	for(int u = 0; u < V; u++) {
		Node* temp = graph[u];
		while(temp != nullptr) {
			int v = temp -> vertex;
			indegree[v]++;
			temp = temp -> next;
		}
	}
	
	queue<int> q;
	for(int u = 0; u < V; u++) {
		if(indegree[u] == 0) q.push(u);
	}
	
	int count = 0;
	while(!q.empty()) {
		int u = q.front();
		q.pop();
		cout << u << " ";
		count++;
		
		Node* temp = graph[u];
		while(temp != nullptr) {
			int v = temp -> vertex;
			indegree[v]--;
			if(indegree[temp -> vertex] == 0) q.push(v);
			temp = temp -> next;
		}
	}
	cout << endl;
	if (count != V) {
    	cout << "Graph has a cycle, no topological Order!" << endl;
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
	
	topoSort();

	return 0;
}
