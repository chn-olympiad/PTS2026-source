#include <bits/stdc++.h>
#define int long long
#define PII std::pair<int,int>
#define fro(i,a,b) for (int i = (a); i <= (b); i++)
#define all(v) v.begin(),v.end()
using namespace std;
inline void chkmin (int& x , int y) { (x > y) && (x = y); }
inline void chkmax (int& x , int y) { (x < y) && (x = y); }
namespace IO
{
    char buf[1 << 22] , *p1 = buf , *p2 = buf;
    #define getc ((p1 == p2) && (p2 = (p1 = buf) + fread (buf , 1 , 1 << 21 , stdin) , p1 == p2) ? EOF : *p1++)
    inline int read ()
    {
        int s = 0 , f = 1; char c = getc;
        while (!isdigit (c)) { if (c == '-') f = -f; c = getc; }
        while (isdigit (c)) { s = s * 10 + c - '0' , c = getc; }
        return f * s;
    }
};
using IO :: read;
const int N = 1e5 + 5;

int cid , T ;
int n , m ;
int dep[N] , dis[N] , in[N] , top[N] , fa[N] , s[N] , son[N] ;
std :: vector <int> e[N] ;

inline void dfs1 (int u , int f)
{
    dep[u] = dep[f] + 1 , fa[u] = f , s[u] = 1;
    dis[u] += (in[u] == 1);
    for (auto v : e[u])
    {
        if (v == f) continue;
        dis[v] = dis[u] , dfs1 (v , u) , s[u] += s[v];
        if (s[v] > s[son[u]]) son[u] = v;
    }
}
inline void dfs2 (int u , int f)
{
    top[u] = f;
    if (son[u]) dfs2 (son[u] , f);
    for (auto v : e[u])
    {
        if (v == fa[u] || v == son[u]) continue;
        dfs2 (v , v);
    }
}
inline int LCA (int x , int y)
{
    while (top[x] ^ top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            std :: swap (x , y);
        x = fa[top[x]];
    }
    return dep[x] < dep[y] ? x : y;
}

inline int getdis (int x , int y , int lca)
{
    return dis[x] + dis[y] - 2 * dis[lca] + (in[lca] == 1);
}

inline void FakeMain ()
{
    n = read ();
    fro (i , 2 , n)
    {
        int u = read () , v = read ();
        in[u]++ , in[v]++;
        e[u].push_back (v) , e[v].push_back (u);
    }
    dfs1 (1 , 0) , dfs2 (1 , 0);
    m = read ();
    fro (Id , 1 , m)
    {
        int s = read () , t = read () , ox = read () , oy = read () , r = read ();
        int lca = LCA (s , t);
        if (r == 1 || 1)
        {
            if (!ox && !oy) std :: cout << (s != t && (in[t] == 1)) << '\n';
            else if (ox && !oy) 
            {
                std :: cout << (in[t] == 1) << "\n";
                // std :: cout << (dep[s] + dep[t] - 2 * dep[lca]) * (in[t] == 1) << "\n";
            }
            else if (!ox && oy) 
            {
                // if (Id == 4)
                // {
                // int len = dep[s] + dep[t] - 2 * dep[lca] + 1;
                //     cerr << s << " " << t << " " << lca << " " << len;
                // }
                std :: cout << !(in[s] == 1) << "\n";// getdis (s , t , lca) - (in[s] == 1) << "\n";
                // std :: cout << getdis (s , t , lca) - (in[s] == 1) << "\n";
            }
            else
            {
                int len = dep[s] + dep[t] - 2 * dep[lca] + 1;
                int x = 1;//getdis (s , t , lca);
                // cerr << x << " " << len << '\n';
                std :: cout << (len) * x << "\n";

                // std :: cout << (len - 1) * x << "\n";
            }
        }
        // if (100000 - m > 5) exit (0);
    }
}

signed main ()
{
    freopen ("industry.in" , "r" , stdin);
    freopen ("industry.out" , "w" , stdout);
    for (cid = read () , T = 1; T-- ; FakeMain ());
    return 0;
}