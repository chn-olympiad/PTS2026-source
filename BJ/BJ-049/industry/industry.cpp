#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <set>
#include <map>
#include <stack>
#include <queue>
#include <vector>
#include <bitset>
#include <cstdlib>
#include <ctime>
#include <random>
#define ll long long
#define o1 first
#define o2 second
#define omp make_pair
#define opb push_back
#define opc pop_back()
#define y1 Tokai_Teio
#define y2 Mejiro_McQueen
#define inf 3423423423423423422ll
#define MAX_N 5222

using namespace std;

ll read()
{
    ll x = 0;
    char c = 0;
    bool v = 0;
    do
    {
        c = getchar();
        if(c == '-')
            v = 1;
    } while(c < '0' || c > '9');
    do
    {
        x = (x << 3) + (x << 1) + (c - '0');
        c = getchar();
    } while(c >= '0' && c <= '9');
    return v ? -x : x;
}

char gtc()
{
    char c = 0;
    while(c <= ' ' && c != EOF)
        c = getchar();
    return c;
}

int cid;
int n, m, q;
vector<int> G[MAX_N];
int sz[MAX_N], f[MAX_N], l[MAX_N], r[MAX_N], clk;
int rnk[MAX_N], rnkf[MAX_N];

struct nodex
{
    int x;
    int sta; // 0: normal, 1: flipped, 2: all
    int sz;
};

bool operator < (nodex a, nodex b) { return a.sz < b.sz; }

nodex tmp[MAX_N * 2];
nodex apr[MAX_N * 2];

void dfs1(int x, int fath)
{
    l[x] = ++clk;
    sz[x] = 1, f[x] = fath;
    for(auto p: G[x])
        if(p != fath)
            dfs1(p, x), sz[x] += sz[p];
    r[x] = clk;
}

int ca[MAX_N], cb[MAX_N];

void dfs2(int x, int fath, bool t, int* c)
{
    if(t)
    {
        if(f[x] == fath)
            c[rnk[x]]++;
        else
            c[rnkf[fath]]++;
    }
    for(auto p: G[x])
        if(p != fath)
            dfs2(p, x, 1, c);
}

int cmp(nodex a, nodex b)
{
    for(int i = 1; i <= m; i++)
        ca[i] = cb[i] = 0;
    if(a.sta == 1)
        dfs2(f[a.x], a.x, 0, ca);
    else if(!a.sta)
        dfs2(a.x, f[a.x], 0, ca);
    else
        dfs2(a.x, 0, 0, ca);
    if(b.sta == 1)
        dfs2(f[b.x], b.x, 0, cb);
    else if(!b.sta)
        dfs2(b.x, f[b.x], 0, cb);
    else
        dfs2(b.x, 0, 0, cb);
    for(int i = m; i; i--)
    {
        if(ca[i] < cb[i])
            return -1;
        if(ca[i] > cb[i])
            return 1;
    }
    return 0;
}

int getnr(int x, int t)
{
    if(l[t] > r[x] || r[t] < l[x])
        return f[x];
    if(l[t] <= l[x] && r[x] <= r[t])
        return f[x];
    for(auto p: G[x])
        if(p != f[x] && l[p] <= l[t] && r[t] <= r[p])
            return p;
    return 0;
}

int dfs3(int x, int fath, bool t, int prk)
{
    int rk = 0;
    if(fath == f[x])
        rk = rnk[x];
    else
        rk = rnkf[fath];
    int ans = 0;
    if(t && rk > prk)
        ans++;
    for(auto p: G[x])
        if(p != fath)
            ans += dfs3(p, x, 1, prk);
    return ans;
}

void oM()
{
    cid = read();
    n = read();
    for(int i = 1; i < n; i++)
    {
        int u = read();
        int v = read();
        G[u].opb(v), G[v].opb(u);
    }
    dfs1(1, 0);
    for(int i = 1; i <= n; i++)
        tmp[i] = (nodex){i, 0, sz[i]};
    for(int i = 2; i <= n; i++)
        tmp[i + n - 1] = (nodex){i, 1, sz[1] - sz[i]};
    sort(tmp + 1, tmp + 2 * n);
    /*for(int i = 1; i < 2 * n; i++)
        printf("%d %d\n", (int)tmp[i].x, (int)tmp[i].sta);*/
    m = 0;
    for(int o = 1; o <= 2 * n - 1; o++)
    {
        int l = 1, r = o;
        while(l < r)
        {
            int mid = (l + r) / 2;
            if(cmp(apr[mid], tmp[o]) == 1)
                r = mid;
            else
                l = mid + 1;
        }
        for(int i = o; i > l; i--)
            apr[i] = apr[i - 1];
        apr[l] = tmp[o];
        // apr[l] > tmp[o]
        int rkl = 0, rk = 0;
        if(l > 1)
        {
            if(apr[l - 1].sta)
                rkl = rnkf[apr[l - 1].x];
            else
                rkl = rnk[apr[l - 1].x];
        }
        if(l > 1 && !cmp(apr[l - 1], tmp[o]))
            rk = rkl;
        else
        {
            m++;
            for(int i = l + 1; i <= o; i++)
                if(apr[i].sta)
                    rnkf[apr[i].x]++;
                else
                    rnk[apr[i].x]++;
            rk = rkl + 1;
        }
        if(apr[l].sta)
            rnkf[apr[l].x] = rk;
        else
            rnk[apr[l].x] = rk;
    }
    /*for(int i = 1; i <= n; i++)
        printf("%d ", rnk[i]);
    printf("\n");
    for(int i = 1; i <= n; i++)
        printf("%d ", rnkf[i]);
    printf("\n");*/
    q = read();
    for(int o = 1; o <= q; o++)
    {
        int t = read();
        int x = read();
        read();
        read();
        int r = read();
        if(t == x)
        {
            printf("%d\n", (int)(1 <= r));
            continue;
        }
        int p = getnr(x, t);
        int rk = 0;
        if(p == f[x])
            rk = rnk[x];
        else
            rk = rnkf[p];
        int res = dfs3(t, 0, 0, rk) + 2;
        //printf(" %d %d %d\n", p, rk, dfs3(t, 0, rk));
        printf("%d\n", (int)(res <= r));
    }
}

void oC()
{
    ;
}

void oE()
{
    ;
}

int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    oE();
    int T = 1;
    while(T--)
        oM(), oC();
    return 0;
}
