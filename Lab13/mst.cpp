#include <iostream>
using namespace std;

const int MAX = 100;
const int MAX_EDGES = 1000;

// Adjacency list node
struct Node {
    int vertex, weight;
    Node* next;
};

// Edge structure
struct Edge {
    int src, dest, weight;
};

// Min-heap element
struct HeapNode {
    int vertex, weight;
};

// Disjoint Set Union
struct DSU {
    int parent[MAX];
    int rank[MAX];

    void initialize(int n) {
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 0;
        }
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    bool unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY)
            return false;

        if (rank[rootX] < rank[rootY])
            parent[rootX] = rootY;
        else if (rank[rootX] > rank[rootY])
            parent[rootY] = rootX;
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }

        return true;
    }
};

// Weighted undirected graph
class Graph {
    int V, edgeCount;
    Node* adj[MAX];
    Edge edges[MAX_EDGES];

    void addNode(int u, int v, int w) {
        Node* newNode = new Node;
        newNode->vertex = v;
        newNode->weight = w;
        newNode->next = adj[u];
        adj[u] = newNode;
    }

    // Swap two heap elements
    void swapHeap(HeapNode& a, HeapNode& b) {
        HeapNode temp = a;
        a = b;
        b = temp;
    }

    // Restore min-heap property
    void heapifyDown(HeapNode heap[], int size, int i) {
        int smallest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < size && heap[left].weight < heap[smallest].weight)
            smallest = left;

        if (right < size && heap[right].weight < heap[smallest].weight)
            smallest = right;

        if (smallest != i) {
            swapHeap(heap[i], heap[smallest]);
            heapifyDown(heap, size, smallest);
        }
    }

    void insertHeap(HeapNode heap[], int& size, int vertex, int weight) {
        int i = size++;

        heap[i].vertex = vertex;
        heap[i].weight = weight;

        while (i > 0) {
            int parent = (i - 1) / 2;

            if (heap[parent].weight <= heap[i].weight)
                break;

            swapHeap(heap[parent], heap[i]);
            i = parent;
        }
    }

    HeapNode extractMin(HeapNode heap[], int& size) {
        HeapNode result = heap[0];

        heap[0] = heap[size - 1];
        size--;

        if (size > 0)
            heapifyDown(heap, size, 0);

        return result;
    }

    // Sort edges by weight using insertion sort
    void sortEdges() {
        for (int i = 1; i < edgeCount; i++) {
            Edge key = edges[i];
            int j = i - 1;

            while (j >= 0 && edges[j].weight > key.weight) {
                edges[j + 1] = edges[j];
                j--;
            }

            edges[j + 1] = key;
        }
    }

