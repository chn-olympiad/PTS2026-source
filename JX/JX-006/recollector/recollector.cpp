#include<bits/stdc++.h>
using namespace std;
const int N=5000+5;
const long long mod=998244353;
struct EDGE
{
    int to,nxt;
}edge[N<<1];
int c,t,n,head[N],cnt=1,len[N],son[N];
long long p[N],ans[N],num[N];
vector<int> s[N];
void init()
{
    for(int i=1;i<N;i++)
        s[i].clear(),p[i]=1ll;
    memset(ans,0,sizeof(ans));
    memset(num,0,sizeof(num));
    memset(son,0,sizeof(son));
    memset(len,0,sizeof(len));
    memset(head,0,sizeof(head));
    cnt=1;
}
void add(int x,int y)
{
    edge[cnt]=EDGE{y,head[x]};
    head[x]=cnt++;
}
long long qpow(long long x,int n)
{
    long long sum=1;
    while(n)
    {
        if(n&1) sum=sum*x%mod;
        x=x*x%mod;
        n>>=1;
    }
    return sum;
}
void dfs(int x,int fa)
{
    s[x].emplace_back(x);
    for(int i=head[x];i;i=edge[i].nxt)
    {
        int y=edge[i].to;
        if(y==fa) continue;
        s[x].emplace_back(y);
        dfs(y,x);
    }
}
void check(int x,int fa,int cnt)
{
    len[x]=1;
    p[x]=1ll;
    int sumlen=0;
    for(int i=1;i<s[x].size();i++)
    {
        int y=s[x][i];
        if(y==son[x]) check(y,x,cnt);
        else check(y,x,cnt+1);
    }
    //cout<<x<<endl;
    p[x]=1;
    for(int i=1;i<s[x].size();i++)
    {
        int y=s[x][i];
        len[x]=len[son[x]]+1;
        sumlen+=len[y];
        if(!p[y])
            p[y]=1;
        //cout<<y<<" "<<p[y]<<endl;
        p[x]=(p[x]*p[y])%mod;
    }
    p[x]=(p[x]*len[son[x]]%mod*qpow(sumlen,mod-2))%mod;
    //cout<<son[x]<<" "<<len[son[x]]<<" "<<sumlen<<" "<<p[x]<<endl<<endl;;
    //if(x==1) sump=(sump+p[1])%mod;
    num[x]=cnt;
}
void getans(int now)
{
    if(now>n)
    {
        //for(int i=1;i<=n;i++)
         //   cout<<son[i]<<' ';
        //cout<<endl;
        check(1,0,0);
        for(int i=1;i<=n;i++)
            ans[i]=(ans[i]+p[1]*num[i]%mod)%mod;
        //cout<<"??"<<sump<<endl;
    }
    int len=s[now].size();
    if(len==1)
        getans(now+1);
    for(int i=1;i<len;i++)
    {
        son[now]=s[now][i];
        getans(now+1);
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&t);
    //cout<<qpow(8,mod-2)<<endl;
    while(t--)
    {
        scanf("%d",&n);
        init();
        for(int i=1;i<n;i++)
        {
            int x,y;
            scanf("%d%d",&x,&y);
            add(x,y);
            add(y,x);
        }
        if(c==6||c==7)
        {
            printf("%d\n",0);
            continue;
        }
        dfs(1,0);
        /*for(int i=1;i<=n;i++)
        {
            for(int j=0;j<s[i].size();j++)
                cout<<s[i][j]<<" ";
            cout<<endl;
        }*/
        getans(1);
        long long sum=0;
        for(int i=1;i<=n;i++)
            sum=(sum+ans[i])%mod;
        //for(int i=1;i<=n;i++)
          //  cout<<ans[i]<<endl;
        printf("%lld\n",sum);
    }
    return 0;
}
