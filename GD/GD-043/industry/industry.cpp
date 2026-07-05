#include<bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int c, n, u, v, m;
int s, t, ox, oy, r;
bool typA, typ2, typ3, typ4;
vector<int> to[N];

int rt;

inline void init(){
    if(c == 1) typA = true;
    else if(c == 2) typ2 = true;
    else if(c == 3 || c == 4) typ3 = true;
    else typ4 = true;
}
inline int f(int x, int y){
    if(x == rt){
        if(y == rt) return 1;
        return 2;
    }
    if(y == x) return 1;
    if(y == rt) return 2;
    return 3;
}

int fa[N][20], dep[N];
inline void dfs(int u, int from){
    for(int i = 1; i < 20; ++i) fa[u][i] = fa[fa[u][i - 1]][i - 1];
    for(auto v : to[u])
        if(v ^ from){
            fa[v][0] = u, dep[v] = dep[u] + 1;
            dfs(v, u);
        }
}
inline int lca(int x, int y){
    if(dep[x] < dep[y]) swap(x, y);
    for(int i = 19; ~i; --i) if(dep[fa[x][i]] >= dep[y]) x = fa[x][i];
    if(x == y) return x;
    for(int i = 19; ~i; --i) if(fa[x][i] ^ fa[y][i]) x = fa[x][i], y = fa[y][i];
    return fa[x][0];
}
signed main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c;
    init();
    // typA = true;
    // typ2 = true;
    cin >> n;
    for(int i = 1; i < n; ++i) scanf("%d%d", &u, &v), to[u].push_back(v), to[v].push_back(u);
    cin >> m;
    if(typA){
        rt = 1;
        for(int i = 1; i <= n; ++i) if(to[i].size() > 1) {rt = i; break;}
        while(m--){
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            vector<int> X, Y, ch;
            if(s == t) ch.push_back(s);
            else if(s == rt) ch.push_back(s), ch.push_back(t);
            else{
                if(t == rt) ch.push_back(s), ch.push_back(t);
                else ch.push_back(s), ch.push_back(rt), ch.push_back(t);
            }
            if(ox) X = ch;
            else X.push_back(s);
            if(oy) Y = ch;
            else Y.push_back(t);
            
            int ans = 0;
            for(auto x : X)
                for(auto y : Y)
                    ans += (f(x, y) <= r); 
            printf("%d\n", ans);
        }
    }
    if(typ2){
        dfs(1, 0);
        while(m--){
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            int dis = dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1;
            if(!ox && !oy) printf("%d\n", s == t);
            else if(!ox && oy) printf("1\n");
            else if(ox && !oy) printf("1\n");
            else printf("%d\n", dis);
        }
    }
    else{

    }
    return 0;
}
/*
93072 97658 0 1 4
*/