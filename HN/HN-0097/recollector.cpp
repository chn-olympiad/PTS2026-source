#include <bits/stdc++.h>
#define PII std::pair<int,int>
#define fro(i,a,b) for (int i = (a); i <= (b); i++)
#define all(v) v.begin (),v.end ()
using namespace std;
inline void chkmin (int& x , int y) { (x > y) && (x = y); }
inline void chkmax (int& x , int y) { (x < y) && (x = y); }
namespace IO
{
    char buf[1 << 22] , *p1 = buf , *p2 = buf;
    #define getc ((p1 == p2 && ((p2 = (p1 = buf) + fread (buf , 1 , 1 << 21 , stdin)) , p1 == p2)) ? EOF : *p1++)
    inline int read ()
    {
        int f = 1 , s = 0; char c = getc ;
        while (!isdigit (c)) { if (c == '-') f = -f; c = getc ; }
        while (isdigit (c)) { s = s * 10 + c - '0'; c = getc ; }
        return f * s;
    }
};
using IO :: read;
const int N = 5005 , Mod = 998244353;

inline int qpow (int x , int n , int res = 1)
{
    for (; n ; x = 1ll * x * x % Mod , n >>= 1)
        if (n & 1) res = 1ll * res * x % Mod;
    return res;
}

int cid , T ;
int n , cnt = 0 ;
int g[N][N] , ans[N] , maxd[N];
int sum[N] , lst[N] , inv[N];
std :: vector <int> e[N];

inline void dfs (int u , int f)
{
    if (e[u].size () == 1 && u != 1)
        return g[u][1] = 1 , maxd[u] = 1 , void ();
    for (auto v : e[u])
    {
        if (v == f) continue;
        dfs (v , u);
        chkmax (maxd[u] , maxd[v]);
    }
    maxd[u]++;
    // std :: sort (all (e[u]) , [] (int x , int y) { return maxd[x] < maxd[y]; });
    for (auto v : e[u])
    {
        if (v == f) continue;
        int now = 0;
        sum[0] = 1;
        for (auto t : e[u])
        {
            if (t == v || t == f) continue;
            fro (i , 0 , now) lst[i] = sum[i] , sum[i] = 0;
            fro (len , 1 , maxd[t]) for (int i = now + len; i >= len; i--)
                sum[i] = (sum[i] + 1ll * lst[i - len] * g[t][len]) % Mod;
            now += maxd[t];
        }
        for (int i = 1; i <= maxd[v]; i++)
        {
            fro (len , i , now + i)
            {
                int x = 1ll * sum[len - i] * g[v][i] % Mod;
                int y = 1ll * inv[len] * i % Mod;
                g[u][i + 1] = (g[u][i + 1] + 1ll * x * y) % Mod;
                ans[v] = (ans[v] + 1ll * x * (1 - y)) % Mod;
            }
        }
        fro (i , 0 , now) sum[i] = 0;
    }
}
inline void getans (int u , int f)
{
    for (auto v : e[u])
    {
        if (v == f) continue;
        (ans[v] += ans[u]) %= Mod , getans (v , u);
    }
}

inline void FakeMain ()
{
    n = read ();
    fro (i , 0 , n) 
    {
        e[i].clear () , ans[i] = 0 , maxd[i] = 0;
        fro (j , 0 , n) g[i][j] = 0;
    }
    fro (i , 2 , n) 
    {
        int u = read () , v = read ();
        e[u].push_back (v) , e[v].push_back (u);
    }
    dfs (1 , 0);
    getans (1 , 0);
    // cerr << qpow (18 , Mod - 2) * 94ll % Mod << "\n";
    // fro (i , 1 , n) cerr << (g[i] % Mod + Mod) % Mod << " \n"[i == n];
    int res = 0;
    fro (i , 1 , n) res += ans[i] , res %= Mod;
    res = (res + Mod) % Mod;
    std :: cout << res << "\n";
    // cerr << cnt << "\n"; cnt = 0;
}

signed main ()
{
    freopen ("recollector.in" , "r" , stdin);
    freopen ("recollector.out" , "w" , stdout);
    int x = 5000;
    inv[0] = 1;
    fro (i , 1 , x) inv[i] = 1ll * inv[i - 1] * i % Mod;
    int tmp = qpow (inv[x] , Mod - 2);
    for (int i = x; i ; i--) inv[i] = 1ll * tmp * inv[i - 1] % Mod , tmp = 1ll * tmp * i % Mod;
    for (cid = read () , T = read (); T -- ; FakeMain ());
    return 0;
}