// Graph.cpp
// Implementation of Dijkstra's Shortest Path Algorithm

#include "Graph.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <limits>

using namespace std;

Graph::Graph(int v) {
    vertices = v;
    adjMatrix.resize(v, vector<int>(v, INF));
    nodeNames.resize(v);
    
    // Initialize diagonal to 0
    for (int i = 0; i < v; i++) {
        adjMatrix[i][i] = 0;
        nodeNames[i] = "Node" + to_string(i);
    }
}

void Graph::addEdge(int u, int v, int weight) {
    if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
        adjMatrix[u][v] = weight;
        adjMatrix[v][u] = weight; // Undirected graph
    }
}

void Graph::setNodeName(int index, string name) {
    if (index >= 0 && index < vertices) {
        nodeNames[index] = name;
    }
}

int Graph::minDistance(const vector<int>& dist, const vector<bool>& visited) {
    int min = INF;
    int minIndex = -1;
    
    for (int v = 0; v < vertices; v++) {
        if (!visited[v] && dist[v] <= min) {
            min = dist[v];
            minIndex = v;
        }
    }
    
    return minIndex;
}

void Graph::printPath(const vector<int>& parent, int j) {
    if (parent[j] == -1) {
        cout << nodeNames[j];
        return;
    }
    
    printPath(parent, parent[j]);
    cout << " -> " << nodeNames[j];
}

void Graph::printSolution(const vector<int>& dist, const vector<int>& parent, int src) {
    cout << "\n================================================================\n";
    cout << "           SHORTEST PATHS FROM " << nodeNames[src] << "\n";
    cout << "================================================================\n";
    cout << left << setw(15) << "Destination" 
         << setw(12) << "Distance" 
         << "Path\n";
    cout << "----------------------------------------------------------------\n";
    
    for (int i = 0; i < vertices; i++) {
        if (i != src) {
            cout << left << setw(15) << nodeNames[i];
            
            if (dist[i] == INF) {
                cout << setw(12) << "INF" << "No path\n";
            } else {
                cout << setw(12) << dist[i];
                printPath(parent, i);
                cout << "\n";
            }
        }
    }
    
    cout << "================================================================\n\n";
}

void Graph::dijkstra(int src) {
    cout << "\n>> Running DIJKSTRA'S ALGORITHM from " << nodeNames[src] << "...\n";
    
    vector<int> dist(vertices, INF);
    vector<bool> visited(vertices, false);
    vector<int> parent(vertices, -1);
    
    dist[src] = 0;
    
    cout << "\nStep-by-step execution:\n";
    cout << "----------------------------------------------------------------\n";
    
    for (int count = 0; count < vertices - 1; count++) {
        int u = minDistance(dist, visited);
        
        if (u == -1) break;
        
        visited[u] = true;
        
        cout << "Step " << (count + 1) << ": Visiting " << nodeNames[u] 
             << " (distance: " << dist[u] << ")\n";
        
        // Update distances of adjacent vertices
        for (int v = 0; v < vertices; v++) {
            if (!visited[v] && adjMatrix[u][v] != INF && 
                dist[u] != INF && dist[u] + adjMatrix[u][v] < dist[v]) {
                
                dist[v] = dist[u] + adjMatrix[u][v];
                parent[v] = u;
                
                cout << "   -> Updated distance to " << nodeNames[v] 
                     << ": " << dist[v] << "\n";
            }
        }
    }
    
    printSolution(dist, parent, src);
}

void Graph::displayGraph() {
    cout << "\n>> Graph Adjacency Matrix:\n\n";
    cout << "      ";
    for (int i = 0; i < vertices; i++) {
        cout << setw(8) << nodeNames[i];
    }
    cout << "\n";
    
    for (int i = 0; i < vertices; i++) {
        cout << setw(6) << nodeNames[i];
        for (int j = 0; j < vertices; j++) {
            if (adjMatrix[i][j] == INF) {
                cout << setw(8) << "INF";
            } else {
                cout << setw(8) << adjMatrix[i][j];
            }
        }
        cout << "\n";
    }
    cout << "\n";
}

