#include "AStar.h"
#include <cmath>
using namespace std;

const double INF = numeric_limits<double>::max();

AStar::AStar(CityGraph& g) : graph(g) {}

double AStar::heuristic(int nodeA, int nodeB) {
    const Node& a = graph.getNode(nodeA);
    const Node& b = graph.getNode(nodeB);
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy) * 1.5;
}

AStarResult AStar::findPath(int sourceNode, int destNode) {
    int maxId = graph.getMaxNodeId();
    AStarResult result(maxId);
    
    for (int i = 0; i <= maxId; i++) {
        result.gScore[i] = INF;
        result.fScore[i] = INF;
        result.parents[i] = -1;
    }
    
    result.gScore[sourceNode] = 0.0;
    result.fScore[sourceNode] = heuristic(sourceNode, destNode);
    
    MinHeap<int> openSet;
    openSet.insert(result.fScore[sourceNode], sourceNode);
    vector<bool> inOpenSet(maxId + 1, false);
    inOpenSet[sourceNode] = true;
    
    while (!openSet.empty()) {
        HeapNode<int> current = openSet.extractMin();
        int currentNode = current.data;
        inOpenSet[currentNode] = false;
        
        if (currentNode == destNode) {
            result.pathExists = true;
            return result;
        }
        
        if (!graph.hasNode(currentNode)) continue;
        
        LinkedList<Edge>& neighbors = graph.getNeighbors(currentNode);
        for (const Edge& edge : neighbors) {
            double tentativeGScore = result.gScore[currentNode] + edge.time;
            
            if (tentativeGScore < result.gScore[edge.to]) {
                result.parents[edge.to] = currentNode;
                result.gScore[edge.to] = tentativeGScore;
                result.fScore[edge.to] = tentativeGScore + heuristic(edge.to, destNode);
                
                if (!inOpenSet[edge.to]) {
                    openSet.insert(result.fScore[edge.to], edge.to);
                    inOpenSet[edge.to] = true;
                }
            }
        }
    }
    
    result.pathExists = false;
    return result;
}

vector<int> AStar::reconstructPath(int destNode, const vector<int>& parents) {
    vector<int> path;
    if (destNode < 0 || destNode >= (int)parents.size()) return path;
    if (parents[destNode] == -1 && destNode != 0) return path;
    
    for (int at = destNode; at != -1; at = parents[at]) {
        path.push_back(at);
    }
    
    vector<int> reversed;
    for (int i = path.size() - 1; i >= 0; i--) {
        reversed.push_back(path[i]);
    }
    return reversed;
}

double AStar::calculatePathDistance(const vector<int>& path) {
    if (path.size() < 2) return 0.0;
    
    double total = 0.0;
    for (size_t i = 0; i < path.size() - 1; i++) {
        LinkedList<Edge>& neighbors = graph.getNeighbors(path[i]);
        for (const Edge& edge : neighbors) {
            if (edge.to == path[i + 1]) {
                total += edge.distance;
                break;
            }
        }
    }
    return total;
}

double AStar::calculatePathTime(const vector<int>& path) {
    if (path.size() < 2) return 0.0;
    
    double total = 0.0;
    for (size_t i = 0; i < path.size() - 1; i++) {
        LinkedList<Edge>& neighbors = graph.getNeighbors(path[i]);
        for (const Edge& edge : neighbors) {
            if (edge.to == path[i + 1]) {
                total += edge.time;
                break;
            }
        }
    }
    return total;
}