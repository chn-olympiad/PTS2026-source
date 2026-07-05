#include <bits/stdc++.h>
using namespace std;

const int N = 1e5+5;

#define next next_

int head[N], next[N*2], to[N*2], cnt;

namespace graph{
    void init(){
        for (int i = 0; i < N; i++) head[i] = -1;
        for (int i = 0; i < N*2; i++)
            next[i] = to[i] = -1;
        cnt = 0;
    }

    void add_edge(int u, int v){
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt;
        cnt++;
    }

    void read(int n){
        for (int i = 0; i < n-1; i++){
            int u, v;
            cin >> u >> v;
            add_edge(u, v);
            add_edge(v, u);
        }
    }
}

int c, n, m;
void input(){
    cin >> c >> n;
    graph::read(n);
    cin >> m;
}

void special1(){
    int center = -1;
    for (int i = 1; i < n; i++){
        if (next[head[i]] != -1){
            center = i;
            break;
        }
    }
    // printf("center %d\n", center);
    // for (int e = head[center]; e != -1; e = next[e])
    //     printf(" to %d", to[e]);
    //     cout << flush;
    // for (int i = 0; i < m; i++)
    for (int i = 0; i < 10; i++)
    {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if (s==t) {cout << "1\n"; continue;} //Case 0
        if (ox == 0 && oy == 0){ //Case 1
            if (s == center || t == center) //1.1
                {if (r > 1) {cout << "1\n"; continue;}
                else {cout << "0\n"; continue;}}
            else {if (r > 2) {cout << "1\n"; continue;} //1.2
                else {cout << "0\n"; continue;}}
        }
        else if (ox == 1 && oy == 1){ //Case4
            if (s == center || t == center) //4.1
                {if (r > 1) {cout << "4\n"; continue;}
                else {cout << "2\n"; continue;}}
            else {if (r == 1) {cout << "3\n"; continue;}
                else if (r == 2) {cout << "7\n"; continue;}
                else {cout << "9\n"; continue;}}
        }
        else{ //Case 2,3
            if (s == center || t == center)
                {if (r > 1) {cout << "2\n"; continue;}
                else {cout << "1\n"; continue;}}
            else {if (r == 1) {cout << "1\n"; continue;}
                else if (r == 2) {cout << "2\n"; continue;}
                else {cout << "3\n"; continue;}}
        }
    }
}

int dfs(int u, int v, int pa){
    if (u == v) return 1;
    for (int e = head[u]; e != -1; e = next[e]){
        int w = to[e];
        if (w == pa) continue;
        int ret2 = dfs(w, v, u);
        if (ret2 > 0) return ret2 + 1;
    }
    return -1;
}

int pa[N][20];
int depth[N];

void dfs2(int u, int p){
    pa[u][0] = p, depth[u] = depth[p] + 1;
    for (int i = 1; i < 20; i++){
        pa[u][i] = pa[pa[u][i-1]][i-1];
    }
    for (int e = head[u]; e != -1; e = next[e]){
        int w = to[e];
        if (w == p) continue;
        dfs2(w, u);
    }
}

void getpa(){
    memset(pa[0], 0, sizeof pa[0]);
    depth[0] = 0;
    dfs2(1, 0);
}

int lca(int u, int v){
    if (depth[u] < depth[v]) swap(u, v);
    int dv = depth[v];
    for (int i = 19; i >= 0; i--)
        if (depth[pa[u][i]] >= dv)
            u = pa[u][i];
    if (u==v) return u;
    for (int i = 19; i >= 0; i--)
        if (pa[u][i] != pa[v][i])
            u = pa[u][i], v = pa[v][i];
    // assert(u != v && pa[u][0] == pa[v][0]);
    return pa[u][0];
}

int dist(int u, int v){
    int l = lca(u,v);
    return depth[u] + depth[v] - depth[l] * 2 + 1;
}

void special2(){
    getpa();
    for (int i = 0; i < m; i++)
    {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if (ox == 0 && oy == 0)
            {if (s == t) {cout << "1\n"; continue;}
            else {cout << "0\n"; continue;}}
        else if (ox == 0 || oy == 0) {cout << "1\n"; continue;}
        else{
            // assert(dist(s, t) == dfs(s, t, -1));
            cout 
            << dist(s, t)
            << '\n';
        }
    }
}

int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    graph::init();
    input();
    if (c == 1)
        special1();
    else if (c == 2)
        special2();
}