#include <bits/stdc++.h>
using namespace std;
int c;
namespace sub1{
    const int N = 2e3 + 5;
    int f[N][N], n, d[N], p[N], rnk[N];
    vector<int> e[N];
    void chmax(int &x, int y){ x = max(x, y); }
    void dfs(int u, int fa){
        p[u] = fa;
        for(int v : e[u]){
            if(v != fa){
                dfs(v, u);
                chmax(d[u], d[v]);
            }
        }
        d[u]++;
    }
    void get(int u, vector<int> &x){
        for(int v : e[u]){
            if(v != p[u]){
                x.push_back(v);
                get(v, x);
            }
        }
    }
    bool cmp(int x, int y){
        vector<int> p, q;
        get(x, p), get(y, q);
        auto scmp = [&](int x, int y){ return rnk[x] > rnk[y]; };
        sort(p.begin(), p.end(), scmp);
        sort(q.begin(), q.end(), scmp);
        for(int i = 0; i < min(p.size(), q.size()); ++i){
            if(rnk[p[i]] != rnk[q[i]]) return rnk[p[i]] < rnk[q[i]];
        }
        if(p.size() != q.size()) return p.size() < q.size();
        return 0;
    }
    void solve(){
        cin >> n;
        for(int i = 1; i < n; ++i){
            int u, v;
            cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        for(int i = 1; i <= n; ++i){
            memset(d, 0, sizeof(d));
            memset(rnk, 0, sizeof(rnk));
            dfs(i, 0);
            vector<vector<int> > rge(d[i] + 1);
            int cnt = 1;
            for(int j = 1; j <= n; ++j) rge[d[j]].push_back(j);
            for(int x : rge[1]) rnk[x] = cnt;
            for(int k = 2; k <= d[i]; ++k){
                sort(rge[k].begin(), rge[k].end(), cmp);
                if(!rge[k].empty()){
                    rnk[rge[k].front()] = ++cnt;
                    for(int j = 1; j < rge[k].size(); ++j){
                        if(cmp(rge[k][j - 1], rge[k][j])) ++cnt;
                        rnk[rge[k][j]] = cnt;
                    }
                }
            }
            vector<int> tmp(n);
            iota(tmp.begin(), tmp.end(), 1);
            sort(tmp.begin(), tmp.end(), [](int x, int y){
                return rnk[x] > rnk[y];
            });
            int nw = 1;
            f[i][tmp.front()] = 1;
            for(int j = 1; j < tmp.size(); ++j){
                if(rnk[tmp[j]] != rnk[tmp[j - 1]]) nw = j + 1;
                f[i][tmp[j]] = nw;
            }
        }
        int m;
        cin >> m;
        while(m--){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            cout << (f[s][t] <= r) << '\n';
        }
    }
}
int main(){
    cin.tie(nullptr)->sync_with_stdio(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c;
    sub1::solve();
    return 0;
}