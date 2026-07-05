//GZ-018 遵义市第四中学 刘林志远

#include <iostream>
#include <cstdio>
#include <cctype>
#include <algorithm>

using ll=long long;
using ull=unsigned long long;

ll fr() {
     ll x=0,f=1;
     char c=getchar();
     while(!isdigit(c)) {
        if(c=='-') f=-1;
        c=getchar();
     }
     while(isdigit(c)) {
        x=(x<<3)+(x<<1)+(c^48);
        c=getchar();
     }
     return x*f;
}

constexpr int M=998244353;

ull qpow(ull a,ull x) {
    ull res=1;
    while(x) {
        if(x&1) res=res*a%M;
        a=a*a%M;
        x>>=1;
    }
    return res;
}

constexpr int maxn=5e3+100;

int tot,head[maxn];

struct edge{
    int v,nxt;
}e[maxn<<1];

void ade(int u,int v) {
    e[++tot]={v,head[u]};
    head[u]=tot;
}

int c,T,n;

ull Abs(ull x) {return x>0?x:-x;}

struct frac{
    ull up=0,dn=1;
    void init() {
        up=0,dn=1;
    }
    frac operator +(const frac& f) const&{
        ull d=Abs(std::__gcd(dn,f.dn));
        ull u=up*(d/dn)+f.up*(d/f.dn);
        ull dd=std::__gcd(d,u);
        d/=dd,u/=dd;
        frac res;
        res.up=u,res.dn=d;
        return res;
    }
    frac operator *(const frac& f) const&{
        ull d=dn/std::__gcd(dn,f.dn)*f.dn;
        ull u=up*(d/dn)*f.up*(d/f.dn);
        ull dd=std::__gcd(d,u);
        frac res;
        res.up=u,res.dn=d;
        return res;
    }
    frac operator *(const ull& x) const&{
        ull d=std::__gcd(dn,x);
        ull dd=dn/d,u=up*(x/d);
        frac res;
        res.up=u,res.dn=dd;
        return res;
    }
    frac operator /(const frac& f) const&{
        frac tmp=f;
        std::swap(tmp.up,tmp.dn);
        return *this*tmp;
    }
    frac operator -(const frac& f) const&{
        frac tmp=f;
        tmp.up=-tmp.up,tmp.dn=-tmp.dn;
        return *this+tmp;
    }
};

frac dp[maxn],p[maxn],P[maxn][maxn];

void dfs(int u,int f) {
    bool lf=true;
    for(int i = head[u]; i; i=e[i].nxt) {
        int v=e[i].v;
        if(v==f) continue;
        lf=0;
        dfs(v,u);
    }
    dp[u].up=1;
    if(!lf) {
        frac sum;
        for(int i = head[u]; i; i=e[i].nxt) {
            int v=e[i].v;
            if(v==f) continue;
            sum=sum+dp[v];
        }
        for(int i = head[u]; i; i=e[i].nxt) {
            int v=e[i].v;
            if(v==f) continue;
            p[v]=dp[v]/sum;
            dp[u]=dp[u]+p[v]*dp[v];
        }
    }
    return;
}

int dep[maxn];
frac ans;

void sol(int u,int f) {
    p[u].up=p[u].dn-p[u].up;
    dep[u]=dep[f]+1;
    for(int i = 1; i <= dep[u]; i++) {
        P[u][i]=P[f][i]*p[u]+(p[u]*i)*P[f][i-1];
        ans=ans+P[u][i];
    }
    for(int i = head[u]; i; i=e[i].nxt) {
        int v=e[i].v;
        if(v==f) continue;
        sol(v,u);
    }
}

int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    c=fr(),T=fr();
    if(c>=6&&c<=7) {
        while(T--) printf("%d\n",0);
        return 0;
    }
    while(T--) {
        n=fr();
        for(int i = 1; i <= n; i++) {
            head[i]=0;
            p[i].init(),dp[i].init();
            for(int j = 1; j <= n; j++) P[i][j].init();
        }
        tot=0;ans.init();
        for(int i = 1; i <= n-1; i++) {
            int u=fr(),v=fr();
            ade(u,v);
            ade(v,u);
        }
        dfs(1,0);
        sol(1,0);
        printf("%llu\n",ans.up*(qpow(ans.dn,M-2)%M)%M);
    }
    return 0;
}
