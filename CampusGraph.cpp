
//Purpose: Implement campus graph, building connection, graph statistics, and BFS
#include "CampusGraph.h"
#include <iostream>
#include <queue>
#include <cctype>
#include <fstream>
#include <sstream>

CampusGraph::CampusGraph(){
    totalConnections = 0;
}
string CampusGraph::lowerName(string word)const{
    for(char& x : word)
        x = static_cast<char>(
            tolower(static_cast<unsigned char>(x))
            );
    return word;
}
int CampusGraph::locateBuilding(const string& buildingName) const{
    for(int i= 0; i <buildings.size(); i++){
        if(lowerName(buildings[i]) ==lowerName( buildingName)){return i;}
    }
    return -1;
}
bool CampusGraph::addingBuildings(const string& buildingName){
    if(locateBuilding(buildingName)!= -1){return false;}
    buildings.push_back(buildingName);
    neighbors.push_back(vector<int>());
    return true;
}
bool CampusGraph::connectingBuilding(const string& building1, const string& building2){
    int one = locateBuilding(building1);
    int two = locateBuilding(building2);
    if (one== -1|| two == -1){return false;}
    if (one==two){return false;}
    for(int x: neighbors[one]){
        if(x==two){return false;}
    }
    neighbors[one].push_back(two);
    neighbors[two].push_back(one);
    totalConnections++;
    return true;
}
bool CampusGraph::buildingExists(const string& buildingName) const{
    return locateBuilding(buildingName) != -1;
}
void CampusGraph::showGraph() const{
    if(buildings.empty()){
        cout << "No buildings available." << endl;
        cout << "Total number of buildings: 0"<< endl;
        cout<< "Total connections: 0" << endl;
        return;}
    for(int i=0; i< buildings.size(); i++){
        cout << buildings[i] <<": ";
        if(neighbors[i].empty()){cout<<"(no connections)";}
        else{
            for(int x:neighbors[i]){
                cout << buildings[x]<< " ";
            }
        }
        cout<<endl;
    }    
}
void CampusGraph::showGraphStats()const{
    cout << "Total number of buildings: " << buildings.size() <<endl;
    cout << "Total connections: " << totalConnections << endl;
    for(int i=0; i< buildings.size(); i++){
        cout<< buildings[i]  <<" Degree : " << neighbors[i].size() << endl;
    }
}
void CampusGraph::tryBFS(const string& source) const
{
    int initiate = locateBuilding(source);
    if(initiate == -1)
    {
        cout << "Unknown building: "
             << source
             << endl;
        return;
    }
    vector<bool> alreadyVisited(buildings.size(),false);
    vector<int> spacing(buildings.size(),-1);
    queue<int> q;
    alreadyVisited[initiate] =true;
    spacing[initiate] = 0;
    q.push(initiate);
    int reach=0;

    while(!q.empty()){
        int present = q.front();
        q.pop();
        cout<<buildings[present]<<" (distance "<< spacing[present]
        <<")" << endl;
        reach++;
        for(int next : neighbors[present]){
            if(!alreadyVisited[next]){
                alreadyVisited[next] = true;
                spacing[next] = spacing[present]+1;
                q.push(next);
            }
        }
    }
    cout << "Reachable: "<<reach<< " of "<< buildings.size()<<" buildings"<<endl;
}
void CampusGraph::loadBuildings(const string& filename)
{
    ifstream file(filename);

    if(!file.is_open())
    {
        cout << "Error: could not open "
             << filename << endl;
        return;
    }

    string line;

    while(getline(file, line))
    {
        if(!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if(line.empty())
        {
            continue;
        }
        if(line[0] == '#')
        {
            continue;
        }
        addingBuildings(line);
    }
}
void CampusGraph::loadConnections(const string& filename)
{
    ifstream file(filename);

    if(!file.is_open())
    {
        cout << "Error: could not open "
             << filename << endl;
        return;
    }

    string line;

    while(getline(file, line))
    {
        if(!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if(line.empty())
        {
            continue;
        }
        if(line[0] == '#')
        {
            continue;
        }
        stringstream ss(line);
        string building1;
        string building2;
        getline(ss, building1, '|');
        getline(ss, building2);
        connectingBuilding(building1, building2);
    }
}
void CampusGraph::shortestPath(const string& start, const string& destination ) const{
    int first = locateBuilding(start);
    int last = locateBuilding(destination);
    if(first== -1){
        cout<< "Building not known: "<< start << endl;
        return;
    }
    if(last == -1){
        cout << "Building not known: " << destination << endl;
        return;}
    vector<bool> visited(buildings.size(), false);
    vector<int>parent(buildings.size(), -1);
    queue<int> q;

    visited[first] = true;
    q.push(first);
    while(!q.empty()){
        int present =q.front();
        q.pop();
        if(present== last){break;}
    

        for(int next:neighbors[present]){
            if(!visited[next]){
                visited[next] =true;
                parent[next]= present;
                q.push(next);}
        }
    }
    if(!visited[last]){
        cout <<"No path between buildings. " <<endl;
        return;}
    vector<int>path;
    int current = last;

    while(current !=-1){
        path.push_back(current);
        current =parent[current];}
    cout<< "Shortest path:" << endl;
    for(int i = static_cast<int>(path.size()) -1; i>= 0; i--){
        cout << buildings[path[i]] <<endl;
    }
    cout<< "Total connections: " << path.size() -1 <<endl;
}

void CampusGraph::connectivityReport() const{
    cout <<"Total number of buildings: " << buildings.size() << endl;
    cout<< "Total number of connections: "<< totalConnections << endl;
    if(buildings.empty()){
        cout << "No buildings available. " << endl;
        cout << "Connected components: 0" << endl;
        return;
    }
    int highest =0;
    for(int i=0; i < buildings.size(); i++){
        if(neighbors[i].size() > highest){
            highest = neighbors[i].size();
        }
    }
    cout << "Highest degree: " << highest << endl;
    cout << "Buildings with highest degree: "<< endl;
    for(int i = 0; i< buildings.size(); i++){
        if(neighbors[i].size() == highest){
            cout<<buildings[i]<< endl;}
    }
    cout << "Isolated buildings:"<< endl;

    bool foundIsolated = false;
    for(int i = 0; i < buildings.size(); i++){
        if(neighbors[i].empty()){
            cout << buildings[i] << endl;
            foundIsolated=true;}}
    if(!foundIsolated){cout<<"None"<<endl;}
    vector<bool> visited(buildings.size(), false);
    int components = 0;

    for(int i =0; i< buildings.size();i++){
        if(!visited[i]){
            components++;

            queue<int> q;
            q.push(i);
            visited[i]=true;
            while(!q.empty()){
                int present =q.front();
                q.pop();

                for(int next : neighbors[present]){
                    if(!visited[next]){
                        visited[next]=true;
                        q.push(next);}
                }
            }
        }
    } cout << "Connected components: " << components <<endl;
} 
