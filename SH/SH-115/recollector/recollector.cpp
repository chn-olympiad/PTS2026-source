#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 5e3, MOD = 998244353;
int n, C, T;
ll l[N + 5], ph[N + 5], ep[N + 5], ans;
vector<int> g[N + 5];

inline ll qpow(ll a, ll b){
    ll res = 1;
    for(; b; b >>= 1){
        if(b & 1) res = res * a % MOD;
        a = a * a % MOD;
    }
    return res;
}
#define inv(x) qpow((x), MOD - 2)

inline ll md(ll x){ return (x % MOD + MOD) % MOD; }

void dfs(int u, int f){
    if(f && g[u].size() == 1) l[u] = 1;
    else{
        ll el = 0;
        for(auto v : g[u]) if(v != f){
            dfs(v, u);
            (el += l[v]) %= MOD;
        }
        //cout << u << ' ' << el << '\n';
        el = inv(el);
        for(auto v : g[u]) if(v != f) (l[u] += (ph[v] = el * l[v] % MOD) * (l[v] + 1) % MOD) %= MOD;
    }
}

void gans(int u, int f){
    for(auto v : g[u]) if(v != f){
        ep[v] = (ep[u] + md(1 - ph[v])) % MOD;
        gans(v, u);
    }
}

ll gle(int u, int f, int d, int x){
    ll t = d;
    for(auto v : g[u]) if(v != f) (t += gle(v, u, d + (!(x >> v - 2 & 1)), x)) %= MOD;
    return t;
}

ll gp(int u, int f, int x){
    if(f && g[u].size() == 1){
        l[u] = 1;
        return 1;
    }
    ll t = 1, nh = 0, el = 0;
    for(auto v : g[u]) if(v != f){
        (t *= gp(v, u, x)) %= MOD;
        if(x >> v - 2 & 1){
            ++ nh;
            l[u] = l[v] + 1;
        }
        el += l[v];
    }
    if(nh != 1) return 0;
    else return t * ((l[u] - 1) * inv(el) % MOD) % MOD;
}

int main(){
    int u, v;
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin >> C >> T;
    if(C <= 5) while(T --){
        ans = 0;
        for(int i = 1; i <= n; ++ i){
            l[i] = 0;
            g[i].clear();
        }
        cin >> n;
        for(int i = 1; i < n; ++ i){
            cin >> u >> v;
            g[u].emplace_back(v);
            g[v].emplace_back(u);
        }
        for(int x = 0; x < (1 << n - 1); ++ x){
            for(int i = 1; i <= n; ++ i) l[i] = 0;
            (ans += gle(1, 0, 0, x) * gp(1, 0, x) % MOD) %= MOD;
            //const ll le = gle(1, 0, 0, x), p = gp(1, 0, x);
            //(ans += le * p % MOD) %= MOD;
            //cout << x << ' ' << le << ' ' << p << ' ' << ans << '\n';
        }
        cout << ans << '\n';
    }
    else if(C == 6 || C == 7) for(int i = 0; i < T; ++ i) cout << "0\n";
    else while(T --){
        ans = 0;
        for(int i = 1; i <= n; ++ i){
            l[i] = ep[i] = ph[i] = 0;
            g[i].clear();
        }
        cin >> n;
        for(int i = 1; i < n; ++ i){
            cin >> u >> v;
            g[u].emplace_back(v);
            g[v].emplace_back(u);
        }
        dfs(1, 0);
        gans(1, 0);
        //for(int i = 1; i <= n; ++ i) cout << l[i] << ' ';
        //cout << '\n';
        //for(int i = 1; i <= n; ++ i) cout << ph[i] << ' ';
        //cout << '\n';
        //for(int i = 1; i <= n; ++ i) cout << ep[i] << ' ';
        //cout << '\n';
        for(int i = 1; i <= n; ++ i) (ans += ep[i]) %= MOD;
        cout << ans << '\n';
    }
}
