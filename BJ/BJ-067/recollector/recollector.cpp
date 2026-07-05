#include<bits/stdc++.h>
#define ll long long
#define pow power
#define ull unsigned long long
using namespace std;
template<typename T>void read(T &x)
{
    x=0;char ch=getchar();
    int f=1;
    for(;!isdigit(ch);ch=getchar()) if(ch=='-') f=-1;
    for(;isdigit(ch);ch=getchar()) x=(x<<3)+(x<<1)+ch-'0';
    x*=f;
}
template<typename T>void write(T x)
{
    if(x<0)
    {
        putchar('-');
        x=-x;
    }
    if(x>9) write(x/10);
    putchar(x%10+'0');
}
template<typename T>void writeln(T x){write(x);putchar('\n');}
template<typename T>void writesp(T x){write(x);putchar(' ');}
const int N=5005,mod=998244353,M=2e5+5;
int pls(int x,int y){return x+y>=mod?x+y-mod:x+y;}
int mns(int x,int y){return x-y<0?x-y+mod:x-y;}
int mul(int x,int y){return 1ull*x*y%mod;}
int pow(int x,int k)
{
    int res=1;
    while(k)
    {
        if(k&1) res=mul(res,x);
        x=mul(x,x);
        k>>=1;
    }
    return res;
}
int fac[M],invfac[M];
int inv[M];
struct node
{
    int v,nxt;
} edge[N<<1];
int head[N],cnt;
void add(int x,int y)
{
    edge[++cnt]={y,head[x]};
    head[x]=cnt;
}
int dp[N][N];
int f[N],g[N];
int h[N];
int mxdep[N];
int sum[N];
int n;
void dfs(int x,int fa)
{
    int du=0;mxdep[x]=0;
    for(int i=head[x];i!=-1;i=edge[i].nxt)
    {
        int v=edge[i].v;
        if(v==fa) continue;
        dfs(v,x);
        mxdep[x]=max(mxdep[x],mxdep[v]);
        du++;
    }
    mxdep[x]++;
    if(!du)
    {
        dp[x][1]=1;
        mxdep[x]=1;
        return ;
    }
    int siz=0;
    f[0]=1;
    for(int i=head[x];i!=-1;i=edge[i].nxt)
    {
        int v=edge[i].v;
        if(v==fa) continue;
        for(int p=0;p<=siz;p++)
            for(int q=0;q<=mxdep[v];q++)
                g[p+q]=pls(g[p+q],mul(f[p],dp[v][q]));
        // cout<<x<<"tox";for(int q=0;q<=mxdep[v];q++) cout<<dp[v][q]<<" ";cout<<endl;
        siz+=mxdep[v];
        for(int p=0;p<=siz;p++) f[p]=g[p],g[p]=0;
    }
    // for(int q=0;q<=siz;q++) cout<<f[q]<<" ";cout<<endl;
    for(int i=head[x];i!=-1;i=edge[i].nxt)
    {
        int v=edge[i].v;
        if(v==fa) continue;
        for(int p=0;p<=siz;p++) h[p]=f[p],g[p]=0;
        // cout<<"before______"<<endl;
        // for(int p=0;p<=siz-mxdep[v];p++) cout<<g[p]<<" ";cout<<endl;
        // for(int p=0;p<=mxdep[v];p++) cout<<dp[v][p]<<" ";cout<<endl;
        // for(int p=0;p<=siz;p++) cout<<f[p]<<" ";cout<<endl;
        // for(int p=0;p<=siz;p++) cout<<h[p]<<" ";cout<<endl;
        for(int p=siz;p>=mxdep[v];p--)
        {
            int cur=mul(h[p],pow(dp[v][mxdep[v]],mod-2));
            g[p-mxdep[v]]=cur;
            // cout<<"div"<<p<<" "<<cur<<" "<<h[p-mxdep[v]+mxdep[v]]<<" "<<dp[v][mxdep[v]]<<" "<<cur<<endl;
            for(int q=mxdep[v];q>=0;q--) h[p+q-mxdep[v]]=mns(h[p+q-mxdep[v]],mul(dp[v][q],cur));
            // cout<<"result";for(int p=0;p<=siz;p++) cout<<h[p]<<" ";cout<<endl;
        }
        // cout<<"after______"<<endl;
        // for(int p=0;p<=siz-mxdep[v];p++) cout<<g[p]<<" ";cout<<endl;
        // for(int p=0;p<=mxdep[v];p++) cout<<dp[v][p]<<" ";cout<<endl;
        // for(int p=0;p<=siz;p++) cout<<f[p]<<" ";cout<<endl;
        // for(int p=0;p<=siz;p++) cout<<h[p]<<" ";cout<<endl;
        sum[v]=0;
        for(int p=0;p<=siz-mxdep[v];p++)
            for(int q=1;q<=mxdep[v];q++)
            {
                int val=mul(q,mul(g[p],mul(dp[v][q],inv[p+q])));
                // cout<<"trans"<<x<<" "<<p<<" "<<q<<" "<<val<<" "<<g[p]<<" "<<dp[v][q]<<endl;
                dp[x][q+1]=pls(dp[x][q+1],val);
                // cout<<"sum"<<v<<" "<<val<<endl;
                sum[v]=pls(sum[v],val);
            }
        // cout<<"***"<<v<<" "<<sum[v]<<endl;
    }
    for(int p=0;p<=siz;p++) g[p]=0;
    // for(int i=0;i<=mxdep[x];i++) cout<<x<<" "<<i<<" "<<dp[x][i]<<endl;
}
void getans(int x,int fa)
{
    for(int i=head[x];i!=-1;i=edge[i].nxt)
    {
        int v=edge[i].v;
        if(v==fa) continue;
        sum[v]=pls(sum[v],sum[x]);
        getans(v,x);
    }
}
void solve()
{
    read(n);
    for(int i=1;i<=n;i++) head[i]=-1;cnt=0;
    for(int i=1;i<=n;i++)
        for(int j=0;j<=n;j++)
            dp[i][j]=0; 
    for(int i=1;i<n;i++)
    {
        int u,v;
        read(u);read(v);
        add(u,v);
        add(v,u);
    }
    dfs(1,-1);
    // for(int i=1;i<=n;i++) cout<<"ans"<<i<<" "<<sum[i]<<endl;
    for(int i=2;i<=n;i++) sum[i]=mns(1,sum[i]);
    // for(int i=1;i<=n;i++) cout<<"ans"<<i<<" "<<sum[i]<<endl;
    getans(1,-1);
    // for(int i=1;i<=n;i++) cout<<"ans"<<i<<" "<<sum[i]<<endl;
    int ans=0;
    for(int i=1;i<=n;i++) ans=pls(ans,sum[i]);
    writeln(ans);
    // exit(0);
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    fac[0]=1;
    for(int i=1;i<=M-5;i++) fac[i]=mul(i,fac[i-1]);
    invfac[M-5]=pow(fac[M-5],mod-2);
    for(int i=M-5;i>=1;i--) invfac[i-1]=mul(invfac[i],i);
    for(int i=1;i<=M-5;i++) inv[i]=mul(invfac[i],fac[i-1]);
    int cid;
    read(cid);
    int T;
    read(T);
    while(T--) solve();
    // cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
    return 0;
}