#include "dijkstras.h"
#include "algorithm"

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
        pq.pop();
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
    for(int i=destination; i!=-1; i = previous[i]){
        p.push_back(i);
    }
    reverse(p.begin(), p.end());
    return p;
}

void print_path(const vector<int>& v, int total){
    if(!v.empty()){//if its
        for(size_t i=0; i<v.size();++i){
            cout<<v[i];
            if(i!=v.size()-1){
                cout<<" ";
            }
        }
        cout<<" \n";
    }
    else{
        cout<<"\n";}

    cout<<"Total cost is "<<total<<"\n";
}

void file_to_graph(string filename, Graph & G){
    ifstream in(filename);
    if(!in.is_open()){
        exit(1);
    }
    in>>G;//come back and add sad path
}