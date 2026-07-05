#include<bits/stdc++.h>
using namespace std; 

namespace Main {

#define int long long
#define ld long double
#define all(x) begin(x), end(x)
#define rep(i, l, r) for(int i(l), END##i(r); i <= END##i; ++ i) 
#define per(i, r, l) for(int i(r), END##i(l); i >= END##i; -- i) 

const int mod = 998244353; 

template<class T>
inline void cmin(T& x, const T& y) { x = min(x, y); }
template<class T>
inline void cmax(T& x, const T& y) { x = max(x, y); }

const int N = 5010; 

int n, inv[N]; 
vector<int>tr[N]; 
int siz[N], hgt[N]; 

int ans; 
vector<int>dp[N]; 
vector<int>ph[N], sh[N], h; 
void merge(vector<int>&C, const vector<int>& A, const vector<int>& B) {
    C.resize((int)(A.size() + B.size()) - 1, 0); 
    rep(i, 0, (int)(A.size()) - 1) rep(j, 0, (int)(B.size() - 1)) 
        (C[i + j] += A[i] * B[j]) %= mod; 
}

void dfs(int u, int fath) {
    if (fath) 
        tr[u].erase(find(all(tr[u]), fath)); 

    siz[u] = hgt[u] = 1; 
    for (int v : tr[u]) 
        dfs(v, u), 
        cmax(hgt[u], hgt[v] + 1), 
        siz[u] += siz[v]; 
    
    int sct = (int)(tr[u].size() - 1); 
    dp[u].resize(hgt[u] + 1, 0); 
    if (sct < 0) { 
        dp[u][1] = 1; 
        return;
    } 
    ph[0].resize(1, 1); 
    rep(i, 0, sct - 1) 
        merge(ph[i + 1], ph[i], dp[tr[u][i]]); 
    sh[sct].resize(1, 1); 
    per(i, sct, 1) 
        merge(sh[i - 1], sh[i], dp[tr[u][i]]); 

    rep(i, 0, sct) {
        h.clear();
        merge(h, ph[i], sh[i]); 
        int v = tr[u][i]; 
        ans += siz[v]; 
        rep(j, 0, hgt[v]) rep(k, 0, (int)(h.size()) - 1) {
            int pr = (dp[v][j] * h[k] % mod) * (j * inv[j + k] % mod) % mod;
            (dp[u][j + 1] += pr) %= mod, 
            (ans += mod - pr * siz[v] % mod) %= mod; 
        }
    } 

    rep(i, 0, sct) 
        vector<int>().swap(ph[i]), 
        vector<int>().swap(sh[i]); 
}

void ERoRain() {
    scanf ("%lld", &n); 
    inv[1] = 1; 
    rep(i, 2, n) 
        inv[i] = (mod - mod / i) * inv[mod % i] % mod; 
    rep(i, 1, n - 1) {
        int u = 0ll, v = 0ll;
        scanf ("%lld%lld", &u, &v); 
        tr[u].emplace_back(v); 
        tr[v].emplace_back(u); 
    } 
    dfs(1, 0); 
    printf ("%lld\n", ans); 

    ans = 0ll; 
    rep(i, 1, n) 
        tr[i].clear(), 
        vector<int>().swap(dp[i]); 
}

signed main() {
    ld start_time = clock(); 
    int T; scanf ("%*d%lld", &T); 
    while (T --) ERoRain(); 
    fprintf (stderr, "Time : %Lfs\n", (clock() - start_time) / CLOCKS_PER_SEC); 
    return 0; 
}

} signed main() {
    freopen("recollector.in", "r", stdin); 
    freopen("recollector.out", "w", stdout); 
    Main::main(); 
    return 0; 
}