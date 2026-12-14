#include <iostream>

using namespace std;

const int V = 6;
int graph[V][V];
int parent[V];
const int INF = 9999;

void addEdge(int u, int v, int w) {
	graph[u][v] = w;
	graph[v][u] = w;
}

int findSet(int x) {
	while(parent[x] != x) {
		x = parent[x];
	}
	return x;
}

void kruskalMST() {
	for(int i = 0; i < V; i++) {
		parent[i] = i;
	}
	int total = 0, count = 0;
	cout << "Edge   Weight" << endl;
	while(count < V - 1) {
		int min = INF, u = -1, v = -1;
		
		for(int i = 0; i < V; i++) {
			for(int j = i + 1; j < V; j++) {
				if(graph[i][j] != 0 && findSet(i) != findSet(j) && graph[i][j] < min) {
					min = graph[i][j];
					u = i;
					v = j;
				}
			}
		}
		
		if(u == -1) break;
		int a = findSet(u);
		int b = findSet(v);
	
		parent[a] = b;
		cout << u << " - " << v << "   " << min << endl;
		total += min;
		count++;
		
	}
	cout << "total Weight of mst = " << total << endl;
	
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

    kruskalMST();
    
    return 0;
}
