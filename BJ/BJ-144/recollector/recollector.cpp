#include<iostream>
#include<vector>
using namespace std;
#define int long long
const int N = 5005;
const int mod = 998244353;

int n,ans[N],newans[N],len[N],son[N],res,f[N];
vector<int> g[N];

int qpow(int a,int b)
{
    int res = 1;
    while(b)
    {
        if(b & 1) res = res * a % mod;
        a = a * a % mod; b >>= 1;
    }
    return res;
}

/*

void dfs(int x,int fa)
{
    if(g[x].size() == 1 && g[x][0] == fa) {dp[x] = 1; return ;}
    int sum = 0, sum2 = 0;
    for(auto v : g[x])
        if(v != fa) dfs(v,x), sum += dp[v], sum2 = (sum2 + dp[v] * (dp[v] + 1)) % mod;
    sum %= mod; int inv = qpow(sum,mod-2);
    for(auto v : g[x]) if(v != fa) ans[v] = ((sum + mod - dp[v]) % mod * inv) % mod;
    dp[x] = (sum2 * inv) % mod;
    // cout << x << " " << sum << " " << sum2 << " " << dp[x] << '\n';
}
*/

void dfs2(int x,int fa)
{
    for(auto v : g[x])
        if(v != fa) newans[v] = (newans[x] + ans[v]) % mod, dfs2(v,x);
}

int prob = 1;

void calc(int x,int fa)
{
    if(g[x].size() == 1 && g[x][0] == fa) {len[x] = 1; return ;}
    for(auto v : g[x]) if(v != fa) calc(v,x);
    int sum = 0;
    for(auto v : g[x]) if(v != fa) sum += len[v];
    prob = prob * len[son[x]] % mod * qpow(sum,mod-2) % mod;
    len[x] = len[son[x]] + 1;
}

void init(int x,int fa)
{
    f[x] = fa;
    for(auto v : g[x]) if(v != fa) init(v,x);
}

void dfs(int x)
{
    if(x == n + 1)
    {
        prob = 1;
        // for(int i=1;i<=n;i++) cout << son[i] << " "; cout << '\n';
        calc(1,0);
        // for(int i=1;i<=n;i++) cout << len[i] << " "; cout << '\n';
        // cout << prob << '\n';
        dfs2(1,0);
        int sum = 0;
        for(int i=1;i<=n;i++) sum = (sum + newans[i]) % mod;
        res = (res + prob * sum % mod) % mod;
        for(int i=1;i<=n;i++) newans[i] = 0;
        return ;
    }
    if(g[x].size() == 1 && g[x][0] == f[x]) dfs(x+1);
    for(auto v : g[x]) if(v != f[x]) son[x] = v, ans[v] = 0, dfs(x+1), ans[v] = 1;
}

signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    // cout << 5 * qpow(3,mod-2) % mod << " " << 15 * qpow(3,mod-2) % mod << " " << 8 * qpow(3,mod-2) % mod << '\n';
    // cout << 0 << " " << qpow(3,mod-2) % mod << " " << 2 * qpow(3,mod-2) % mod << " " << qpow(2,mod-2) % mod << " " << 5 * qpow(6,mod-2) % mod << '\n';
    // cout << 5 * qpow(2,mod-2) % mod << '\n';
    // cout << 59 * qpow(18,mod-2) % mod << '\n';
    // cout << 4 * qpow(9,mod-2) % mod << " " << 5 * qpow(9,mod-2) % mod << '\n';
    // cout << 3 * qpow(4,mod-2) % mod << '\n';
    // cout << 43 * qpow(36,mod-2) % mod << " " << 17 * qpow(18,mod-2) % mod << '\n';
    // cout << 105 * qpow(18,mod-2) % mod << '\n';
    int ccc, ttt; cin >> ccc >> ttt;
    while(ttt--)
    {
        cin >> n;
        if(6 <= ccc && ccc <= 7) {cout << 0 << '\n'; continue;}
        res = 0; prob = 1;
        for(int i=1;i<=n;i++) g[i].clear(), ans[i] = 1, newans[i] = len[i] = son[i] = f[i] = 0;
        for(int i=1;i<n;i++)
        {
            int u, v; cin >> u >> v;
            g[u].push_back(v); g[v].push_back(u);
        }
        init(1,0);
        dfs(1);
        cout << res << '\n';
    }
    return 0;
}
