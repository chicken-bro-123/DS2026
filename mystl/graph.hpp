#ifndef MYSTL_GRAPH_HPP
#define MYSTL_GRAPH_HPP
#include <cstdint>
#include <vector>
#include <string>
#include <climits>

namespace mystl {
constexpr int INF = INT_MAX / 2;

struct Vertex {
    int id;
    std::string name;
};

class AdjMatrixGraph {
public:
    int n_vertex;
    std::vector<Vertex> vertex_list;
    std::vector<std::vector<int>> mat;
    std::vector<std::vector<int>> mat_origin;
    std::vector<std::vector<bool>> edge_closed;

    AdjMatrixGraph(int n): n_vertex(n) {
        mat.assign(n, std::vector<int>(n, INF));
        mat_origin.assign(n, std::vector<int>(n, INF));
        edge_closed.assign(n, std::vector<bool>(n, false));
        for(int i=0;i<n;++i) mat[i][i]=0;
    }

    void add_bi_edge(int u, int v, int dist) {
        mat[u][v] = dist;
        mat[v][u] = dist;
        mat_origin[u][v] = dist;
        mat_origin[v][u] = dist;
    }

    void close_edge(int u, int v) {
        if(mat_origin[u][v]==INF) return;
        edge_closed[u][v]=true;
        edge_closed[v][u]=true;
        mat[u][v]=INF;
        mat[v][u]=INF;
    }

    void open_edge(int u, int v) {
        if(mat_origin[u][v]==INF) return;
        edge_closed[u][v]=false;
        edge_closed[v][u]=false;
        mat[u][v]=mat_origin[u][v];
        mat[v][u]=mat_origin[v][u];
    }

    bool is_valid_id(int vid) const {
        return vid >=0 && vid < n_vertex;
    }

    int get_dist(int u,int v) const { return mat[u][v]; }
};

}
#endif
