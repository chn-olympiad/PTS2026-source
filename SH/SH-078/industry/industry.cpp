#include<bits/stdc++.h>
using namespace std;
using ll = unsigned long long;
int n;
const int maxn = 108432;
vector<int> G[maxn];
#define Args (int s, int t, int ox, int oy, int r)
#define AArg (s, t, ox, oy, r)
int art;
void init_a(void)
{
    int i;
    for (i=1; i<=n; i++)
    if (G[i].size() != 1) art = i;
}
void getach(vector<int> &dst, int s, int t)
{
    if (s == t) dst.push_back(s);
    else
    {
        dst.push_back(s);
        if (s != art && t != art) dst.push_back(art);
        dst.push_back(t);
    }
}
ll solve_a Args
{
    vector<int> src, dst;
    if (ox == 0) getach(src, s, s);
    else getach(src, s, t);
    if (oy == 0) getach(dst, t, t);
    else getach(dst, s, t);
    int ans = 0;
    for (int a : src)
    for (int b : dst)
    {
        int rnk;
        if (a == art) rnk = (b == art ? 1 : 2);
        else rnk = (b == art ? 2 : (a == b ? 1 : 3));
        if (rnk <= r) ans++;
    }
    return ans;
}
int fa[maxn], dep[maxn], st[__lg(maxn)+1][maxn], dfn[maxn], dfc, dss[maxn];
void dfs_b(int pre, int now)
{
    dss[++dfc] = now; dfn[now] = dfc;
    fa[now] = pre; dep[now] = dep[pre] + 1;
    for (int nxt : G[now])
    if (nxt != pre) dfs_b(now, nxt);
}
int getsfa(int x, int y) { return dep[x] > dep[y] ? y : x; }
void init_b(void)
{
    dfs_b(0, 1); int i, j, l = __lg(n);
    for (i=1; i<=n; i++) st[0][i] = fa[dss[i]];
    for (i=1; i<=l; i++)
    for (j=1; j+(1<<i)-1<=n; j++)
    st[i][j] = getsfa(st[i-1][j], st[i-1][j+(1<<i-1)]);
}
int lca(int u, int v)
{
    if (u == v) return u;
    u = dfn[u]; v = dfn[v];
    if (u > v) swap(u, v);
    int l = __lg(v-u++);
    return getsfa(st[l][u], st[l][v-(1<<l)+1]);
}
ll solve_b Args
{
    if (ox == 0 && oy == 0) return s == t ? 1 : 0;
    if (ox == 0 || oy == 0) return 1;
    int stl = lca(s, t);
    int len = dep[s] + dep[t] - dep[stl]*2 + 1;
    return len;
}
ll frompair(int f, int s) { return (((ll) f) << 32) + s; }
unordered_map<ll, int> rnks, deps; int call;
vector<pair<int, int>> vps[maxn];
struct unsorted
{
    int pre, now;
    vector<int> val;
    vector<ll> hsh;
};
vector<unsorted> uns;
bool operator<(unsorted &a, unsorted &b)
{
    int mx = min(a.val.size(), b.val.size());
    int l=-1, i;
    for (i=(1<<17); i>0; i>>=1)
    {
        if (l + i >= mx) continue;
        if (a.hsh[l+i] == b.hsh[l+i]) l += i;
    }
    l++;
    if (l == mx) return a.val.size() < b.val.size();
    else return a.val[l] < b.val[l];
}
bool operator==(unsorted &a, unsorted &b)
{
    if (a.val.size() != b.val.size()) return false;
    if (a.val.size() == 0) return true;
    int s = a.val.size() - 1; return a.hsh[s] == b.hsh[s];
}
void build_dfs(int pre, int now, vector<int> &dst)
{
    dst.push_back(rnks[frompair(pre, now)]);
    for (int nxt : G[now])
    if (nxt != pre) build_dfs(now, nxt, dst);
}
void build(int pre, int now)
{
    vector<int> val;
    for (int nxt : G[now])
    if (nxt != pre) val.push_back(rnks[frompair(now, nxt)]);
    sort(val.rbegin(), val.rend());
    ll ch = 0; const ll P = 1e9+7, Q = 998244353;
    int i; vector<ll> hsh; hsh.reserve(val.size());
    for (i=0; i<val.size(); i++) hsh.push_back(ch = ch * P ^ val[i] * Q);
    uns.push_back({pre, now, val, hsh});
}
int dfs_d(int pre, int now)
{
    ll fp = frompair(pre, now);
    auto f = deps.find(fp);
    if (f != deps.end()) return f->second;
    int md = 0;
    for (int nxt : G[now])
    if (nxt != pre) md = max(md, dfs_d(now, nxt));
    vps[++md].push_back({pre, now});
    deps[fp] = md;
    return md;
}
void stree(void)
{
    int i;
    for (i=1; i<=n; i++) dfs_d(0, i);
    for (i=1; i<=n; i++)
    {
        for (auto p : vps[i]) build(p.first, p.second);
        sort(uns.begin(), uns.end()); int i;
        for (i=0; i<uns.size(); i++)
        {
            ll fp = frompair(uns[i].pre, uns[i].now);
            if (i > 0 && uns[i] == uns[i-1]) rnks[fp] = call;
            else rnks[fp] = ++call;
        }
        uns.clear();
    }
}
void dfs_qd(int pre, int now)
{
    fa[now] = pre;
    for (int nxt : G[now])
    if (nxt != pre) dfs_qd(now, nxt);
}
void init_d(void)
{ stree(); }
struct info { int now, rnk; };
bool operator<(info &a, info &b)
{ return a.rnk > b.rnk; }
int crnk[maxn];
ll solve_c Args
{
    if (s == t) return 1;
    int mr = 0; bool ht = false;
    for (int nxt : G[s])
    {
        mr = max(mr, rnks[frompair(s, nxt)]);
        if (nxt == t) ht = true;
    }
    if (ht) return rnks[frompair(s, t)] == mr;
    else return 0;
}
ll solve_d Args
{
    dfs_qd(0, s);
    vector<info> uns; int i;
    for (i=1; i<=n; i++) uns.push_back({i, rnks[frompair(fa[i], i)]});
    sort(uns.begin(), uns.end());
    for (i=0; i<n; i++)
    if (i > 0 && uns[i].rnk == uns[i-1].rnk) crnk[uns[i].now] = crnk[uns[i-1].now];
    else crnk[uns[i].now] = i+1;
    return crnk[t] <= r ? 1 : 0;
}
int main(void)
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c; scanf("%d%d", &c, &n);
    int i, m;
    for (i=1; i<n; i++)
    {
        int u, v; scanf("%d%d", &u, &v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    if (c == 1) init_a();
    else if (c == 2) init_b();
    else init_d();
    scanf("%d", &m);
    while (m--)
    {
        int s, t, ox, oy, r; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        ll ans;
        if (c == 1) ans = solve_a AArg;
        else if (c == 2) ans = solve_b AArg;
        else if (c == 3 || c == 4) ans = solve_c AArg;
        else if (c <= 8) ans = solve_d AArg;
        printf("%llu\n", ans);
    }
}
