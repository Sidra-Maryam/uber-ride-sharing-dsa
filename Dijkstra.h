#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "Graph.h"
#include "MinHeap.h"
#include <vector>
#include <limits>
using namespace std;

struct DijkstraResult {
    vector<double> distances;
    vector<int> parents;
    bool pathExists;
    int maxNodeId;
    
    DijkstraResult(int maxId) : maxNodeId(maxId), pathExists(false) {
        distances.resize(maxId + 1);
        parents.resize(maxId + 1);
    }
};

class Dijkstra {
private:
    CityGraph& graph;
    
public:
    Dijkstra(CityGraph& g);
    DijkstraResult findShortestPaths(int sourceNode);
    DijkstraResult findPath(int sourceNode, int destNode);
    vector<int> reconstructPath(int destNode, const vector<int>& parents);
    int findNearestNode(int sourceNode, const vector<int>& targetNodes);
    double calculatePathDistance(const vector<int>& path);
    double calculatePathTime(const vector<int>& path);
};

#endif