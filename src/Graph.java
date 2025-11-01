import java.util.*;

public class Graph {
    public static final int INF = Integer.MAX_VALUE / 4;
    private int vertices;
    private int[][] adjMatrix;
    private String[] nodeNames;

    public Graph(int v) {
        this.vertices = v;
        adjMatrix = new int[v][v];
        nodeNames = new String[v];
        for (int i = 0; i < v; i++) {
            for (int j = 0; j < v; j++) adjMatrix[i][j] = INF;
            adjMatrix[i][i] = 0;
            nodeNames[i] = "Node" + i;
        }
    }

    public void addEdge(int u, int v, int weight) {
        if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
            adjMatrix[u][v] = weight; adjMatrix[v][u] = weight;
        }
    }

    public void setNodeName(int index, String name) {
        if (index >= 0 && index < vertices) nodeNames[index] = name;
    }

    private int minDistance(int[] dist, boolean[] visited) {
        int min = INF, minIndex = -1;
        for (int v = 0; v < vertices; v++) {
            if (!visited[v] && dist[v] <= min) { min = dist[v]; minIndex = v; }
        }
        return minIndex;
    }

    private void printPath(int[] parent, int j) {
        if (parent[j] == -1) { System.out.print(nodeNames[j]); return; }
        printPath(parent, parent[j]); System.out.print(" -> " + nodeNames[j]);
    }

    private void printSolution(int[] dist, int[] parent, int src) {
        System.out.println("\n================================================================");
        System.out.println("           SHORTEST PATHS FROM " + nodeNames[src]);
        System.out.println("================================================================");
        System.out.printf("%-15s%-12s%s\n", "Destination", "Distance", "Path");
        System.out.println("----------------------------------------------------------------");
        for (int i = 0; i < vertices; i++) {
            if (i == src) continue;
            System.out.printf("%-15s", nodeNames[i]);
            if (dist[i] == INF) System.out.printf("%-12sNo path\n", "INF");
            else { System.out.printf("%-12d", dist[i]); printPath(parent, i); System.out.println(); }
        }
        System.out.println("================================================================\n");
    }

    public void dijkstra(int src) {
        System.out.println("\n>> Running DIJKSTRA'S ALGORITHM from " + nodeNames[src] + "...");
        int[] dist = new int[vertices];
        boolean[] visited = new boolean[vertices];
        int[] parent = new int[vertices];
        Arrays.fill(dist, INF); Arrays.fill(parent, -1);
        dist[src] = 0;
        System.out.println("\nStep-by-step execution:");
        System.out.println("----------------------------------------------------------------");
        for (int count = 0; count < vertices - 1; count++) {
            int u = minDistance(dist, visited);
            if (u == -1) break;
            visited[u] = true;
            System.out.println("Step " + (count + 1) + ": Visiting " + nodeNames[u] + " (distance: " + dist[u] + ")");
            for (int v = 0; v < vertices; v++) {
                if (!visited[v] && adjMatrix[u][v] != INF && dist[u] != INF && dist[u] + adjMatrix[u][v] < dist[v]) {
                    dist[v] = dist[u] + adjMatrix[u][v]; parent[v] = u;
                    System.out.println("   -> Updated distance to " + nodeNames[v] + ": " + dist[v]);
                }
            }
        }
        printSolution(dist, parent, src);
    }

    public void displayGraph() {
        System.out.println("\n>> Graph Adjacency Matrix:\n");
        System.out.print("      ");
        for (int i = 0; i < vertices; i++) System.out.printf("%8s", nodeNames[i]);
        System.out.println();
        for (int i = 0; i < vertices; i++) {
            System.out.printf("%6s", nodeNames[i]);
            for (int j = 0; j < vertices; j++) {
                if (adjMatrix[i][j] == INF) System.out.printf("%8s", "INF");
                else System.out.printf("%8d", adjMatrix[i][j]);
            }
            System.out.println();
        }
        System.out.println();
    }

    public static Graph createSampleGraph() {
        Graph g = new Graph(6);
        g.setNodeName(0, "A"); g.setNodeName(1, "B"); g.setNodeName(2, "C"); g.setNodeName(3, "D"); g.setNodeName(4, "E"); g.setNodeName(5, "F");
        g.addEdge(0,1,4); g.addEdge(0,2,2); g.addEdge(1,2,1); g.addEdge(1,3,5);
        g.addEdge(2,3,8); g.addEdge(2,4,10); g.addEdge(3,4,2); g.addEdge(3,5,6); g.addEdge(4,5,3);
        return g;
    }

    public static void showMenu() {
        Scanner sc = new Scanner(System.in);
        while (true) {
            System.out.println("\n================================================================");
            System.out.println("           DIJKSTRA'S SHORTEST PATH ALGORITHM                   ");
            System.out.println("================================================================");
            System.out.println("  1. Use Sample Graph (City Map)");
            System.out.println("  2. Create Custom Graph");
            System.out.println("  3. Back to Main Menu");
            System.out.println("================================================================");
            System.out.print("\nEnter choice: ");
            int choice = sc.nextInt();
            if (choice == 3) break;
            Graph graph = null;
            if (choice == 1) {
                graph = Graph.createSampleGraph();
                System.out.println("\n>> Sample City Map Loaded!\n");
                graph.displayGraph();
                System.out.print("\nEnter source node (0-5 for A-F): ");
                int src = sc.nextInt();
                if (src >=0 && src < 6) graph.dijkstra(src); else System.out.println("Invalid source node!");
            } else if (choice == 2) {
                System.out.print("\nEnter number of nodes: ");
                int v = sc.nextInt();
                if (v <= 0 || v > 20) { System.out.println("Invalid number! Use 1-20 nodes."); continue; }
                graph = new Graph(v);
                sc.nextLine();
                System.out.println("\n>> Setting node names (press Enter to use default):");
                for (int i = 0; i < v; i++) { System.out.print("Name for node " + i + ": "); String name = sc.nextLine(); if (!name.isEmpty()) graph.setNodeName(i, name); }
                System.out.println("\nEnter edges (format: from to weight)\nEnter -1 -1 -1 to finish:");
                while (true) {
                    System.out.print("Edge: ");
                    int from = sc.nextInt(); if (from == -1) break;
                    int to = sc.nextInt(); int weight = sc.nextInt();
                    if (from >=0 && from < v && to >=0 && to < v && weight > 0) { graph.addEdge(from, to, weight); System.out.println("   -> Added edge from " + from + " to " + to + " (weight: " + weight + ")"); }
                    else System.out.println("   -> Invalid edge! Try again.");
                }
                graph.displayGraph(); System.out.print("\nEnter source node (0-" + (v-1) + "): "); int src = sc.nextInt(); if (src >=0 && src < v) graph.dijkstra(src); else System.out.println("Invalid source node!");
            } else System.out.println("Invalid choice!");
            System.out.print("\nPress Enter to continue..."); try { System.in.read(); } catch (Exception e) {}
        }
    }
}
