#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+1, K = 17;
int c, n, m, s, t, ox, oy, r;
vector<int> e[N];
struct Set{
    vector<int> a;
} A[N];
bool operator<(Set a, Set b){
    sort(a.a.begin(), a.a.end(), [](int i, int j){return !(A[i]<A[j]);});
    sort(b.a.begin(), b.a.end(), [](int i, int j){return !(A[i]<A[j]);});
    for(size_t i=0;i<a.a.size()&&i<b.a.size();++i){
        if (A[a.a[i]] < A[b.a[i]]) return true;
        if (A[b.a[i]] < A[a.a[i]]) return false;
    }
    return a.a.size() < b.a.size();
}
// LCA
int dfn[N], dep[N], fa[N], f[N][K], lb[N], tot;
void dfs0(int u){
    f[dfn[u]=++tot][0] = u;
    for(auto v:e[u]){
        if (v==fa[u]) continue;
        fa[v] = u;
        dep[v] = dep[u] + 1;
        dfs0(v);
    }
}
inline int merge(int u, int v){return dep[u]<dep[v]?u:v;}
void initlca(){
    for(int j=1;j<K;++j) for(int i=1;i+(1<<j)-1<=n;++i) f[i][j] = merge(f[i][j-1], f[i+(1<<j-1)][j-1]);
}
inline int lca(int u, int v){
    if (u==v) return u;
    u = dfn[u], v= dfn[v];
    if (u > v) swap(u, v);
    ++u;
    int k = lb[v-u+1];
    return fa[merge(f[u][k], f[v-(1<<k)+1][k])];
}
// DFS
void dfs(int u, int fa){
    A[u].a.clear();
    for(auto v:e[u]){
        if (v==fa) continue;
        dfs(v, u);
        A[u].a.push_back(v);
        for(auto i:A[v].a) A[u].a.push_back(i);
    }
}
int fx(int y){
    int ans = 1;
    for(int i=1;i<=n;++i) if (A[y]< A[i]) ++ans;
    return ans;
}

int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    for(int i=2;i<N;++i) lb[i] = lb[i>>1]+1;
    cin>>c>>n;
    for(int i=1;i<n;++i){
        int u, v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs0(1);
    initlca();
    cin>>m;
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        vector<int> X(0), Y(0);
        if (ox){
            int lc = lca(s, t);
            int u = s;
            while(u!=lc) X.push_back(u), u = fa[u];
            u = t;
            while(u!=lc) X.push_back(u), u = fa[u];
            X.push_back(lc);
            if (oy) Y = X;
            else Y.push_back(t);
        } else {
            X.push_back(s);
            if (oy){
                int lc = lca(s, t);
                int u = s;
                while(u!=lc) Y.push_back(u), u = fa[u];
                u = t;
                while(u!=lc) Y.push_back(u), u = fa[u];
                Y.push_back(lc);
            } else Y.push_back(t);
        }
        int ans = 0;
        for(auto x:X){
            dfs(x, 0);
            for(auto y:Y){
                // f(x, y)
                if (fx(y) <= r) ++ans;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
