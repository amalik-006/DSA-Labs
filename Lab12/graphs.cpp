#include <iostream>
using namespace std;

// Adjacency list node
struct Edge {
    int vertex;
    int id;
    Edge* next;

    Edge(int v, int edgeId) {
        vertex = v;
        id = edgeId;
        next = nullptr;
    }
};

// Graph using linked-list adjacency representation
struct Graph {
    int vertices;
    Edge** adjacency;

    Graph(int n) {
        vertices = n;
        adjacency = new Edge*[n];

        for (int i = 0; i < n; i++)
            adjacency[i] = nullptr;
    }

    // Add an undirected edge
    void addEdge(int u, int v, int id) {
        Edge* first = new Edge(v, id);
        first->next = adjacency[u];
        adjacency[u] = first;

        Edge* second = new Edge(u, id);
        second->next = adjacency[v];
        adjacency[v] = second;
    }

    // Display adjacency list of every vertex
    void display() {
        cout << "\nAdjacency List:\n";

        for (int i = 0; i < vertices; i++) {
            cout << i << " -> ";

            Edge* current = adjacency[i];

            while (current) {
                cout << current->vertex << " ";
                current = current->next;
            }

            cout << endl;
        }
    }

    // Perform Breadth First Search using a manually implemented queue
    void BFS(int start) {
        bool* visited = new bool[vertices]();
        int* queue = new int[vertices];

        int front = 0;
        int rear = 0;

        visited[start] = true;
        queue[rear++] = start;

        cout << "BFS Traversal: ";

        while (front < rear) {
            int currentVertex = queue[front++];

            cout << currentVertex << " ";

            Edge* current = adjacency[currentVertex];

            // Visit all unvisited adjacent vertices
            while (current) {
                int neighbor = current->vertex;

                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    queue[rear++] = neighbor;
                }

                current = current->next;
            }
        }

        cout << endl;

        delete[] visited;
        delete[] queue;
    }

    // Recursive DFS helper function
    void DFSHelper(int vertex, bool visited[]) {
        visited[vertex] = true;

        cout << vertex << " ";

        Edge* current = adjacency[vertex];

        // Explore each unvisited adjacent vertex
        while (current) {
            int neighbor = current->vertex;

            if (!visited[neighbor])
                DFSHelper(neighbor, visited);

            current = current->next;
        }
    }

    // Start DFS from the user-selected vertex
    void DFS(int start) {
        bool* visited = new bool[vertices]();

        cout << "DFS Traversal: ";
        DFSHelper(start, visited);
        cout << endl;

        delete[] visited;
    }

    // DFS helper for detecting cycles using parent edge tracking
    bool cycleHelper(int vertex, int parentEdge, bool visited[]) {
        visited[vertex] = true;

        Edge* current = adjacency[vertex];

        while (current) {
            int neighbor = current->vertex;

            // Ignore the edge through which the current vertex was reached
            if (current->id == parentEdge) {
                current = current->next;
                continue;
            }

            // An already visited neighbor indicates a cycle
            if (visited[neighbor])
                return true;

            if (cycleHelper(neighbor, current->id, visited))
                return true;

            current = current->next;
        }

        return false;
    }

    // Check every connected component for cycles
    bool hasCycle() {
        bool* visited = new bool[vertices]();

        for (int i = 0; i < vertices; i++) {
            if (!visited[i]) {
                if (cycleHelper(i, -1, visited)) {
                    delete[] visited;
                    return true;
                }
            }
        }

        delete[] visited;
        return false;
    }

    // Release all dynamically allocated adjacency nodes
    void destroy() {
        for (int i = 0; i < vertices; i++) {
            Edge* current = adjacency[i];

            while (current) {
                Edge* temp = current;
                current = current->next;
                delete temp;
            }
        }

        delete[] adjacency;
    }
};

int main() {
    int n, e;

    cout << "Enter number of vertices: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of vertices\n";
        return 0;
    }

    cout << "Enter number of edges: ";
    cin >> e;

    if (e < 0) {
        cout << "Invalid number of edges\n";
        return 0;
    }

    Graph graph(n);

    cout << "\nEnter edges (u v):\n";

    // Read edges and construct the undirected graph
    for (int i = 0; i < e; i++) {
        int u, v;
        cin >> u >> v;

        if (u < 0 || u >= n || v < 0 || v >= n) {
            cout << "Invalid edge. Enter vertices between 0 and "
                 << n - 1 << endl;

            graph.destroy();
            return 0;
        }

        graph.addEdge(u, v, i);
    }

    graph.display();

    int start;

    cout << "\nEnter starting vertex: ";
    cin >> start;

    if (start < 0 || start >= n) {
        cout << "Invalid starting vertex\n";
        graph.destroy();
        return 0;
    }

    // Perform both traversals from the selected starting vertex
    graph.BFS(start);
    graph.DFS(start);

    // Display final cycle detection result
    cout << "Cycle Detection:\n";

    if (graph.hasCycle())
        cout << "Cycle Detected in Graph\n";
    else
        cout << "No Cycle Found in Graph\n";

    graph.destroy();

    return 0;
}