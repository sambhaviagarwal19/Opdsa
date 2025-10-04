// Graph.h
// Header file for Graph and Dijkstra's Shortest Path Algorithm

#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <limits>

using namespace std;

const int INF = numeric_limits<int>::max();

class Graph {
private:
    int vertices;
    vector<vector<int>> adjMatrix;
    vector<string> nodeNames;
    
    // Helper functions
    int minDistance(const vector<int>& dist, const vector<bool>& visited);
    void printPath(const vector<int>& parent, int j);
    void printSolution(const vector<int>& dist, const vector<int>& parent, int src);
    
public:
    Graph(int v);
    
    // Add edge
    void addEdge(int u, int v, int weight);
    
    // Set node names
    void setNodeName(int index, string name);
    
    // Dijkstra's algorithm
    void dijkstra(int src);
    
    // Display graph
    void displayGraph();
    
    // Main menu
    static void showMenu();
    
    // Create sample graph
    static Graph createSampleGraph();
};

#endif // GRAPH_H