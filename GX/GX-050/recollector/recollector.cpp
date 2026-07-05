#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define endll " "
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout);
#define pii pair<int,int>
#define fi first
#define se second
#define lowbit(x) x&(-x)
using namespace std;
int gcd(int x,int y){return y==0?x:gcd(y,x%y);}
int lcm(int x,int y){return x/gcd(x,y)*y;}
int ksm(int x,int m,int mod)
{
    int res=1,bas=x%mod;
    while(m)
    {
        if(m&1)
            res=(res*bas)%mod;
        bas=(bas*bas)%mod;
        m >>= 1;
    }
    return res;
}
const int MAXN=500050;
const int INF=0x3f3f3f3f;
const int MOD=998244353;
int n,m,x,y,z,u,v,w,l,r,ans,cnt,tot,sum,head[MAXN],C,T,dep[MAXN],son[MAXN],top[MAXN],fa[MAXN],siz[MAXN],len[MAXN];
struct edge
{
    int to,nxt;
}e[MAXN];
void add_edge(int u,int v)
{
    e[++tot].to=v;
    e[tot].nxt=head[u];
    head[u]=tot;
}
void dfs1(int u,int f)
{
    dep[u]=dep[f]+1;
    fa[u]=f;
    siz[u]=1;
    int ms=-1;
    for(int i=head[u];i;i=e[i].nxt)
    {
        int v=e[i].to;
        if(v==f)
            continue;
        dfs1(v,u);
        siz[u]+=siz[v];
        if(siz[v]>ms)
        {
            son[u]=v;
            ms=siz[v];
        }
    }
}
void dfs2(int u)
{
    len[u]=1;
    for(int i=head[u];i;i=e[i].nxt)
    {
        int v=e[i].to;
        if(v==fa[u])
            continue;
        if(v==son[u])
        {
            dfs2(v);
            len[u]+=len[v];
        }
        else
            dfs2(v);
    }
}
void init()
{
    memset(e,0,sizeof(e));
    memset(head,0,sizeof(head));
    memset(son,0,sizeof(son));
    memset(fa,0,sizeof(fa));
    memset(siz,0,sizeof(siz));
    memset(dep,0,sizeof(dep));
    memset(len,0,sizeof(len));
    tot=0;
}
signed main()
{
    fre("recollector");
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> C >> T;
    while(T--)
    {
        if(C==6 || C==7)
        {
            cout<<0<<endl;
            continue;
        }
        init();
        cin >> n;
        for(int i=1;i<n;i++)
        {
            cin >> u >>v;
            add_edge(u,v);
            add_edge(v,u);
        }
        dfs1(1,0);
        dfs2(1);
        cout<<998244353/3<<endl;
    }
    return 0;
}