public:
    Graph(int n) {
        V = n;
        edgeCount = 0;

        for (int i = 0; i < MAX; i++)
            adj[i] = nullptr;
    }

    void addEdge(int u, int v, int w) {
        addNode(u, v, w);
        addNode(v, u, w);

        edges[edgeCount].src = u;
        edges[edgeCount].dest = v;
        edges[edgeCount].weight = w;

        edgeCount++;
    }

    void displayGraph() {
        cout << "\nAdjacency List:\n";

        for (int i = 0; i < V; i++) {
            cout << i << " -> ";

            Node* current = adj[i];

            while (current != nullptr) {
                cout << "(" << current->vertex
                     << ", " << current->weight << ") ";
                current = current->next;
            }

            cout << endl;
        }
    }

    // Prim's Algorithm
    int prim(Edge mst[]) {
        bool visited[MAX] = {false};
        HeapNode heap[MAX_EDGES + MAX];
        int heapSize = 0;

        int count = 0;
        int totalCost = 0;

        insertHeap(heap, heapSize, 0, 0);

        while (heapSize > 0 && count < V) {
            HeapNode current = extractMin(heap, heapSize);
            int u = current.vertex;

            if (visited[u])
                continue;

            visited[u] = true;

            if (current.weight != 0) {
                mst[count - 1].dest = u;
                mst[count - 1].weight = current.weight;
                totalCost += current.weight;
            }

            count++;

            Node* temp = adj[u];

            while (temp != nullptr) {
                if (!visited[temp->vertex]) {
                    insertHeap(heap, heapSize, temp->vertex, temp->weight);

                    // Store the source of this candidate in a parallel parent array below
                }

                temp = temp->next;
            }
        }

        return totalCost;
    }

    // Prim's Algorithm with parent tracking
    int primMST(Edge mst[]) {
        bool visited[MAX] = {false};
        int key[MAX];
        int parent[MAX];

        HeapNode heap[MAX_EDGES + MAX];
        int heapSize = 0;

        for (int i = 0; i < V; i++) {
            key[i] = 2147483647;
            parent[i] = -1;
        }

        key[0] = 0;
        insertHeap(heap, heapSize, 0, 0);

        int count = 0;
        int totalCost = 0;

        while (heapSize > 0) {
            HeapNode current = extractMin(heap, heapSize);
            int u = current.vertex;

            if (visited[u])
                continue;

            visited[u] = true;

            if (parent[u] != -1) {
                mst[count].src = parent[u];
                mst[count].dest = u;
                mst[count].weight = key[u];

                totalCost += key[u];
                count++;
            }

            Node* temp = adj[u];

            while (temp != nullptr) {
                int v = temp->vertex;
                int w = temp->weight;

                if (!visited[v] && w < key[v]) {
                    key[v] = w;
                    parent[v] = u;
                    insertHeap(heap, heapSize, v, w);
                }

                temp = temp->next;
            }
        }

        cout << "\nPrim's Algorithm:\n";

        for (int i = 0; i < count; i++) {
            cout << mst[i].src << " - " << mst[i].dest << " : " << mst[i].weight << endl;
        }

        cout << "Total MST Cost: " << totalCost << endl;

        return totalCost;
    }

    // Kruskal's Algorithm
    int kruskalMST(Edge mst[]) {
        sortEdges();

        DSU dsu;
        dsu.initialize(V);

        int count = 0;
        int totalCost = 0;

        for (int i = 0; i < edgeCount && count < V - 1; i++) {
            Edge current = edges[i];

            if (dsu.unite(current.src, current.dest)) {
                mst[count++] = current;
                totalCost += current.weight;
            }
        }

        cout << "\nKruskal's Algorithm:\n";

        for (int i = 0; i < count; i++) {
            cout << mst[i].src << " - " << mst[i].dest
                 << " : " << mst[i].weight << endl;
        }

        cout << "Total MST Cost: " << totalCost << endl;

        return totalCost;
    }

    void compareMST(Edge primEdges[], Edge kruskalEdges[], int primCost, int kruskalCost) {
        bool identical = true;

        for (int i = 0; i < V - 1; i++) {
            bool found = false;

            for (int j = 0; j < V - 1; j++) {
                bool same =
                    (primEdges[i].src == kruskalEdges[j].src &&
                     primEdges[i].dest == kruskalEdges[j].dest) ||
                    (primEdges[i].src == kruskalEdges[j].dest &&
                     primEdges[i].dest == kruskalEdges[j].src);

                if (same) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                identical = false;
                break;
            }
        }

        cout << "\nMST Comparison:\n";

        cout << "Same MST Cost: "
             << (primCost == kruskalCost ? "Yes" : "No") << endl;

        cout << "Identical Edge Sets: "
             << (identical ? "Yes" : "No") << endl;
    }

    ~Graph() {
        for (int i = 0; i < V; i++) {
            Node* current = adj[i];

            while (current != nullptr) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};

int main() {
    int N, E;

    cout << "Enter number of vertices and edges: ";
    cin >> N >> E;

    if (N < 1 || N > MAX || E < 0 || E > MAX_EDGES) {
        cout << "Invalid graph size\n";
        return 1;
    }

    Graph graph(N);

    cout << "Enter edges (source destination weight):\n";

    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        if (u < 0 || u >= N || v < 0 || v >= N ||
            u == v || w < 0) {
            cout << "Invalid edge\n";
            return 1;
        }

        graph.addEdge(u, v, w);
    }

    graph.displayGraph();

    Edge primEdges[MAX];
    Edge kruskalEdges[MAX];

    int primCost = graph.primMST(primEdges);
    int kruskalCost = graph.kruskalMST(kruskalEdges);

    graph.compareMST(primEdges, kruskalEdges, primCost, kruskalCost);

    return 0;
}