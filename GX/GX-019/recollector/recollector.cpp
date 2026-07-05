#include<cstdio>
using namespace std;

const int nn=5003;
const int n2=nn<<1;
const long long mod=998244353;

void Make(int,int);
int frst[nn],nxt[n2],go[n2],tot;

long long my_pow(long long,long long);
long long NY[n2];

long long minn(long long,long long);
long long maxx(long long,long long);

int n;

void dfs1(int,int);
int fa[nn],len[nn];
int b1[nn],*b2[nn];

void dfs2(int);
long long f[nn][nn];
int s1[nn],s2[nn];
long long g1[nn][nn],g2[nn][nn],g3[nn][nn];
long long p[nn];

long long dfs3(int,long long);

void work();
void Clear();

int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    for(int i=0;i<n2;i++) NY[i]=my_pow(i,mod-2);

    int qc,qt;
    scanf("%d%d",&qc,&qt);
    while(qt--) work();

    return 0;
}
void work()
{
    scanf("%d",&n);
    for(int i=1,x,y;i<n;i++)
    {
        scanf("%d%d",&x,&y);
        Make(x,y);
        Make(y,x);
    }

    dfs1(1,0);

    dfs2(1);
//    for(int i=1;i<=n;i++){printf("f[%d][]=",i);for(int j=1;j<=len[i];j++)printf("%lld ",f[i][j]);puts("");}//
//    printf("p[]=");for(int i=1;i<=n;i++)printf("%lld ",p[i]);puts("");//

    long long ans=dfs3(1,0);

    printf("%lld\n",ans);

    return Clear();
}
void Clear()
{
    for(int i=1;i<=n;i++) for(int j=1;j<=len[i];j++) f[i][j]=0;
    for(int i=1;i<=n;i++) frst[i]=0,fa[i]=0,len[i]=0,b1[i]=0,p[i]=0;
    for(int i=1;i<=n;i++) delete b2[i];
    tot=0,n=0;
    return;
}

void dfs1(int u,int father)
{
    fa[u]=father;
    for(int i=frst[u],v;i;i=nxt[i])
    {
        v=go[i];
        if(v==father) continue;
        dfs1(v,u);
        b1[u]++,len[u]=maxx(len[u],len[v]);
    }
    len[u]++;

    b2[u]=new int[b1[u]+1];b2[u][0]=0,b1[u]=0;
    for(int i=frst[u],v;i;i=nxt[i])
    {
        v=go[i];
        if(v==father) continue;
        b2[u][++b1[u]]=v;
    }

    return;
}
void dfs2(int u)
{
    if(!b1[u])
    {
        f[u][1]=1;
        return;
    }

    for(int i=1;i<=b1[u];i++) dfs2(b2[u][i]);

    g1[0][0]=1;
    for(int i=1,v;i<=b1[u];i++)
    {
        v=b2[u][i];
        s1[i]=s1[i-1]+len[v];
        for(int j=1;j<=s1[i];j++) for(int k=minn(len[v],j);k;k--)
            g1[i][j]=(g1[i][j]+g1[i-1][j-k]*f[v][k])%mod;
    }
    g2[b1[u]+1][0]=1;
    for(int i=b1[u],v;i;i--)
    {
        v=b2[u][i];
        s2[i]=s2[i+1]+len[v];
        for(int j=1;j<=s2[i];j++) for(int k=minn(len[v],j);k;k--)
            g2[i][j]=(g2[i][j]+g2[i+1][j-k]*f[v][k])%mod;
    }
    for(int i=1;i<=b1[u];i++)
    {
        for(int k1=0;k1<=s1[i-1];k1++) for(int k2=0;k2<=s2[i+1];k2++)
            g3[i][k1+k2]=(g3[i][k1+k2]+g1[i-1][k1]*g2[i+1][k2])%mod;
    }

    for(int i=1,v;i<=b1[u];i++)
    {
        v=b2[u][i];
        long long jie;
        for(int j=1;j<=len[v];j++)
        {
            for(int k=s1[i-1]+s2[i+1];k>=0;k--)
            {
                jie=f[v][j]*g3[i][k]%mod*(j*NY[j+k]%mod)%mod;
                p[v]+=jie,f[u][j+1]+=jie;
            }
        }
        p[v]%=mod;
    }

    for(int i=2;i<=len[u];i++) f[u][i]%=mod;

    for(int i=1;i<=b1[u];i++) for(int k=s1[i-1]+s2[i+1];k>=0;k--) g3[i][k]=0;
    for(int i=1;i<=b1[u];i++)
    {
        while(s1[i]) g1[i][s1[i]--]=0;
        while(s2[i]) g2[i][s2[i]--]=0;
    }
    g1[0][0]=0,g2[b1[u]+1][0]=0;

    return;
}
long long dfs3(int u,long long op)
{
    long long res=op;
    for(int i=1,v;i<=b1[u];i++)
    {
        v=b2[u][i];
        res+=dfs3(v,op+(1-p[v]));
    }
    res%=mod;
    if(res<0) res+=mod;
    return res;
}

void Make(int x,int y)
{
    nxt[++tot]=frst[x];frst[x]=tot;go[tot]=y;
    return;
}
long long my_pow(long long a,long long b)
{
    if(a>mod) a%=mod;
    long long res=1;
    while(b)
    {
        if(b&1) res=res*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return res;
}
long long minn(long long x,long long y)
{
    return (x<y?x:y);
}
long long maxx(long long x,long long y)
{
    return (x>y?x:y);
}
