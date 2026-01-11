#include "Dijkstra.h"
using namespace std;

const double INF = numeric_limits<double>::max();

Dijkstra::Dijkstra(CityGraph& g) : graph(g) {}

DijkstraResult Dijkstra::findShortestPaths(int sourceNode) {
    int maxId = graph.getMaxNodeId();
    DijkstraResult result(maxId);
    
    for (int i = 0; i <= maxId; i++) {
        result.distances[i] = INF;
        result.parents[i] = -1;
    }
    
    result.distances[sourceNode] = 0.0;
    
    MinHeap<int> pq;
    pq.insert(0.0, sourceNode);
    
    while (!pq.empty()) {
        HeapNode<int> current = pq.extractMin();
        int currentNode = current.data;
        double currentDist = current.priority;
        
        if (currentDist > result.distances[currentNode]) continue;
        if (!graph.hasNode(currentNode)) continue;
        
        LinkedList<Edge>& neighbors = graph.getNeighbors(currentNode);
        
        for (const Edge& edge : neighbors) {
            int neighborNode = edge.to;
            double newDist = result.distances[currentNode] + edge.time;
            
            if (newDist < result.distances[neighborNode]) {
                result.distances[neighborNode] = newDist;
                result.parents[neighborNode] = currentNode;
                pq.insert(newDist, neighborNode);
            }
        }
    }
    
    return result;
}

DijkstraResult Dijkstra::findPath(int sourceNode, int destNode) {
    DijkstraResult result = findShortestPaths(sourceNode);
    result.pathExists = (result.distances[destNode] < INF);
    return result;
}

vector<int> Dijkstra::reconstructPath(int destNode, const vector<int>& parents) {
    vector<int> path;
    
    if (destNode < 0 || destNode >= (int)parents.size()) return path;
    if (parents[destNode] == -1 && destNode != 0) return path;
    
    int current = destNode;
    while (current != -1) {
        path.push_back(current);
        if (current < 0 || current >= (int)parents.size()) break;
        current = parents[current];
    }
    
    vector<int> reversedPath;
    for (int i = path.size() - 1; i >= 0; i--) {
        reversedPath.push_back(path[i]);
    }
    
    return reversedPath;
}

int Dijkstra::findNearestNode(int sourceNode, const vector<int>& targetNodes) {
    DijkstraResult result = findShortestPaths(sourceNode);
    
    int nearestNode = -1;
    double minDistance = INF;
    
    for (int targetNode : targetNodes) {
        if (result.distances[targetNode] < minDistance) {
            minDistance = result.distances[targetNode];
            nearestNode = targetNode;
        }
    }
    
    return nearestNode;
}

double Dijkstra::calculatePathDistance(const vector<int>& path) {
    if (path.size() < 2) return 0.0;
    
    double totalDistance = 0.0;
    for (size_t i = 0; i < path.size() - 1; i++) {
        LinkedList<Edge>& neighbors = graph.getNeighbors(path[i]);
        for (const Edge& edge : neighbors) {
            if (edge.to == path[i + 1]) {
                totalDistance += edge.distance;
                break;
            }
        }
    }
    
    return totalDistance;
}

double Dijkstra::calculatePathTime(const vector<int>& path) {
    if (path.size() < 2) return 0.0;
    
    double totalTime = 0.0;
    for (size_t i = 0; i < path.size() - 1; i++) {
        LinkedList<Edge>& neighbors = graph.getNeighbors(path[i]);
        for (const Edge& edge : neighbors) {
            if (edge.to == path[i + 1]) {
                totalTime += edge.time;
                break;
            }
        }
    }
    
    return totalTime;
}