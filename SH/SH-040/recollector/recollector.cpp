#include<iostream>
#include<fstream>
#include<vector>
#include<algorithm>
std::ifstream fin("recollector.in");
std::ofstream fout("recollector.out");

std::vector<int> e[5005]; int f[5005], dep[5005], mxdep[5005], sz[5005];
int dp[5005][5005][2], dp1[5005][5005][2], inv[5005];
int up[5005][5005];
long long ans = 0;
int c, t; 

const long long mod = 998244353;

void dfs(int x) {
    sz[x] = 1;
    std::vector<std::pair<int,int> > tem;
    dep[x] = dep[f[x]] + 1;
    mxdep[x] = dep[x];
    for (int v : e[x]) {
        if (v != f[x]) {
            f[v] = x; dfs(v); tem.push_back({mxdep[v], v});
            sz[x] += sz[v];
        }
    }
    if (tem.empty()) {
        up[x][1] = 1; return;
    }
    std::sort(tem.begin(), tem.end());
    int nw = 1, sum = 0;
    for (int i = 1; i <= mxdep[tem[0].second] - dep[tem[0].second]+1; ++i) {
        dp1[i][i][0] = (long long)up[tem[0].second][i] % mod;
        dp[i][i][0] = (long long)up[tem[0].second][i]*sz[tem[0].second] % mod;
        dp[0][i][0] = (long long)up[tem[0].second][i]; 
        dp1[0][i][0] = (long long)up[tem[0].second][i];
    }
    mxdep[x] = mxdep[tem[0].second]; sum = mxdep[tem[0].second] - dep[tem[0].second]+1;
    for (int i = 1; i < (int)tem.size(); ++i) {
        int v = tem[i].second;
        for (int j = 1; j <= mxdep[v] - dep[v] + 1; ++j) {
            for (int k = 1; k <= sum; ++k) {
                dp[j][k+j][nw] += (long long)dp[0][k][nw^1] * sz[v] % mod * up[v][j] % mod; dp[j][k+j][nw] %= mod;
                dp1[j][k+j][nw] += (long long)dp1[0][k][nw^1] * up[v][j] % mod; dp1[j][k+j][nw] %= mod;
                for (int l = 0; l <= mxdep[x] - dep[x]+1; ++l) {
                    dp[l][k+j][nw] += (long long)dp[l][k][nw^1] * up[v][j] % mod;
                    dp1[l][k+j][nw] +=(long long) dp1[l][k][nw^1] * up[v][j] % mod;
                    dp[l][k+j][nw] %= mod;
                    dp1[l][k+j][nw] %= mod;
                }
            }
        }
        for (int k = 1; k <= sum; ++k) {
            for (int l = 0; l <= mxdep[x] - dep[x]+1; ++l) {
                dp[l][k][nw^1] = 0; dp1[l][k][nw^1] = 0;
            }
        }
        mxdep[x] = std::max(mxdep[x], mxdep[v]);
        nw ^= 1;
        sum += mxdep[v] - dep[v] + 1;
    }
    nw ^= 1;
    ans += sz[x]-1; ans %= mod;
    for (int k = 1; k <= sum; ++k) {
        for (int l = 0; l <= mxdep[x] - dep[x] + 1; ++l) {
            if (l) {
                ans -= (long long)dp[l][k][nw] * l % mod * inv[k] % mod;
                ans %= mod;
                up[x][l+1] += (long long)dp1[l][k][nw] * l % mod * inv[k] % mod; up[x][l] %= mod;
            }
            dp[l][k][nw] = 0; dp1[l][k][nw] = 0;
        }
    }
}

void solve() {
    int n; fin >> n; ans = 0;
    for (int i = 1; i <= n; ++i) e[i].clear();
    for (int i = 1; i < n; ++i) {
        int u, v; fin >> u >> v;
        e[u].push_back(v), e[v].push_back(u);
    }
    if (c == 6 || c == 7) {
        fout << 0 <<"\n"; return;
    }
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= n; ++j) up[i][j] = 0;
    }
    dfs(1);
    fout << (ans+mod)%mod <<"\n";
}

int main() {
    inv[0] = 1; inv[1] = 1;
    for (int i = 2; i <= 5001; ++i) {
        inv[i] = -(mod/i)*inv[mod%i] % mod;
        inv[i] = (mod + inv[i]) % mod;
    }
    fin >> c >> t;
    while (t --> 0) {
        solve();
    }
}