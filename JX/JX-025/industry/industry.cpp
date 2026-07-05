#include <bits/stdc++.h>
using namespace std;


const int N = 1e5+5;
int c;
int n;
int m;
int ans;
vector<int> G[N];


namespace LCA{
    int fa[N][25], dep[N];
    void dfs(int u){
        dep[u] = dep[fa[u][0]]+1;
        for(int i = 1; i <= 20; i++) fa[u][i] = fa[fa[u][i-1]][i-1];
        for(int v:G[u]){
            if(v == fa[u][0]) continue;
            fa[v][0] = u;
            dfs(v);
        }
    }
    int LCA(int a, int b){
        if(a == b) return a;
        if(dep[a] < dep[b]) swap(a,b);
        for(int i = 20; i >= 0; i--)
            if(dep[fa[a][i]] >= dep[b]) a = fa[a][i];
        if(a == b) return a;
        for(int i = 20; i >= 0; i--)
            if(fa[a][i] != fa[b][i]) a = fa[a][i], b = fa[b][i];
        return fa[a][0];
    }
}


struct node{
    vector<int> num;
    bool operator>(const node&a){
        for(int i = 0; i < min(num.size(), a.num.size()); i++){
            if(num[i] == a.num[i]) continue;
            return num[i] > a.num[i];
        }
        return num.size() > a.num.size();
    }
    bool operator<(const node&a){
        for(int i = 0; i < min(num.size(), a.num.size()); i++){
            if(num[i] == a.num[i]) continue;
            return num[i] < a.num[i];
        }
        return num.size() < a.num.size();
    }
}f[N];

void merge(node &a, node b){
    for(int i:b.num) a.num.push_back(i+1);
}
void dfs(int u, int fa){
    for(int v:G[u]){
        if(v == fa) continue;
        if(G[v].size() == 1) f[u].num.push_back(0);
        else{
            dfs(v,u);
            merge(f[u], f[v]);
        }
    }
    sort(f[u].num.begin(), f[u].num.end(), [](int a, int b){return a>b;});
}
void init(int s, int r){
    for(int i = 1; i <= n; i++) f[i].num.clear();
    dfs(s, 0);
}
int cal(int t){
    int rank = 1;
    for(int i = 1; i <= n; i++){
        if(f[i] > f[t]) rank++;
    }
    return rank;
}

int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c;
    cin >> n;
    for(int i = 1, u, v; i < n; i++){
        scanf("%d%d", &u, &v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    LCA::fa[1][0] = 1;
    LCA::dfs(1);

    cin >> m;
    for(int i = 1, s, t, ox, oy, r; i <= m; i++){
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        ans = 0;
        if(ox == oy && ox == 0){
            init(s,r);
            ans += (cal(t) <= r);
        }
        else if(ox == 1){
            int ts = s, tt = t;
            int fa = LCA::LCA(s,t);
            while(LCA::fa[ts][0] != fa){
                init(ts, r);
                ts = LCA::fa[ts][0];

                ans += (cal(t) <= r);
            }
            while(LCA::fa[tt][0] != fa){
                init(tt, r);
                tt = LCA::fa[tt][0];

                ans += (cal(t) <= r);
            }
            init(fa, r);

            ans += (cal(t) <= r);
        }
        else if(oy == 1){
            int ts = s, tt = t;
            int fa = LCA::LCA(s,t);
            init(s, r);
            while(LCA::fa[ts][0] != fa){
                ts = LCA::fa[ts][0];
                ans += (cal(ts) <= r);
            }
            while(LCA::fa[tt][0] != fa){
                tt = LCA::fa[tt][0];
                ans += (cal(tt) <= r);
            }
            ans += (cal(fa) <= r);
        }else{
            int tsa = s, tta = t;
            int fa = LCA::LCA(s,t);
            while(LCA::fa[tsa][0] != fa){
                init(tsa, r);
                tsa = LCA::fa[tsa][0];

                int ts = s, tt = t;
                while(LCA::fa[ts][0] != fa){
                    ts = LCA::fa[ts][0];
                    ans += (cal(ts) <= r);
                }
                while(LCA::fa[tt][0] != fa){
                    tt = LCA::fa[tt][0];
                    ans += (cal(tt) <= r);
                }
                ans += (cal(fa) <= r);
            }
            while(LCA::fa[tta][0] != fa){
                init(tta, r);
                tta = LCA::fa[tta][0];

                int ts = s, tt = t;
                while(LCA::fa[ts][0] != fa){
                    ts = LCA::fa[ts][0];
                    ans += (cal(ts) <= r);
                }
                while(LCA::fa[tt][0] != fa){
                    tt = LCA::fa[tt][0];
                    ans += (cal(tt) <= r);
                }
                ans += (cal(fa) <= r);
            }
            init(fa, r);
            int ts = s, tt = t;
            while(LCA::fa[ts][0] != fa){
                ts = LCA::fa[ts][0];
                ans += (cal(ts) <= r);
            }
            while(LCA::fa[tt][0] != fa){
                tt = LCA::fa[tt][0];
                ans += (cal(tt) <= r);
            }
            ans += (cal(fa) <= r);
        }
        printf("%d\n", ans);
    }
}