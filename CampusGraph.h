
//Purpose: Declare CampusGraph class
#ifndef CAMPUS_GRAPH_H
#define CAMPUS_GRAPH_H

#include <string>
#include <vector>
using namespace std;

class CampusGraph{
    private:
    vector<string> buildings;
    vector<vector<int>> neighbors;
    int totalConnections;
    string lowerName(string word) const;
    int locateBuilding(const string& buildingName) const;

    public:
    CampusGraph();
    bool addingBuildings(const string& buildingName);
    bool connectingBuilding(const string& building1, const string& building2);
    bool buildingExists(const string& buildingName) const;
    void showGraph() const;
    void showGraphStats() const;
    void tryBFS(const string& source) const;
    void shortestPath(const string& start, const string& destination) const;
    void connectivityReport() const;
    void loadBuildings(const string& filename);
    void loadConnections(const string& filename);

};
#endif
