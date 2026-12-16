#include<iostream>
#include<fstream>

int V;
int **adj;
const int NO_EDGE = 1000000000;

void print_graph(){
    for(int i = 1; i <= V; ++i){
        std::cout << i << ": ";
        for(int j = 1; j <= V; ++j)
            if(adj[i][j] != NO_EDGE)
                std::cout << "(" << j << ", " << adj[i][j] << ") ";
        std::cout << "\n";
    }
}
void dijkstra(int src){
    int *dist     = new int[V+1];
    bool *visited = new bool[V+1];
    int *parent   = new int[V+1];

    for(int i = 1; i <= V; ++i){
        dist[i] = NO_EDGE;      
        visited[i] = false;
        parent[i] = -1;
    }
    dist[src] = 0;

    for(int count = 1; count <= V; ++count){
        // 1. pick the unvisited vertex with the smallest dist
        int u = -1;
        for(int i = 1; i <= V; ++i)
            if(!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;

        // nothing left, or all remaining vertices are unreachable
        if(u == -1 || dist[u] == NO_EDGE) break;

        visited[u] = true;

        // 2. relax every edge out of u
        for(int v = 1; v <= V; ++v){
            if(adj[u][v] == NO_EDGE || visited[v]) continue;
            if(dist[u] + adj[u][v] < dist[v]){
                dist[v] = dist[u] + adj[u][v];
                parent[v] = u;
            }
        }
    }

    // 3. output
    for(int i = 1; i <= V; ++i){
        std::cout << src << " -> " << i << " : ";
        if(dist[i] == NO_EDGE) std::cout << "unreachable\n";
        else                   std::cout << dist[i] << "\n";
    }

    delete[] dist;
    delete[] visited;
    delete[] parent;
}

int main(){
    std::ifstream fin("input.txt");
    fin >> V;
    adj = new int*[V+1];
    for(int i = 0; i <= V; ++i)
        adj[i] = new int[V+1];
    
    for(int i = 0; i <= V; ++i){
        for(int j = 0; j <= V; ++j){
            adj[i][j] = NO_EDGE; // NO_EDGE weight represents that there is no edge b/w i and j
        }
    }
    // reading input like this : u v weight
    int u, v, wt;
    while(fin >> u >> v >> wt){
        adj[u][v] = wt;
        adj[v][u] = wt;
    }
    dijkstra(1);
    for(int i = 0; i <= V; ++i){
        delete[] adj[i];
    }
    delete[] adj;
    return 0;
}