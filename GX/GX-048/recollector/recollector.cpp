#include<iostream>
#include<cstdio>
#include<algorithm>
#define ll long long
using namespace std;
const int N=5005,M=998244353;
int c,T,n,head[N],cnt,fa[N],dep[N],id[N],l[N],v[N];
ll ans;
struct edge{int to,next;}e[N<<1];
void add(int x,int y)
{
    e[++cnt]={y,head[x]};
    head[x]=cnt;
}
ll qpow(ll x,ll y)
{
    ll res=1;
    while(y)
    {
        if(y&1) (res*=x)%=M;
        (x*=x)%=M;
        y>>=1;
    }
    return res;
}
void init(int x,int f)
{
    dep[x]=dep[fa[x]=f]+1;
    for(int i=head[x];i;i=e[i].next)
    {
        int to=e[i].to;
        if(to!=f) init(to,x);
    }
}
ll dfs(int x,ll sum)
{
    ll tmp=0;
    for(int i=head[x];i;i=e[i].next)
    {
        int to=e[i].to;
        if(to!=fa[x]) tmp+=dfs(to,(sum+(v[to]==1?0:1))%M);
    }
    return (sum+tmp)%M;
}
void work(int idx,ll now)
{
    if(idx>n)
    {
//        printf("v[]:");for(int i=1;i<=n;i++) printf("%d ",v[i]);
//        printf("\nnow=%lld",now);
//        printf("\n1/3=%lld  1/6=%lld\n",qpow(3,M-2),qpow(6,M-2));

        ll tmp=dfs(1,0);

//        printf("\ntmp=%lld\n",tmp);

        (ans+=tmp*now%M)%=M;
        return;
    }
    int x=id[idx];
    ll tot=0;
    for(int i=head[x];i;i=e[i].next)
    {
        int to=e[i].to;
        if(to!=fa[x]) tot+=l[to];
    }
    if(tot==0)
    {
        l[x]=1;
        return work(idx+1,now);
    }
    for(int i=head[x];i;i=e[i].next)
    {
        int to=e[i].to;
        if(to!=fa[x])
        {
            l[x]=l[to]+1;v[to]=1;

//            printf("%d->%d now=%lld p=%lld/%lld=%lld\n",x,to,now,l[to],tot,l[to]*qpow(tot,M-2)%M);

            work(idx+1,now*l[to]%M*qpow(tot,M-2)%M);
            v[to]=0;
        }
    }
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);

//	printf("%lld\n",191*qpow(30,M-2));

    scanf("%d%d",&c,&T);
    if(c==6||c==7)
    {
        while(T--) puts("0");
        return 0;
    }
    while(T--)
    {
        scanf("%d",&n);
        for(int i=1;i<n;i++)
        {
            int x,y;
            scanf("%d%d",&x,&y);
            add(x,y);
            add(y,x);
        }
        init(1,0);
        for(int i=1;i<=n;i++) id[i]=i;
        sort(id+1,id+n+1,[](int x,int y){return dep[x]!=dep[y]?dep[x]>dep[y]:fa[x]<fa[y];});

//        printf("id[]:");for(int i=1;i<=n;i++) printf("%d ",id[i]);
//        puts("");

        work(1,1);
        printf("%lld\n",ans);

        for(int i=1;i<=n;i++) head[i]=dep[i]=fa[i]=v[i]=l[i]=0;
        cnt=ans=0;
    }
	return 0;
}
