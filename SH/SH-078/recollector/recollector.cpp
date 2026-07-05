// Please run faster
#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const int p = 998244353;
const int maxn = 5050, maxf = 8192;
ll fastpow(ll a, ll b)
{
    ll r = 1;
    while (b)
    {
        if (b & 1) r = r * a % p;
        a = a * a % p; b >>= 1;
    }
    return r;
}
int inv[maxf], NTT_L, unit[16][maxf], crev[maxf];
void init_unit(void)
{
    int i, j;
    for (i=1; i<14; i++)
    {
        ll w1 = fastpow(3, p>>i), wn = 1;
        for (j=0; j<(1<<i); j++) unit[i][j] = wn, wn = wn * w1 % p;
    }
    for (i=0; i<maxf; i++) crev[i] = fastpow(i, p-2);
}
void init_inv(int f)
{
    int i;
    for (i=1; i<f; i++)
    inv[i] = inv[i/2]/2 + ((i&1) ? f/2 : 0);
}
inline int madd(int x) { return x >= p ? x-p : x; }
inline int msub(int x, int y) { return x >= y ? x-y : x+p-y; }
void ntt(int *f, int n, bool rev)
{
    int i, j, k, l, g = __lg(n);
    for (i=0; i<n; i++)
    if (inv[i] > i) swap(f[i], f[inv[i]]);
    for (l=1; l<=g; l++)
    {
        i = 1<<l;
        for (j=0; j<n; j+=i)
        {
            for (k=j; k<j+i/2; k++)
            {
                ll x = f[k], y = f[k+i/2] * ((ll) unit[l][k-j]) % p;
                f[k] = madd(x+y); f[k+i/2] = msub(x, y);
            }
        }
    }
    if (rev)
    {
        ll rev = p-p/n;
        reverse(f+1, f+n);
        for (i=0; i<n; i++) f[i] = f[i] * rev % p;
    }
}
vector<int> G[maxn]; int siz[maxn];
void dfs1(int pre, int now)
{
    siz[now] = 1;
    for (int nxt : G[now])
    if (nxt != pre)
    {
        dfs1(now, nxt);
        siz[now] += siz[nxt];
    }
}
int gf[maxn][maxf], td[maxn][maxf], tmp[maxf];
struct ZLL
{
    int zc; int val;
    void mul(int x)
    {
        if (x) val = val * ((ll) x) % p;
        else zc++;
    }
    ll div(int v)
    {
        if ((zc - (v == 0 ? 1 : 0)) > 0) return 0;
        ll mul = (v == 0) ? 1 : fastpow(v, p-2);
        return val * mul % p;
    }
} zll[maxf];
ll ans;
void dfs2(int pre, int now)
{
    fill(gf[now], gf[now]+NTT_L, 0);
    if (pre > 0 && G[now].size() == 1)
    {
        gf[now][1] = 1;
        int i, g = __lg(NTT_L);
        for (i=0; i<NTT_L; i++) td[now][i] = unit[g][i];
    }
    else
    {
        vector<int> ss; int i, j;
        for (int nxt : G[now])
        if (nxt != pre)
        {
            dfs2(now, nxt);
            ss.push_back(nxt);
        }
        for (i=0; i<NTT_L; i++) zll[i] = {0, 1};
        for (int nxt : ss)
        for (i=0; i<NTT_L; i++) zll[i].mul(td[nxt][i]);
        for (int nxt : ss)
        {
            for (i=0; i<NTT_L; i++) tmp[i] = zll[i].div(td[nxt][i]);
            ntt(tmp, NTT_L, true);
            ll ch = 0;
            for (i=0; i<NTT_L; i++)
            if (gf[nxt][i] != 0)
            {
                ll cur = 0;
                for (j=0; j<NTT_L; j++) cur = (cur + tmp[j] * ((ll) crev[i+j]) % p * i) % p;
                cur = cur * gf[nxt][i] % p;
                ch += cur; gf[now][i+1] = madd(gf[now][i+1] + cur);
            }
            ch = (1 - ch % p + p) % p;
            ans += siz[nxt] * ch; ans %= p;
        }
        copy(gf[now], gf[now]+NTT_L, td[now]);
        ntt(td[now], NTT_L, false);
    }
}
int main(void)
{
    init_unit();
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, T; scanf("%d%d", &c, &T);
    while (T--)
    {
        int n, i; scanf("%d", &n);
        if (n == 1)
        {
            puts("0");
            continue;
        }
        NTT_L = 2 << __lg(n); init_inv(NTT_L);
        for (i=1; i<=n; i++) G[i].clear();
        for (i=1; i<n; i++)
        {
            int u, v; scanf("%d%d", &u, &v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs1(0, 1); ans = 0;
        dfs2(0, 1); printf("%lld\n", ans);
    }
}
