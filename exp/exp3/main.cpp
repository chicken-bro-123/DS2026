#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include "../mystl/graph.hpp"
#include "../mystl/queue.hpp"

using namespace std;
using namespace mystl;

vector<int> rebuild_path(const vector<int>& prev, int dest) {
    vector<int> res;
    int cur = dest;
    while(cur != -1) {
        res.push_back(cur);
        cur = prev[cur];
    }
    reverse(res.begin(), res.end());
    return res;
}

pair<vector<int>,bool> bfs_shortest_steps(AdjMatrixGraph& g, int start, int end) {
    int n = g.n_vertex;
    vector<int> prev(n, -1);
    vector<bool> vis(n, false);
    Queue<int> q;
    q.enqueue(start);
    vis[start]=true;
    bool found = false;
    while(!q.empty()) {
        int u = q.dequeue();
        if(u == end) { found=true; break; }
        for(int v=0;v<n;v++) {
            if(g.get_dist(u,v)!=INF && !vis[v]) {
                vis[v]=true;
                prev[v]=u;
                q.enqueue(v);
            }
        }
    }
    auto path = rebuild_path(prev, end);
    return {path, found};
}

pair<vector<int>,vector<int>> dijkstra(AdjMatrixGraph& g, int start) {
    int n = g.n_vertex;
    vector<int> dist(n, INF);
    vector<int> prev(n, -1);
    vector<bool> done(n, false);
    dist[start]=0;
    for(int iter=0;iter<n;iter++) {
        int u = -1;
        int min_d = INF;
        for(int i=0;i<n;i++) {
            if(!done[i] && dist[i]<min_d) {
                min_d = dist[i];
                u = i;
            }
        }
        if(u==-1) break;
        done[u]=true;
        for(int v=0;v<n;v++) {
            if(g.get_dist(u,v)!=INF && !done[v]) {
                if(dist[v] > dist[u] + g.get_dist(u,v)) {
                    dist[v] = dist[u]+g.get_dist(u,v);
                    prev[v]=u;
                }
            }
        }
    }
    return {dist, prev};
}

void print_path(AdjMatrixGraph& g, const vector<int>& path) {
    if(path.empty()) {
        cout<<"不可达\n";
        return;
    }
    int seg = (int)path.size()-1;
    int total_m =0;
    for(size_t i=1;i<path.size();i++) {
        int u=path[i-1],v=path[i];
        total_m += g.get_dist(u,v);
    }
    for(size_t i=0;i<path.size();i++) {
        int vid = path[i];
        cout<<vid<<" "<<g.vertex_list[vid].name;
        if(i != path.size()-1) cout<<" -> ";
    }
    cout<<" | 路段数:"<<seg<<" 总米数:"<<total_m<<endl;
}

int main() {
    ifstream fin("./data/campus_map.txt");
    if(!fin.is_open()) {
        cerr<<"无法打开campus_map.txt，请确认运行目录为exp3\n";
        return 1;
    }
    int n,m;
    fin>>n>>m;
    AdjMatrixGraph g(n);
    for(int i=0;i<n;i++) {
        int id; string name;
        fin>>id>>name;
        g.vertex_list.push_back({id, name});
    }
    for(int i=0;i<m;i++) {
        int u,v,d;
        fin>>u>>v>>d;
        g.add_bi_edge(u, v, d);
    }
    fin.close();
    cout<<"=== 校园导航交互终端，支持命令 ===\n";
    cout<<"bfs s e               BFS最少路段\n";
    cout<<"distance s e          Dijkstra最短距离\n";
    cout<<"distance s e via      带经停点\n";
    cout<<"close u v / open u v  关闭/恢复双向道路\n";
    cout<<"quit 退出\n";

    string cmd;
    while(cin>>cmd) {
        if(cmd=="quit") break;
        if(cmd=="bfs") {
            int s,e; cin>>s>>e;
            if(!g.is_valid_id(s) || !g.is_valid_id(e)) {
                cout<<"错误：无效地点编号\n"; continue;
            }
            if(s==e) {
                cout<<"起点等于终点 | 路段数:0 总米数:0\n"; continue;
            }
            auto [path, ok] = bfs_shortest_steps(g,s,e);
            if(!ok) cout<<"不可达\n";
            else print_path(g, path);
        } else if(cmd=="distance") {
            int s,e; cin>>s>>e;
            int via = -1;
            if(cin.peek()!='\n') cin>>via;
            if(!g.is_valid_id(s)||!g.is_valid_id(e)||(via!=-1&&!g.is_valid_id(via))) {
                cout<<"错误：无效地点编号\n"; continue;
            }
            if(s==e) {
                cout<<"起点等于终点 | 路段数:0 总米数:0\n"; continue;
            }
            if(via == -1) {
                auto [dist,prev] = dijkstra(g,s);
                if(dist[e]==INF) {cout<<"不可达\n";continue;}
                vector<int> path = rebuild_path(prev,e);
                print_path(g,path);
            } else {
                auto [d1,p1] = dijkstra(g,s);
                auto [d2,p2] = dijkstra(g,via);
                if(d1[via]==INF || d2[e]==INF) {
                    cout<<"经停路径不可达\n"; continue;
                }
                vector<int> p_a = rebuild_path(p1, via);
                vector<int> p_b = rebuild_path(p2, e);
                p_b.erase(p_b.begin());
                vector<int> full;
                for(auto x:p_a) full.push_back(x);
                for(auto x:p_b) full.push_back(x);
                print_path(g, full);
            }
        } else if(cmd=="close") {
            int u,v; cin>>u>>v;
            g.close_edge(u,v);
            cout<<"已关闭道路 "<<u<<" <-> "<<v<<"\n";
        } else if(cmd=="open") {
            int u,v; cin>>u>>v;
            g.open_edge(u,v);
            cout<<"已恢复道路 "<<u<<" <-> "<<v<<"\n";
        } else {
            cout<<"未知命令\n";
        }
    }
    return 0;
}
