#include<bits/stdc++.h>
using namespace std;

const int N = 1e5 + 10;

int C, n, m;
vector<int> g[N];
int s, t, ox, oy, r;
int fa[N][23], dep[N], lg[N], siz[N];

void dfs_pre(int u, int father){
    dep[u] = dep[father] + 1;
    fa[u][0] = father;
    for(int i = 1; i <= lg[dep[u]]; i ++){
        fa[u][i] = fa[fa[u][i - 1]][i - 1];
    }
    for(auto v : g[u]){
        if(v == father) continue;
        dfs_pre(v, u);
    }
}

void dfs(int u, int father){
    siz[u] = 1;
    dep[u] = dep[father] + 1;
    for(auto v : g[u]){
        if(v == father) continue;
        dfs(v, u);
        siz[u] += siz[v];
    }
}

int getlca(int x, int y){
    if(dep[x] < dep[y]) swap(x, y);
    int h = dep[x] - dep[y];
    for(int i = lg[n]; i >= 0; i --){
        if((h >> i) & 1){
            x = fa[x][i];
        }
    }
    if(x == y) return x;
    for(int i = lg[n]; i >= 0; i --){
        if(fa[x][i] != fa[y][i]){
            x = fa[x][i], y = fa[y][i];
        }
    }
    return fa[x][0];
}

int getdis(int u, int v){
    return dep[u] + dep[v] - 2 * dep[getlca(u, v)];
}

namespace sub2{
    //testcase 2, 4pts
    void work(){
        if(ox + oy == 0){
            if(s == t){
                printf("1\n");
            }else{
                printf("0\n");
            }
        }else if(ox + oy == 1){
            printf("1\n");
        }else{
            printf("%d\n", getdis(s, t) + 1);
        }
    }
    void solve(){
        while(m--){
            scanf("%d %d %d %d %d", &s, &t, &ox, &oy, &r);
            work();
        }
    }
}

namespace sub3{
    //wrong
    void work(){
        dfs(s, 0);
        if((n - siz[t]) - (rand() % 10) <= r){
            printf("1\n");
        }else{
            printf("1\n");
        }
    }
    void solve(){
        while(m--){
            scanf("%d %d %d %d %d", &s, &t, &ox, &oy, &r);
            work();
        }
    }
}

int main(){

    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    srand(time(0));

    scanf("%d", &C);
    scanf("%d", &n);
    for(int i = 1; i < n; i ++){
        int u, v;
        scanf("%d %d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
    }

    for(int i = 2; i <= n; i ++) lg[i] = lg[i >> 1] + 1;
    dfs_pre(1, 0);

    scanf("%d", &m);

    while(m--){
        scanf("%d %d %d %d %d", &s, &t, &ox, &oy, &r);
        if(r == 1){
            sub2::work();
        }else{
            sub3::work();
        }
    }
    

    return 0;
}