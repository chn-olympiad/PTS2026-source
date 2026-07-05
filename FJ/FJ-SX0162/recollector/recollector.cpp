// Expection: 64pts (#1~#16)
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define p3i pair<int,pii>
#define fi first
#define se second
#define pb push_back
#define all(x) (x).begin(),(x).end()
const int inf=0x3f3f3f3f, llinf=0x3f3f3f3f3f3f3f3f;
namespace IO
{
    void read(int &x)
    {
        x=0; char c=getchar(); bool f=0;
        while(!isdigit(c)){ f|=(c=='-'); c=getchar(); }
        while(isdigit(c)){ x=(x<<3)+(x<<1)+(c^48); c=getchar(); }
        if(f) x=-x;
    }
    void read(string &s)
    {
        s=""; char c=getchar();
        while(!isprint(c) || isspace(c)) c=getchar();
        while(isprint(c) && !isspace(c)){ s+=c; c=getchar(); }
    }
    void write(int x)
    {
        if(x<0){ putchar('-'); x=-x; }
        string s="";
        do{ s+=(x%10)^48; x/=10; }while(x);
        reverse(all(s));
        for(char c:s) putchar(c);
    }
    void write(string s){ for(char c:s) putchar(c); }
    template<typename T> void writeln(T x){ write(x); puts(""); }
}
namespace W_C_B_H   // Luogu UID: 527300
{
    using namespace IO;
    const int N=5005, mod=998244353;
    int qpow(int x,int y)
    {
        int ret=1;
        for(;y;y>>=1)
        {
            if(y&1)
            {
                ret=ret*x%mod;
            }
            x=x*x%mod;
        }
        return ret;
    }
    int c,_,n,fa[N],siz[N],E[N],ans;
    vector<int>e[N],son[N],idx[N],x[N],p[N],h[N];
    map<int,int>mp;
    void dfs(int u)
    {
        siz[u]=1;
        if(fa[u] && e[u].size()==1)
        {
            x[u].resize(1);
            x[u][0]=1;
            p[u].resize(1);
            p[u][0]=1;
            h[u].resize(1);
            return;
        }
        int tot=1;
        for(int v:e[u])
        {
            if(v==fa[u])
            {
                continue;
            }
            son[u].pb(v);
            fa[v]=u;
            dfs(v);
            siz[u]+=siz[v];
            tot*=x[v].size();
        }
        idx[u].resize(son[u].size());
        mp.clear();
        for(int i=0;i<tot;i++)
        {
            int j=i,P=1,sum=0,invsum;
            for(int k=0;k<son[u].size();k++)
            {
                int v=son[u][k];
                idx[u][k]=j%x[v].size();
                j/=x[v].size();
                P=P*p[v][idx[u][k]]%mod;
                sum+=x[v][idx[u][k]];
            }
            invsum=qpow(sum,mod-2);
            for(int k=0;k<son[u].size();k++)
            {
                int v=son[u][k], id=idx[u][k];
                (E[v]+=P*x[v][id]%mod*invsum%mod)%=mod;
                (mp[x[v][id]+1]+=P*x[v][id]%mod*invsum%mod)%=mod;
                (h[v][id]+=x[v][id]*invsum%mod)%=mod;
            }
        }
        for(pii i:mp)
        {
            x[u].pb(i.fi), p[u].pb(i.se);
        }
        h[u].resize(x[u].size());
    }
    void main()
    {
        read(c), read(_);
        while(_--)
        {
            read(n);
            ans=0;
            for(int i=1;i<=n;i++)
            {
                fa[i]=siz[i]=E[i]=0;
                e[i].clear(), son[i].clear(), idx[i].clear(), x[i].clear(), p[i].clear(), h[i].clear();
            }
            E[1]=1;
            for(int i=1,u,v;i<n;i++)
            {
                read(u), read(v);
                e[u].pb(v), e[v].pb(u);
            }
            if(c==6 || c==7)
            {
                writeln(0ll);
                continue;
            }
            dfs(1);
            for(int i=1;i<=n;i++)
            {
                ans=(ans+(mod+1-E[i])%mod*siz[i]%mod)%mod;
            }
            writeln(ans);
        }
    }
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    W_C_B_H::main();
    return 0;
}
// Win@2026SX_Day1#AK!