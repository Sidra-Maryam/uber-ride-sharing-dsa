#ifndef ASTAR_H
#define ASTAR_H

#include "Graph.h"
#include "MinHeap.h"
#include <vector>
#include <limits>
using namespace std;

struct AStarResult {
    vector<double> gScore;
    vector<double> fScore;
    vector<int> parents;
    bool pathExists;
    int maxNodeId;
    
    AStarResult(int maxId) : maxNodeId(maxId), pathExists(false) {
        gScore.resize(maxId + 1);
        fScore.resize(maxId + 1);
        parents.resize(maxId + 1);
    }
};

class AStar {
private:
    CityGraph& graph;
    double heuristic(int nodeA, int nodeB);
    
public:
    AStar(CityGraph& g);
    AStarResult findPath(int sourceNode, int destNode);
    vector<int> reconstructPath(int destNode, const vector<int>& parents);
    double calculatePathDistance(const vector<int>& path);
    double calculatePathTime(const vector<int>& path);
};

#endif