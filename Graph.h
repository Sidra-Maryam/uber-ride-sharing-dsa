#ifndef GRAPH_H
#define GRAPH_H

#include "Node.h"
#include "Edge.h"
#include "HashMap.h"
#include "LinkedList.h"

class CityGraph {
private:
    HashMap<int, Node> nodes;
    HashMap<int, LinkedList<Edge>> adjList;
    int nodeCount, edgeCount, maxNodeId;
    
public:
    CityGraph(int capacity = 500);
    
    void addNode(int id, int x, int y, NodeType type, CityZone zone);
    void addEdge(int from, int to, double distance, double time, string roadType);
    
    Node& getNode(int id);
    const Node& getNode(int id) const;
    LinkedList<Edge>& getNeighbors(int nodeId);
    const LinkedList<Edge>& getNeighbors(int nodeId) const;
    
    bool hasNode(int id) const;
    int getMaxNodeId() const;
    
    void displayStats() const;
    void displayGrid(int gridSize = 20) const;
    void clear();
};

#endif