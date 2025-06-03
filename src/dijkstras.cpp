#include "dijkstras.h"

vector<int> dijkstra_shortest_path(const Graph& G, int source, vector<int>& previous){
    int n = G.size();
    vector<int> distance(n, INF);
    previous.assign(n, -1); //all values -1
    vector<bool> visited(n, false); //same here brocahcho except its false
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    
    distance[source] = 0;
    pq.push({0, source});
    while(!pq.empty()){
        int u = pq.top().second; //cuz {u,v} //come back to this
        if (visited[u]){
            continue;
        }
        visited[u] = true;
        for (Edge e: G[u]){
            int v= e.dst;
            int weight = e.weight;
            if(!visited[v] && distance[u]+weight<distance[v]){
                distance[v] = distance[u] + weight;
                previous[v] = u;
                pq.push({distance[v],v});
            }
        } 
    }
    return distance;
}
vector<int> extract_shortest_path(const vector<int>& /*distances*/, const vector<int>& previous, int destination){
    vector<int> p;
    for(int i=destination; i!=-2; v = previous[v]){
        p.push_back(v);
    }
    reverse(path.begin(), path.end());
    return path
}

void print_path(const vector<int>& v, int total){
    for(size_t i=0; i<path.size();++i){
        cout<<path[i];
        if(i!=path.size()-1){
            cout<<"->";
        }
    }
    cout<<endl;
}
