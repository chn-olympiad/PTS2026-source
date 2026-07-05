#include <bits/stdc++.h>
#define For(e,e1,e2) for(int e=(e1);e<=(e2);e++)
#define For_(e,e1,e2) for(int e=(e1);e<(e2);e++)
#define Rof(e,e1,e2) for(int e=(e2);e>=(e1);e--)
#define Rof_(e,e1,e2) for(int e=(e2);e>(e1);e--)
#define LL long long
#define ULL unsigned long long
#define DB double
#define cint const int
#define cLL const long long
#define exc(e) if(e) continue
#define stop(e) if(e) break
#define ret(e) if(e) return 
#define vct vector
#define pb push_back
#define sz(ev) ((int)ev.size())
#define all(ev) ev.begin(),ev.end()
#define ft first
#define sc second
#define x0 __xx00__
#define x1 __xx11__
#define y0 __yy00__
#define y1 __yy11__
using namespace std;

void get_max(int &w1,cint w2)
{
    if(w2>w1) w1=w2;
}
cLL mod=998244353ll;
LL md(LL w)
{
    w%=mod;
    if(w<0ll) w+=mod;
    return w;
}
LL pw(LL x,LL y)
{
    LL s=1ll;
    while(y)
    {
        if(y&1ll) (s*=x)%=mod;
        y>>=1;
        (x*=x)%=mod;
    }
    return s;
}
LL inv(LL w)
{
    return pw(w,mod-2ll);
}

void main_init()
{

}
cint N=5010;
int n;
vct <int> v[N];
LL d1[N],d2[N],iv[N];
int dep[N],siz[N];
LL f[N][N],g[N],g2[N],g_[N];
LL ans;
void dfs(int p,int fa)
{
    if(fa) v[p].erase(find(all(v[p]),fa));
    dep[p]=1,siz[p]=1;
    for(auto i:v[p])
    {
        dfs(i,p);
        siz[p]+=siz[i];
        get_max(dep[p],dep[i]+1);
    }
    int t=0; g[0]=1ll;
    for(auto p0:v[p])
    {
        int t2=t+dep[p0];
        memset(g2,0,(t2+1)<<3);
        For(i,0,t) For(j,1,dep[p0])
            (g2[i+j]+=g[i]*f[p0][j])%=mod;
        t=t2; memcpy(g,g2,(t+1)<<3);
    }
    // printf("p=%d\n",p);
    // printf("g: "); For(i,0,t) printf("%lld " ,g[i]); printf("\n");
    memset(f[p],0,(dep[p]+1)<<3);
    if(v[p].empty())
    {
        f[p][1]=1ll;
        // printf("f: 0 1\n");
        return ;
    }
    for(auto p0:v[p])
    {
        int t2=t-dep[p0];
        LL _inv=inv(f[p0][dep[p0]]);
        memcpy(g_,g,(t+1)<<3);
        // printf("> p0=%d\n",p0);
        Rof(i,0,t2)
        {
            g2[i]=g_[i+dep[p0]]*_inv%mod;
            For(j,1,dep[p0])
                if(((g_[i+j]-=g2[i]*f[p0][j])%=mod)<0ll)
                    g_[i+j]+=mod;
        }
        // printf("> g2: "); For(i,0,t2) printf("%lld ",g2[i]); printf("\n");
        LL sum=0ll;
        For(i,1,dep[p0])
        {
            LL sm=0ll;
            For(j,0,t2)
                (sm+=g2[j]*iv[i+j])%=mod;
            (sm*=(f[p0][i]*i%mod))%=mod;
            sum+=sm;
            f[p][i+1]+=sm;
        }
        (ans+=sum%mod*siz[p0])%=mod;
    }
    For(i,0,dep[p]) f[p][i]%=mod;
    // LL ck=0ll; For(i,0,dep[p]) ck+=f[p][i];
    // printf("f: "); For(i,0,dep[p]) printf("%lld ",f[p][i]); printf("\n");
    // printf("S=%lld\n",ck%mod);
}
void main_solve()
{
    scanf("%d",&n);
    d1[0]=1ll; For(i,1,n) d1[i]=d1[i-1]*i%mod;
    d2[n]=inv(d1[n]); Rof(i,1,n) d2[i-1]=d2[i]*i%mod;
    For(i,1,n) iv[i]=d2[i]*d1[i-1]%mod;
    // For(i,1,n) printf("%lld ",iv[i]); printf("\n");
    For(i,1,n) v[i].clear();
    For_(i,1,n)
    {
        int x,y; scanf("%d%d",&x,&y);
        v[x].pb(y),v[y].pb(x);
    }
    ans=0ll;
    dfs(1,0);
    ans=-ans; For(i,2,n) ans+=1ll*siz[i];
    ans=md(ans);
    printf("%lld\n",ans);
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    main_init();
    int _tid,_; scanf("%d%d",&_tid,&_); while(_--)
        main_solve();
    return 0;
}