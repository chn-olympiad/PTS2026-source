#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>

const int N = 1e5 + 10, M = 2e5 + 10, mod = 998244353, LOG = 23;

int e[M], h[N], ne[M], idx;
inline void add(int u, int v){
    e[idx] = v, ne[idx] = h[u], h[u] = idx ++;
}

int qpow(int x, int d){
    int res = 1;
    while(d){
        if(d & 1){
            res = (res * x) % mod;
        }
        d >>= 1;
        x = (x * x) % mod;
    }
    return res;
}

int c;
int n, m;
int root, aset[N];
int depth[N]={-1}, fa[N][LOG];
int maxsd[N];

void __dfs(int p, int f, int dep){
    depth[p] = dep;
    fa[p][0] = f;
    maxsd[p] = dep;
    for(int k=1;k<=LOG-1;k++){
        fa[p][k] = fa[fa[p][k-1]][k-1];
    }
    for(int i=h[p];~i;i=ne[i]){
        int j = e[i];
        if(j != f){
            __dfs(j, p, dep + 1);
            maxsd[p] = max(maxsd[p], maxsd[j]);
        }
    }
}

int lca(int u, int v){
    if(depth[u] > depth[v]) swap(u, v);
    for(int k=LOG-1;k>=0;k--){
        if(depth[fa[v][k]] >= depth[u]){
            v = fa[v][k];
        }
    }
    if(u == v) return u;
    for(int k=LOG-1;k>=0;k--){
        if(fa[u][k] != fa[v][k]){
            u = fa[u][k];
            v = fa[v][k];
        }
    }
    return fa[u][0];
}

inline int dis(int u, int v){
    return depth[u] + depth[v] - (depth[lca(u, v)] << 1);
}

bool v[N];
int dfs(int p, int q){
    int ps[N], qs[N], cnt1=0, cnt2=0;
    for(int i=h[p];~i;i=ne[i]){
        int j = e[i];
        if(j == fa[p][0]) continue;
        ps[++cnt1] = maxsd[j];
    }
    sort(ps + 1, ps + cnt1 + 1);
    vector<pii> csp, csq;
    for(int i=h[q];~i;i=ne[i]){
        int j = e[i];
        if(j == fa[q][0]) continue;
        qs[++cnt2] = maxsd[j];
    }
    sort(qs + 1, qs + cnt2 + 1);
    int tmp1 = cnt1, tmp2 = cnt2;
    for(;cnt1&&cnt2;){
        if(ps[cnt1] > qs[cnt2]){
            return p;
        }else if(ps[cnt1] < qs[cnt2]){
            return q;
        }else{
            cnt1 --;
            cnt2 --;
        }
    }
    memset(v, 0, sizeof v);
    for(int a=tmp1,b=tmp2;a&&b;){
        int p1, q1;
        for(int i=h[p];~i;i=ne[i]){
            int j = e[i];
            if(!v[j] && maxsd[j] == ps[a]){
                v[j] = 1;
                p1 = j;
            }
        }
        for(int i=h[q];~i;i=ne[i]){
            int j = e[i];
            if(!v[j] && maxsd[j] == qs[b]){
                v[j] = 1;
                q1 = j;
            }
        }
        int res = dfs(p1, q1);
        if(res != 0){
            return res;
        }else{
            a --, b --;
        }
    }
    return 0;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    memset(h, -1, sizeof h);
    cin >> c >> n;
    if(c == 1){
        for(int i=1;i<=n-1;i++){
            int u, v;
            cin >> u >> v;
            add(u, v);
            add(v, u);
            aset[v] ++, aset[u] ++;
        }
        for(int i=-1;i<=n;i++){
            if(aset[i] > 1){
                root = i;
                break;
            }
        }
        cin >> m;
        while(m --){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if(s == t){
                cout << "1\n";
                continue;
            }
            if(ox && oy){
                if(s == root || t == root){
                    if(r >= 2){
                        cout << "4\n";
                    }else{
                        cout << "2\n";
                    }
                }else{
                    int ans = 3;
                    if(r >= 2) ans += 4;
                    if(r >= 3) ans += 2;
                    cout << ans << "\n";
                }
            }else if(ox + oy == 1){
                if(s == root || t == root){
                    if(r >= 2){
                        cout << "2\n";
                    }else{
                        cout << "1\n";
                    }
                }else{
                    int ans = 1;
                    if(r >= 2) ans += 1;
                    if(r >= 3) ans += 1;
                    cout << ans << "\n";
                }
            }else{
                if(s == root || t == root){
                    if(r >= 2){
                        cout << "1\n";
                    }else{
                        cout << "0\n";
                    }
                }else{
                    if(r >= 3){
                        cout << "1\n";
                    }else{
                        cout << "0\n";
                    }
                }
            }
        }
    }
    else if(c == 2){
        for(int i=1;i<=n-1;i++){
            int u, v;
            cin >> u >> v;
            add(u, v);
            add(v, u);
        }
        __dfs(1, 0, 0);
        cin >> m;
        while(m --){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if(!ox && !oy){
                if(s == t){
                    cout << "1\n";
                }else{
                    cout << "0\n";
                }
            }else if(ox + oy == 1){
                cout << "1\n";
            }else{
                cout << dis(s, t) + 1 << "\n";
            }
        }
    }
    else{
        for(int i=1;i<=n-1;i++){
            int u, v;
            cin >> u >> v;
            add(u, v);
            add(v, u);
        }
        __dfs(1, 0, 0);
        cin >> m;
        while(m --){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if(dis(s, t) >= r){
                cout << "0\n";
                continue;
            }
            cout << "1\n";
            // __dfs(s, 0, 0);
            // int maxr=0;
            // for(int i=h[s];~i;i=ne[i]){
            //     int j = e[i];
            //     if(!maxr) maxr = j;
            //     else{
            //         if(dfs(j, maxr) == j){
            //             maxr = j;
            //         }
            //     }
            // }
            // if(maxr == t){
            //     cout << "1\n";
            // }else{
            //     cout << "0\n";
            // }
        }
    }
    if(n > 100000){
        cout << "i had a nice time today(yummy problems).\n";
        cout << "interact.\n";
    }
    return 0;
}
/*
alias run14='g++ -std=c++14 -O2 -Wall -Wextra -o a industry.cpp && ./a'
*/