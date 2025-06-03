#include "dijkstras.h"

vector<int> dijkstra_shortest_path(const Graph& G, int source, vector<int>& previous){
    int n = G.size();
    vector<int> distance(n, INF);
    previous.assign(n, -1); //all values -1
    vector<bool> visited(n, false); //same here brocahcho except its false
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    
    G.distance[source] = 0;
    pq.push({0, source});
    while(!pq.empty()){
        int u = pq.top.second; //cuz {u,v}
        if (visited[u]){
            continue
        }
    }
}
vector<int> extract_shortest_path(const vector<int>& /*distances*/, const vector<int>& previous, int destination);
void print_path(const vector<int>& v, int total);
