#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N = 600;
struct edge{
    int r, v;
};
// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
vector<int> nodes[N];
vector<edge> alle;
int depth[N], cur[N], s, t, ecnt;
int bfs(){
    for(int i = 1; i <= t; i++) cur[i] = 0, depth[i] = 114514;
    queue<int> q;
    q.push(s), depth[s] = 0;
    while(q.size()){
        int now = q.front(); q.pop();
        for(int i : nodes[now]){
            edge e = alle[i];
            if(e.v > 0 && depth[e.r] == 114514) depth[e.r] = depth[now] + 1, q.push(e.r);
        }
    }
    return depth[t] != 114514;
}
int dinic(int x, int flow){
    int used = 0;
    if(x == t) return flow;
    for(int i = cur[x]; i < nodes[x].size(); i++){
        cur[x] = i; edge& e = alle[nodes[x][i]];
        if(depth[e.r] != depth[x] + 1) continue;
        int fl = dinic(e.r, min(e.v, flow));
        if(fl){
            used += fl;
            e.v -= fl, alle[nodes[x][i] ^ 1].v += fl;
            if(used == flow) return flow;
        }
    }
    return used;
}
void add_edge(int x, int y, int v){
    alle.push_back({y, v}); nodes[x].push_back(ecnt++);
    alle.push_back({x, 0}); nodes[y].push_back(ecnt++);
}
void clear(){
    alle.clear();
    for(int i = 1; i <= t; i++) nodes[i].clear();
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    int ans = 0;
    while(bfs()) ans += dinic(s, 114514);
    report(ans);
}
