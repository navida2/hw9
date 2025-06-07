#include "dijkstras.h"

int main(){
    Graph lol;
    file_to_graph("src/small.txt", lol);
    int start = 0;
    vector<int> paths;
    vector<int> distance = dijkstra_shortest_path(lol,start, paths);
    for(int i=0;i<lol.numVertices;i++){
        if(INF==distance[i]){
            cout<<"ERROR WE COULDNT FIND A PAT";
        }
        else{
            vector<int> final_path = extract_shortest_path(distance,paths,i);
            print_path(final_path, distance[i]);
        }
    }



    return 0;
}