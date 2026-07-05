#include <bits/stdc++.h>
#if __linux__
#define ge getchar_unlocked
#define pu putchar_unlocked
#else
#define ge getchar
#define pu putchar
#endif
using namespace std;
char ch;
template <typename T>
inline void read(T &x){
    x=0;bool sgn=0;
    while ('0'>ch||ch>'9') ch=ge(), sgn |= ch=='-';
    while ('0'<=ch&&ch<='9') x=x*10+ch-'0', ch=ge();
    if (sgn) x=-x;
}
template <typename T>
inline void write(T x){
    if (x<0) pu('-'), x=-x;
    static int sta[110], top=0;
    do sta[top++]=x%10, x/=10; while (x);
    while (top) pu(sta[--top]+'0');
}
typedef long long ll;
#define fileio(i) freopen(i".in", "r", stdin), freopen(i".out", "w", stdout)
const int N = 5004;
const ll mod = 998244353;
int n, head[N], cnt, u, v, son[N], sz[N];
ll inv[N<<1], p[N], f[N][N], g[N<<1], pre[N], suf[N][N], ans[N];
struct edge{int to, nxt;}e[N<<1];
inline void addedge(int u, int v){
    e[++cnt] = {v, head[u]};
    head[u] = cnt;
}
inline ll qpow(ll x, ll k){
    ll res = 1;
    for (;k;k>>=1, x=x*x%mod) if (k&1) res=res*x%mod;
    return res;
}
namespace poly{
    const int N = 16390;
    int k, rev[N];
    ll p[N], q[N];
    inline void fft(ll *a, bool f){
        for (int i=0;i<k;++i) if (i<rev[i]) swap(a[i], a[rev[i]]);
        for (int len=2;len<=k;len<<=1){
            ll tmp = qpow(3, (mod-1)/len);
            if (!f) tmp = qpow(tmp, mod-2);
            int mid = len>>1;
            for (int l=0;l<k;l+=len){
                ll w = 1;
                for (int i=l;i<l+mid;++i){
                    ll x = w*a[i+mid]%mod;
                    a[i+mid] = a[i]-x, a[i+mid] += a[i+mid]<0?mod:0;
                    a[i] = a[i]+x, a[i] -= a[i]>mod?mod:0;
                    w = w*tmp%mod;
                }
            }
        }
    }
    inline void times(ll *a, ll *b, int n, int m, ll *res, int len){
        int lgn = __lg(n+m-1)+1;
        k = 1<<lgn;
        for (int i=0;i<k;++i) rev[i] = rev[i>>1]>>1|((i&1)<<lgn-1);
        for (int i=0;i<n;++i) p[i] = a[i];
        for (int i=n;i<k;++i) p[i] = 0;
        for (int i=0;i<m;++i) q[i] = b[i];
        for (int i=m;i<k;++i) q[i] = 0;
        fft(p, 1), fft(q, 1);
        for (int i=0;i<k;++i) p[i] = p[i]*q[i]%mod;
        fft(p, 0);
        ll inv = qpow(k, mod-2);
        for (int i=0;i<len;++i) res[i] = p[i]*inv%mod;
    }
}
void dfs(int x, int fa){
    int tot = 0;
    sz[x] = 1;
    for (int i=head[x];i;i=e[i].nxt){
        if (e[i].to!=fa){
            dfs(e[i].to, x);
            ++tot;
            sz[x] += sz[e[i].to];
        }
    }
    if (tot==0){
        f[x][1] = sz[x] = 1;
        return;
    }
    tot = 0;
    for (int i=head[x];i;i=e[i].nxt)
        if (e[i].to!=fa)
            son[++tot] = e[i].to;
    for (int i=1;i<=n;++i) pre[i] = suf[tot+1][i] = 0;
    pre[0] = suf[tot+1][0] = 1;
    for (int i=tot;i>=1;--i)
        poly::times(suf[i+1], f[son[i]], sz[x]+1, sz[x]+1, suf[i], sz[x]+1);
    for (int i=1;i<=tot;++i){
        poly::times(pre, suf[i+1], sz[x]+1, sz[x]+1, g, sz[x]+1);
        // for (int j=0;j<=sz[x];++j){
        //     g[j] = 0;
        //     for (int k=0;k<=j;++k){
        //         g[j] = (g[j]+pre[i-1][k]*suf[i+1][j-k])%mod;
        //     }
        // }
        // if (x==3) for (int j=0;j<=n;++j) printf("j=%d g[j]=%lld\n", j, g[j]);
        for (int i=0, j=sz[x];i<j;++i, --j) swap(g[i], g[j]);
        poly::times(inv, g, 2*sz[x], sz[x]+1, g, 2*sz[x]);
        for (int j=1;j<=sz[x];++j){
            ll tmp = f[son[i]][j-1]*(j-1)%mod*g[sz[x]+j-1]%mod;
            // for (int k=0;k<=sz[x];++k){
            //     sum = (sum + g[k]*inv[j-1+k])%mod; 
            // }
            f[x][j] += tmp, f[x][j] -= f[x][j]>mod?mod:0;
            p[son[i]] += tmp, p[son[i]] -= p[son[i]]>mod?mod:0;
        }
        poly::times(pre, f[son[i]], sz[x]+1, sz[x]+1, pre, sz[x]+1);
    }
    // for (int i=1;i<=sz[x];++i) printf("x=%d i=%d f[x][i]=%lld\n", x, i, f[x][i]);
}
void dfs2(int x, int fa){
    for (int i=head[x];i;i=e[i].nxt)
        if (e[i].to!=fa){
            ans[e[i].to] = (ans[x]+1-p[e[i].to]+mod)%mod;
            dfs2(e[i].to, x);
        }
}
void solve(){
    read(n);
    for (int i=1;i<=n;++i) head[i] = p[i] = 0;
    cnt = 0;
    for (int i=1;i<n;++i){
        read(u), read(v);
        addedge(u, v), addedge(v, u);
    }
    // fprintf(stderr, "OK\n");
    for (int i=1;i<=n;++i) for (int j=1;j<=n;++j) f[i][j] = 0;
    dfs(1, 0);
    dfs2(1, 0);
    // for (int i=1;i<=n;++i) printf("i=%d p[i]=%lld ans[i]=%lld\n", i, p[i], ans[i]);
    ll sum = 0;
    for (int i=2;i<=n;++i) sum = (sum + ans[i])%mod;
    write(sum), pu(10);
}
int main(){
    fileio("recollector");
    inv[1] = 1;
    for (int i=2;i<=10000;++i) inv[i] = mod-mod/i*inv[mod%i]%mod;
    int tid, t;
    read(tid), read(t);
    while (t--) solve();
    return 0;
}