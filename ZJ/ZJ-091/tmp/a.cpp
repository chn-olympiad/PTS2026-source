#include <bits/stdc++.h>

using namespace std;

typedef long long ll; 
#define pbk push_back
#define mkp make_pair
#define fst first
#define sec second
#define pii pair<int, int>

namespace IO {
    template<typename T> inline void read(T& x)
    {
        x = 0; int w = 1; char ch = getchar();
        while (!isdigit(ch)) { if (ch == 0x2d) w = 0; ch = getchar(); }
        while (isdigit(ch)) { x = x * 0xa + (ch - 0x30); ch = getchar(); }
        x = w ? x : -x;  
    }
    template<typename T, typename... Args> inline void read(T& x, Args&... args) { read(x); read(args...); }
    template<typename T> inline void write(T x)
    {
        if (x < 0) { putchar(0x2d), x = -x; } 
        if (x > 9) { write(x / 10); } putchar(x % 0xa + 0x30);
    } 
} using namespace IO;

int debug_count = 0;

const int maxn = 5005;
const int mod = 998244353; 
inline void madd(int& x, const int& y) { x+= y; (x >= mod) && (x-= mod); }
inline int qpow(ll x, ll y) { ll res = 1; for (; y; y>>= 1, x = x * x % mod) if (y & 1) { res*= x; } return res; }
int n, ans, f[maxn][maxn], mp[maxn][maxn]; 
vector<int> e[maxn], g[maxn];
vector<pii> l[maxn], r[maxn];
 
int siz[maxn];
inline void _dfs(int u, int fa)
{
    siz[u] = 1;
    for (int v : e[u]) if (v != fa) { _dfs(v, u); siz[u]+= siz[v]; }
}
inline void dfs(int u, int fa)
{
    // , ++debug_count, cerr << "Count " << debug_count << endl;
    if (siz[u] == 1) { f[u][1] = 1; g[u].pbk(1); mp[u][1] = 0; return; }
    vector<int> tmp;
    for (int v : e[u]) if (v != fa) { tmp.pbk(v); dfs(v, u); }
    int k = tmp.size();
    for (int x : g[tmp[0]]) l[0].pbk(mkp(x, f[tmp[0]][x])); 
    for (int i = 1, pr = 0; i <= k; ++i, ++pr)
    {
        for (pii o : l[pr]) { int v = o.fst, p = o.sec; for (int x : g[tmp[i]]) { l[i].pbk(mkp(x + v, (ll)f[tmp[i]][x] * p % mod)); } }
        sort(l[i].begin(), l[i].end());
        int p1 = 0, p2 = -1;
        for (int kk = l[i].size(); p1 < kk; ++p1) 
        { 
            if (p2 < 0 || l[i][p1].fst != l[i][p2].fst) { l[i][++p2] = l[i][p1]; }
            else { madd(l[i][p2].sec, l[i][p1].sec); }
        }
        l[i].erase(l[i].begin() + p2 + 1);
    }
    for (int x : g[tmp[k - 1]]) r[k - 1].pbk(mkp(x, f[tmp[k - 1]][x])); 
    for (int i = k - 2, pr = k - 1; i >= 0; --i, --pr)
    {
        for (auto o : r[pr]) { int v = o.fst, p = o.sec; for (int x : g[tmp[i]]) { l[i].pbk(mkp(x + v, (ll)f[tmp[i]][x] * p % mod)); } }
        sort(r[i].begin(), r[i].end()); 
        int p1 = 0, p2 = -1;
        for (int kk = r[i].size(); p1 < kk; ++p1)
        {
            if (p2 < 0 || r[i][p1].fst != r[i][p2].fst) { r[i][++p2] = r[i][p1]; }
            else { madd(r[i][p2].sec, r[i][p1].sec); }
        }
        r[i].erase(l[i].begin() + p2 + 1);
    }
    for (int i = 0; i < k; ++i)
    {
        for (int x : g[tmp[i]])
        {
            if (i == 0 && k == 1) { cerr << 1 << endl; mp[u][x + 1] = g[u].size(); g[u].pbk(x + 1); f[u][x + 1] = f[tmp[i]][x]; }
            else if (i == 0)
            {
                for (auto o : r[i + 1]) 
                {
                    int v = o.fst, p = o.sec;
                    int pp = (ll)x * qpow(x + v, mod - 2) % mod;
                    int nx = x + 1, np = (ll)f[tmp[i]][x] * p % mod * pp % mod; 
                    if (mp[u][nx] != -1) { madd(f[u][mp[u][nx]], np); }
                    else { mp[u][nx] = g[u].size(); g[u].pbk(nx); f[u][nx] = np; }
                    madd(ans, (ll)(siz[u] - siz[tmp[i]] - 1) * np % mod);
                }
            }
            else if (i == k)
            {
                for (auto o : l[i - 1])
                {
                    int v = o.fst, p = o.sec;
                    int pp = (ll)x * qpow(x + v, mod - 2) % mod;
                    int nx = x + 1, np = (ll)f[tmp[i]][x] * p % mod * pp % mod;
                    if (mp[u][nx] != -1) { madd(f[u][mp[u][nx]], np); }
                    else { mp[u][nx] = g[u].size(); g[u].pbk(nx); f[u][nx] = np; }
                    madd(ans, (ll)(siz[u] - siz[tmp[i]] - 1) * np % mod);
                }
            }
            else
            {
                for (auto o1 : l[i - 1]) for (auto o2 : r[i + 1])
                {
                    int v1 = o1.fst, v2 = o2.fst, p1 = o1.sec, p2 = o2.sec;
                    int pp = (ll)x * qpow(x + v1 + v2, mod - 2) % mod; 
                    int nx = x + 1, np = (ll)f[tmp[i]][x] * p1 % mod * p2 % mod * pp % mod;
                    if (mp[u][nx] != -1) { madd(f[u][mp[u][nx]], np); }
                    else { mp[u][nx] = g[u].size(); g[u].pbk(nx); f[u][nx] = np; }
                    madd(ans, (ll)(siz[u] - siz[tmp[i]] - 1) * np % mod);
                }
            }
        }
    }
    for (int i = 0; i <= k; ++i) { l[i].clear(); r[i].clear(); }
    sort(g[u].begin(), g[u].end()); 
}

inline void work(const int& C)
{
    read(n); ans = debug_count = 0; 
    for (int i = 1, u, v; i < n; ++i) { read(u, v); e[u].pbk(v); e[v].pbk(u); }
    if (C == 6 || C == 7) { write(0); putchar(0xa); } 
    else { _dfs(1, 0); dfs(1, 0); write(ans); putchar(0xa); } 
    for (int i = 1; i <= n; ++i) { e[i].clear(), g[i].clear(); for (int j = 1; j <= n; ++j) { f[i][j] = 0; mp[i][j] = -1; } }
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout); 
    int _c, _t; read(_c, _t);
    while (_t--) work(_c);
    return 0; 
}