Graph Graph::createSampleGraph() {
    // Create a sample graph with 6 nodes
    Graph g(6);
    
    // Set node names
    g.setNodeName(0, "A");
    g.setNodeName(1, "B");
    g.setNodeName(2, "C");
    g.setNodeName(3, "D");
    g.setNodeName(4, "E");
    g.setNodeName(5, "F");
    
    // Add edges (creating a sample city map)
    g.addEdge(0, 1, 4);   // A-B: 4
    g.addEdge(0, 2, 2);   // A-C: 2
    g.addEdge(1, 2, 1);   // B-C: 1
    g.addEdge(1, 3, 5);   // B-D: 5
    g.addEdge(2, 3, 8);   // C-D: 8
    g.addEdge(2, 4, 10);  // C-E: 10
    g.addEdge(3, 4, 2);   // D-E: 2
    g.addEdge(3, 5, 6);   // D-F: 6
    g.addEdge(4, 5, 3);   // E-F: 3
    
    return g;
}

void Graph::showMenu() {
    while (true) {
        cout << "\n================================================================\n";
        cout << "           DIJKSTRA'S SHORTEST PATH ALGORITHM                   \n";
        cout << "================================================================\n";
        cout << "  1. Use Sample Graph (City Map)\n";
        cout << "  2. Create Custom Graph\n";
        cout << "  3. Back to Main Menu\n";
        cout << "================================================================\n";
        cout << "\nEnter choice: ";
        
        int choice;
        cin >> choice;
        
        if (choice == 3) break;
        
        Graph* graph = nullptr;
        
        if (choice == 1) {
            graph = new Graph(Graph::createSampleGraph());
            
            cout << "\n>> Sample City Map Loaded!\n";
            cout << "\nNodes represent cities:\n";
            cout << "  A, B, C, D, E, F\n";
            cout << "\nEdges represent roads with distances.\n";
            
            graph->displayGraph();
            
            cout << "\nEnter source node (0-5 for A-F): ";
            int src;
            cin >> src;
            
            if (src >= 0 && src < 6) {
                graph->dijkstra(src);
            } else {
                cout << "Invalid source node!\n";
            }
            
        } else if (choice == 2) {
            int v;
            cout << "\nEnter number of nodes: ";
            cin >> v;
            
            if (v <= 0 || v > 20) {
                cout << "Invalid number! Use 1-20 nodes.\n";
                continue;
            }
            
            graph = new Graph(v);
            
            // Set node names
            cout << "\n>> Setting node names (press Enter to use default):\n";
            cin.ignore();
            for (int i = 0; i < v; i++) {
                cout << "Name for node " << i << ": ";
                string name;
                getline(cin, name);
                if (!name.empty()) {
                    graph->setNodeName(i, name);
                }
            }
            
            // Add edges
            cout << "\nEnter edges (format: from to weight)\n";
            cout << "Enter -1 -1 -1 to finish:\n";
            
            while (true) {
                int from, to, weight;
                cout << "Edge: ";
                cin >> from >> to >> weight;
                
                if (from == -1) break;
                
                if (from >= 0 && from < v && to >= 0 && to < v && weight > 0) {
                    graph->addEdge(from, to, weight);
                    cout << "   -> Added edge from " << from << " to " << to << " (weight: " << weight << ")\n";
                } else {
                    cout << "   -> Invalid edge! Try again.\n";
                }
            }
            
            graph->displayGraph();
            
            cout << "\nEnter source node (0-" << (v-1) << "): ";
            int src;
            cin >> src;
            
            if (src >= 0 && src < v) {
                graph->dijkstra(src);
            } else {
                cout << "Invalid source node!\n";
            }
            
        } else {
            cout << "Invalid choice!\n";
        }
        
        if (graph != nullptr) {
            delete graph;
        }
        
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }
}