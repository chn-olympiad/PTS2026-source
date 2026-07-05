#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <bitset>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <random>
#define ll long long
#define o1 first
#define o2 second
#define omp make_pair
#define opb push_back
#define opc pop_back()
#define y1 Special_Week
#define y2 Silence_Suzuka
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

const ll P = 998244353;
ll fac[MAX_N], inv[MAX_N], invn[MAX_N];

ll fp(ll x, ll k)
{
    ll ans = 1;
    for( ; k; k >>= 1, x = x * x % P)
        if(k & 1)
            ans = ans * x % P;
    return ans;
}

void frac(int n, ll* f, int m, ll* g, int& k, ll* h) // f / g = h
{
    /*if(n == 5 && m == 3)
        printf("E1\n");*/
    static ll ftmp[MAX_N];
    while(!g[m])
        m--;
    ll invm = fp(g[m], P - 2);
    /*if(n == 5 && m == 3)
        printf("E2\n");*/
    k = n - m;
    for(int i = 0; i <= k; i++)
        h[i] = 0;
    for(int i = 0; i <= n; i++)
        ftmp[i] = f[i];
    /*if(n == 5 && m == 3)
        printf("E3\n");*/
    for(int i = n; i >= m; i--)
    {
        /*if(n == 5 && m == 3)
            printf("E4 %d\n", i);*/
        ll v = ftmp[i] * invm % P;
        for(int j = 0; j <= m; j++)
            ftmp[i - m + j] = (ftmp[i - m + j] + (P - v) * g[j]) % P;
        h[i - m] = v;
    }
}

void prod(int n, ll* f, int m, ll* g, int& k, ll* h) // f * g = h
{
    k = n + m;
    for(int i = 0; i <= k; i++)
        h[i] = 0;
    for(int i = 0; i <= n; i++)
        for(int j = 0; j <= m; j++)
            h[i + j] = (h[i + j] + f[i] * g[j]) % P;
}

int n;
vector<int> G[MAX_N];
int f[MAX_N], h[MAX_N], sz[MAX_N];

void dfs1(int x, int fath)
{
    f[x] = fath, sz[x] = 1, h[x] = 0;
    for(auto p: G[x])
        if(p != fath)
        {
            dfs1(p, x);
            sz[x] += sz[p];
            h[x] = max(h[x], h[p]);
        }
    h[x]++;
}

ll dp[MAX_N][MAX_N];
ll dp1[MAX_N], tmp[MAX_N];
ll ans[MAX_N];

void dfs2(int x)
{
    //printf("X %d\n", x);
    int scnt = 0;
    for(auto p: G[x])
        if(p != f[x])
            dfs2(p), scnt++;
    if(!scnt)
    {
        dp[x][0] = 0, dp[x][1] = 1;
        return;
    }
    //printf("A %d\n", x);
    int len = 0;
    dp1[0] = 1;
    for(auto p: G[x])
        if(p != f[x])
        {
            for(int i = 0; i <= len; i++)
                tmp[i] = dp1[i], dp1[i] = 0;
            int lstlen = len;
            prod(lstlen, tmp, h[p], dp[p], len, dp1);
        }
    //printf("B %d\n", x);
    for(int i = 0; i <= h[x]; i++)
        dp[x][i] = 0;
    for(auto p: G[x])
        if(p != f[x])
        {
            int nlen = 0;
            frac(len, dp1, h[p], dp[p], nlen, tmp);
            for(int i = 1; i <= h[p]; i++)
                for(int j = 0; j <= nlen; j++)
                {
                    ll v = i * invn[i + j] % P * dp[p][i] % P * tmp[j] % P;
                    dp[x][i + 1] = (dp[x][i + 1] + v) % P;
                    ans[p] = (ans[p] + v) % P;
                }
        }
    //printf("C %d\n", x);
}

void oM()
{
    n = read();
    for(int i = 1; i < n; i++)
    {
        int u = read();
        int v = read();
        G[u].opb(v), G[v].opb(u);
    }
    dfs1(1, 0);
    dfs2(1);
    ll res = 0;
    for(int i = 2; i <= n; i++)
        res = (res + (P + 1 - ans[i]) * sz[i]) % P;
    printf("%lld\n", res);
}

void oC()
{
    for(int i = 1; i <= n; i++)
        for(int j = 0; j <= h[i] + 1; j++)
            dp[i][j] = 0;
    for(int i = 0; i <= n + 1; i++)
        f[i] = h[i] = sz[i] = ans[i] = 0, G[i].clear();
}

void oE()
{
    int n = MAX_N - 2;
    fac[0] = inv[0] = 1;
    for(int i = 1; i <= n; i++)
        fac[i] = fac[i - 1] * i % P;
    inv[n] = fp(fac[n], P - 2);
    for(int i = n - 1; i; i--)
        inv[i] = inv[i + 1] * (i + 1) % P;
    for(int i = 1; i <= n; i++)
        invn[i] = inv[i] * fac[i - 1] % P;
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    oE();
    read();
    int T = read();
    while(T--)
        oM(), oC();
    return 0;
}
