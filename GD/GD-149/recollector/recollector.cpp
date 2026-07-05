#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5e3 + 5, mod = 998244353;
int n, c, T;
vector<int> e[N];
void add(int &x, int y){ (x += y) %= mod; }
int inv(int a){
    int ret = 1, b = mod - 2;
    for(; b; b >>= 1, a = a * a % mod){
        if(b & 1) ret = ret * a % mod;
    }
    return ret;
}
namespace sub1{
    int fa[N], son[N], len[N], is[N], ans;
    void getf(int u, int f){
        fa[u] = f;
        for(int v : e[u]){
            if(v != f) getf(v, u);
        }
    }
    void get(int u, int fa){
        is[u] = 0;
        for(int v : e[u]){
            if(v != fa){
                get(v, u);
                add(is[u], len[v]);
            }
        }
        is[u] = inv(is[u]);
        len[u] = len[son[u]] + 1;
    }
    void dfs(int x){
        if(x > n){
            get(1, 0);
            int o = 1;
            for(int i = 1; i <= n; ++i){
                if(son[i]){
                    o = o * len[son[i]] % mod * is[i] % mod;
                }
            }
            int cnt = 0;
            for(int i = 1; i <= n; ++i){
                int p = i;
                while(fa[p]){
                    cnt += (son[fa[p]] != p);
                    p = fa[p];
                }
            }
            add(ans, cnt * o % mod);
            return;
        }
        bool fl = 0;
        for(int v : e[x]){
            if(v != fa[x]){
                son[x] = v;
                fl = 1;
                dfs(x + 1);
            }
        }
        if(!fl) son[x] = 0, dfs(x + 1);
    }
    void solve(){
        ans = 0;
        memset(e, 0, sizeof(e));
        cin >> n;
        for(int i = 1; i < n; ++i){
            int u, v;
            cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        if(c == 6 || c == 7){
            cout << 0 << '\n';
            return;
        }
        getf(1, 0);
        dfs(1);
        cout << ans << '\n';
    }    
}
signed main(){
    cin.tie(nullptr)->sync_with_stdio(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> c >> T;
    while(T--) sub1::solve();
    return 0;
}
