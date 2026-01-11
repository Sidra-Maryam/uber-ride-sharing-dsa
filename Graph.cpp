#include "Graph.h"
#include <iostream>
using namespace std;

CityGraph::CityGraph(int capacity) {
    nodes = HashMap<int, Node>(capacity);
    adjList = HashMap<int, LinkedList<Edge>>(capacity);
    nodeCount = 0;
    edgeCount = 0;
    maxNodeId = -1;
}

void CityGraph::addNode(int id, int x, int y, NodeType type, CityZone zone) {
    Node newNode(id, x, y, type, zone);
    nodes.insert(id, newNode);
    adjList.insert(id, LinkedList<Edge>());
    if (id > maxNodeId) maxNodeId = id;
    nodeCount++;
}

void CityGraph::addEdge(int from, int to, double distance, double time, string roadType) {
    if (!nodes.contains(from) || !nodes.contains(to)) return;
    if (!nodes.get(from).isAccessible() || !nodes.get(to).isAccessible()) return;
    
    adjList.get(from).pushBack(Edge(to, distance, time));
    adjList.get(to).pushBack(Edge(from, distance, time));
    edgeCount++;
}

Node& CityGraph::getNode(int id) { return nodes.get(id); }
const Node& CityGraph::getNode(int id) const { return nodes.get(id); }
LinkedList<Edge>& CityGraph::getNeighbors(int nodeId) { return adjList.get(nodeId); }
const LinkedList<Edge>& CityGraph::getNeighbors(int nodeId) const { return adjList.get(nodeId); }
bool CityGraph::hasNode(int id) const { return nodes.contains(id); }
int CityGraph::getMaxNodeId() const { return maxNodeId; }

void CityGraph::displayStats() const {
    cout << "\n========== CITY MAP STATISTICS ==========\n";
    cout << "Total Nodes: " << nodeCount << "\n";
    cout << "Total Edges: " << edgeCount << "\n";
    cout << "========================================\n\n";
}

void CityGraph::displayGrid(int gridSize) const {
    cout << "\n========== CITY GRID ==========\n";
    cout << "Grid size: " << gridSize << "x" << gridSize << "\n";
    cout << "===============================\n";
}

void CityGraph::clear() {
    nodes.clear();
    adjList.clear();
    nodeCount = 0;
    edgeCount = 0;
    maxNodeId = -1;
}