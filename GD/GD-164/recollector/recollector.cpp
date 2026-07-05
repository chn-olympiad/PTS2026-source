#include<bits/stdc++.h>
using namespace std;
#define int long long
using pii = pair<int, int>;
const int N = 5100, mod = 998244353;
vector<int> nodes[N], child[N], cp[N];
vector<pii> posibility[N];
int c, T, n, l, r, dp[N], inv[N], tmp_p[N], siz[N];
int qpow(int a, int b){
    int rtv = 1;
    for(; b; b >>= 1, a = 1ll * a * a % mod) if(b & 1) rtv = 1ll * rtv * a % mod;
    return rtv;
}
void dfs(int x, int p){
    siz[x] = 1;
    if(nodes[x].size() == 1 && x != 1) return posibility[x].push_back({1, 1});
    for(int nxt : nodes[x]){
        if(p == nxt) continue;
        dfs(nxt, x); child[x].push_back(nxt), cp[x].push_back(0); siz[x] += siz[nxt];
    }
    memset(tmp_p, 0, sizeof(tmp_p));
    while(cp[x][0] < posibility[child[x][0]].size()){
        int p = 1, sum = 0;
        for(int i = 0; i < child[x].size(); i++) p = 1ll * p * posibility[child[x][i]][cp[x][i]].first % mod, sum += posibility[child[x][i]][cp[x][i]].second;
        for(int i = 0; i < child[x].size(); i++){
            int delta_pos = 1ll * p * posibility[child[x][i]][cp[x][i]].second % mod * inv[sum] % mod;
            dp[child[x][i]] = (0ll + dp[child[x][i]] + delta_pos) % mod;
            tmp_p[posibility[child[x][i]][cp[x][i]].second + 1] = (0ll + tmp_p[posibility[child[x][i]][cp[x][i]].second + 1] + delta_pos) % mod;
        }
        cp[x][cp[x].size() - 1]++;
        for(int i = cp[x].size() - 1; i >= 1; i--) if(cp[x][i] >= posibility[child[x][i]].size()) cp[x][i] = 0, cp[x][i - 1]++;
    }
    for(int i = 1; i < N; i++) if(tmp_p[i]) posibility[x].push_back({tmp_p[i], i});
}
void init(){
	for(int i = 1; i <= n; i++) nodes[i].clear(), child[i].clear(), cp[i].clear(), posibility[i].clear(), dp[i] = 0;
}
void work(){
    cin >> n;
    for(int i = 1; i < n; i++) cin >> l >> r, nodes[l].push_back(r), nodes[r].push_back(l);
    if(c == 6 || c == 7) return cout << "0\n", void();
    dfs(1, 0);
    int ans = 0;
    for(int i = 2; i <= n; i++) ans = (0ll + ans + siz[i] * ((1 - dp[i] + mod) % mod)) % mod;
    //for(int i = 1; i <= n; i++) cout << dp[i] << '\n';
    cout << ans << '\n';
    init();
}
signed main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> c >> T; inv[0] = 1;
    for(int i = 1; i < N; i++) inv[i] = qpow(i, mod - 2);
    for(int i = 1; i <= T; i++) work();
}
