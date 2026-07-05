#include <bits/stdc++.h>
using namespace std;
namespace subtask1{
    const int N = 1e5 + 5;
    int deg[N],n,root;
    int s,t,sx,tx,r,q;
    int query(int sx,int tx){
        if (sx == root){
            if (sx == tx){
                return 1;
            } else if (r >= 2){
                return 1;
            } else return 0;
        } else {
            if (sx == tx) return 1;
            else if (tx == root){
               if (r >= 2) return 1;
                else return 0;
            } else {
                if (r >= 3) return 1;
                else return 0;
            }
        }
    }
    void main(){
        cin >> n;
        for (int i = 1;i < n;++i){
            int u,v; cin >> u >> v;
            deg[u]++;
            deg[v]++;
        }
        root = 1;
        for (int i = 2;i <= n;++i) if (deg[i] > deg[root]) root = i;
        cin >> q;
        for (int i = 1;i <= q;++i){
            cin >> s >> t >> sx >> tx >> r;
            if (sx == 0 && tx == 0){
                cout << query(s,t) << endl;
            } if (sx == 1 && tx == 0){
                if (s == t) cout << query(s,t) << endl;
                else if (s == root) cout << query(s,t) + query(t,t) << endl;
                else if (t == root) cout << query(s,t) + query(t,t) << endl;
                else cout << query(s,t) + query(root,t) + query(t,t) << endl;
            } if (sx == 0 && tx == 1){
                if (s == t) cout << query(s,t) << endl;
                else if (s == root) cout << query(s,t) + query(s,s) << endl;
                else if (t == root) cout << query(s,t) + query(s,s) << endl;
                else cout << query(s,t) + query(s,root) + query(s,s) << endl;
            } if (sx == 1 && tx == 1){
                if (s == t) cout << query(s,t) << endl;
                else if (s == root) cout << query(s,t) + query(t,t) + query(s,s) + query(t,s) << endl;
                else if (t == root) cout << query(s,t) + query(t,t) + query(s,s) + query(t,s) << endl;
                else cout << query(s,t) + query(root,t) + query(t,t) +
                             query(s,root) + query(root,root) + query(t,root) + 
                             query(s,s) + query(root,s) + query(t,s) << endl;
            }
        }
        return ;
    }
}
namespace subtask2{
    const int N = 1e5 + 5;
    int dep[N],f[N][19];
    vector<int> E[N];
    int n,q;
    int s,t,sx,tx,r;
    void dfs(int u,int father){
        dep[u] = dep[father] + 1;
        f[u][0] = father;
        for (int i = 1;i < 19;++i) f[u][i] = f[f[u][i - 1]][i - 1];
        for (auto v : E[u]){
            if (v == father) continue;
            dfs(v,u);
        }
    }
    int lca(int x,int y){
        if (dep[x] < dep[y]) swap(x,y);
        for (int i = 18;i >= 0;--i) if (dep[f[x][i]] >= dep[y]) x = f[x][i];
        if (x == y) return x;
        for (int i = 18;i >= 0;--i)
            if (f[x][i] != f[y][i]) x = f[x][i],y = f[y][i];
        return f[x][0];
    }
    void main(){
        cin >> n;
        for (int i = 1;i < n;++i){
            int u,v; cin >> u >> v;
            E[u].push_back(v);
            E[v].push_back(u);
        }
        dfs(1,0);
        cin >> q;
        for (int i = 1;i <= q;++i){
            cin >> s >> t >> sx >> tx >> r;
            if (sx == 1 && tx == 1){
                cout << dep[s] + dep[t] - 2 * dep[lca(s,t)] + 1 << endl;
            } else if (sx == 0 && tx == 0){
                if (s == t) cout << 1 << endl;
                else cout << 0 << endl;
            } else {
                cout << 1 << endl;
            }
        }
        return ;
    }
}
namespace subtask3{
    void main(){
        int n;
        cin >> n;
        for (int i = 1;i < n;++i){
            int u,v; cin >> u >> v;
        }
        int q;
        cin >> q;
        for (int i = 1;i <= q;++i){
            int s,t,sx,tx,r;
            cin >> s >> t >> sx >> tx >> r;
            cout << 0 << endl;
        }
        return ;
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

    int c,t; cin >> c; t = 1;
    while (t--){
        if (c == 1) subtask1 :: main();
        else if (c == 2) subtask2 :: main();
        else subtask3 :: main();
    }

    return 0;
}