#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long LL;
const int N=5e3+10;
const int mod=998244353;

struct bian
{
    int data;
    int nex;
}e[N<<1];
int head[N],cnt;
int deep[N],temp[N],ans[N],len[N];
int f[N<<2][N],g[N][N],h[N],a[N][N];

void read()
{
    return ;
}

template <typename T,typename ...Args>
void read(T &x,Args &...args)
{
    x=0;
    char ch=getchar();
    while(ch<'0'||ch>'9') ch=getchar();
    while(ch>='0'&&ch<='9')
    {
        x=x*10+ch-'0';
        ch=getchar();
    }
    read(args...);
}

void add(int x,int y)
{
    e[++cnt].data=y;  e[cnt].nex=head[x];  head[x]=cnt;
}

int quick(int x)
{
    int b=mod-2,ans=1;
    while(b)
    {
        if(b&1) ans=1ll*ans*x%mod;
        x=1ll*x*x%mod;
        b=b>>1;
    }
    return ans;
}

void cal(int sum,int x,int y)
{
    for(int i=0;i<=sum;i++) temp[i]=f[x][i],f[x][i]=0;
    for(int i=0;i<=deep[y];i++)
        for(int j=0;j<=sum;j++)
        {
            f[x][i+j]+=1ll*temp[j]*g[y][i]%mod;
            if(f[x][i+j]>=mod) f[x][i+j]-=mod;
        }
}

void call(int sum,int x)
{
    for(int i=0;i<=sum;i++) temp[i]=ans[i],ans[i]=0;
    for(int i=0;i<=sum;i++)
    {
        for(int j=0;j<=sum-i;j++)
        {
            ans[i+j]+=1ll*temp[i]*f[x][j]%mod;
            if(ans[i+j]>=mod) ans[i+j]-=mod;
        }
    }
}

void update(int sum,int x,int y,int l,int r,int pos)
{
    cal(sum,x,y);
    if(l==r) return ;
    int mid=(l+r)>>1;
    if(pos<=mid) update(sum,x<<1,y,l,mid,pos);
    else update(sum,x<<1|1,y,mid+1,r,pos);
}

void query(int sum,int x,int y,int l,int r,int pos)
{
    if(l==r) return ;
    int mid=(l+r)>>1;
    if(pos<=mid) call(sum,x<<1|1),query(sum,x<<1,y,l,mid,pos);
    else call(sum,x<<1),query(sum,x<<1|1,y,mid+1,r,pos);
}

void clear(int sum,int x,int l,int r)
{
    for(int i=1;i<=sum;i++) f[x][i]=0;
    f[x][0]=1;
    if(l==r) return ;
    int mid=(l+r)>>1;
    clear(sum,x<<1,l,mid);
    clear(sum,x<<1|1,mid+1,r);
}

void dfs(int x,int before)
{
    int sum=0,num=0,maxn,tmp,summ=0;  deep[x]=1;
    bool flag=true;
    for(int i=head[x];i;i=e[i].nex)
    {
        if(e[i].data==before) continue;
        dfs(e[i].data,x);
        deep[x]=max(deep[x],deep[e[i].data]);
        num++;  sum+=deep[e[i].data];
        flag=false;
    }
    maxn=num;
    if(maxn) clear(sum,1,1,maxn);
    sum=num=0;
    for(int i=head[x];i;i=e[i].nex)
    {
        if(e[i].data==before) continue;
        num++;
        update(sum,1,e[i].data,1,maxn,num);
        sum+=deep[e[i].data];
    }
    num=0;
    for(int i=head[x];i;i=e[i].nex)
    {
        if(e[i].data==before) continue;
        for(int j=1;j<=sum;j++) ans[j]=0;
        ans[0]=1;  num++;  summ=0;
        query(sum,1,e[i].data,1,maxn,num);
        for(int j=0;j<=sum;j++)
        {
            if(!ans[j]) continue;
            for(int k=0;k<=deep[e[i].data];k++)
            {
                tmp=1ll*quick(j+k)*k%mod*ans[j]%mod*g[e[i].data][k]%mod;
                g[x][k+1]+=tmp;  summ+=tmp;

                if(g[x][k+1]>=mod) g[x][k+1]-=mod;
                if(summ>=mod) summ-=mod;
            }
        }
        h[e[i].data]=summ;
    }
    deep[x]++;
    if(flag) g[x][1]=1;
}

void dfs2(int x,int before)
{
    len[x]=len[before]+1;
    for(int i=0;i<len[before];i++)
    {
        a[x][i]+=1ll*a[before][i]*h[x]%mod;
        a[x][i+1]+=1ll*a[before][i]*(1-h[x])%mod;

        if(a[x][i]>=mod) a[x][i]-=mod;
        if(a[x][i+1]>=mod) a[x][i+1]-=mod;
        if(a[x][i+1]<0) a[x][i+1]+=mod;
    }
    for(int i=head[x];i;i=e[i].nex)
    {
        if(e[i].data==before) continue;
        dfs2(e[i].data,x);
    }
}

void solve()
{
    int n,x,y,sum=0;
    read(n);
    for(int i=1;i<=n;i++)
    {
        for(int j=0;j<=n;j++) g[i][j]=a[i][j]=0;
        h[i]=0;
    }
    for(int i=1;i<=n;i++) head[i]=0;
    cnt=0;
    for(int i=1;i<n;i++)
    {
        read(x,y);
        add(x,y);  add(y,x);
    }
    a[1][0]=1;
    dfs(1,0);
    dfs2(1,0);
    for(int i=2;i<=n;i++)
        for(int j=1;j<len[i];j++)
        {
            sum+=1ll*a[i][j]*j%mod;
            if(sum>=mod) sum-=mod;
        }
    printf("%d\n",sum);
}

int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int abc,t;
    read(abc,t);
    while(t)
    {
        solve();
        t--;
    }
    return 0;
}
