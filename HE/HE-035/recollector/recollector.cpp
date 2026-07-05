#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int h[5010],to[100010],nxt[100010],tot;
long long len[5010];
long long hea[5010];
vector <int> son[5010];
bool is[5010];
int qcnt[5010];
long long sum=0;
long long gl;
//int fa[5010];
int n;
long long ksm(long long a,int b)
{
    long long res=1;
    while(b)
    {
        if(b&1)
        {
            res=(res*a)%mod;
        }
        a=(a*a)%mod;
        b>>=1;
    }
    return res;
}
long long inv(int x)
{
    return ksm(x,mod-2)%mod;
}
void add(int x,int y)
{
    tot++;
    to[tot]=y;
    nxt[tot]=h[x];
    h[x]=tot;
}
void jjss(int x,int fa)
{
    len[x]=1;
    int lens=0;
    for(int i=h[x];i;i=nxt[i])
    {
        int y=to[i];
        if(y==fa)
        {
            continue;
        }
        jjss(y,x);
        if(is[y]==1)
        {
            len[x]+=len[y];
        }
        lens+=len[y];
    }
    if(lens==0)
    {
        hea[x]=1;
        return ;
    }
    long long invs=inv(lens);
    for(int i=h[x];i;i=nxt[i])
    {
        int y=to[i];
        if(y==fa)
        {
            continue;
        }
        if(is[y]==1)
        {
            hea[y]=len[y]*invs%mod;
        }
    }
}
void jsans(int x,int fa)
{
    sum=(sum+qcnt[x]*gl%mod)%mod;
    for(int i=h[x];i;i=nxt[i])
    {
        int y=to[i];
        if(y==fa)
        {
            continue;
        }
        qcnt[y]=qcnt[x];
        if(is[y]==0)
        {
            qcnt[y]++;
        }
        jsans(y,x);
    }
}
void check()
{
   jjss(1,0);
   gl=1;
   for(int i=1;i<=n;i++)
   {
       if(is[i]==1)
       {
           gl=(gl*hea[i])%mod;
       }
   }
   jsans(1,0);
}
void dfs(int x,int f)
{
    for(int i=h[x];i;i=nxt[i])
    {
        int y=to[i];
        if(y==f)
        {
            continue;
        }
        son[x].push_back(y);
        dfs(y,x);
    }
}
void gethea(int x)
{
    if(x==n+1)
    {
        check();
        return ;
    }
    if(son[x].size()==0)
    {
        gethea(x+1);
    }
    else
    {
        for(int y:son[x])
        {
            is[y]=1;
            gethea(x+1);
            is[y]=0;
        }
    }

}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int C,T;
    cin>>C>>T;
    while(T--)
    {
        sum=0;
        cin>>n;
        for(int i=1;i<n;i++)
        {
            int x,y;
            cin>>x>>y;
            add(x,y);
            add(y,x);
        }
        dfs(1,0);
        gethea(1);
        /*
        for(int i=1;i<=n;i++)
        {
            cout<<hea[i]<<" "<<len[i]<<'\n';
        }

        ans[1][0]=1;
        getans(1,0);
        long long sum=0;
        for(int i=1;i<=n;i++)
        {
            for(int j=0;j<=dep[i];j++)
            {
                sum=(sum+ans[i][j]*j%mod)%mod;
            }
        }

        for(int i=1;i<=n;i++)
        {
            cout<<i<<" ";
            for(int y:son[i])
            {
                cout<<y<<" ";
            }
            cout<<endl;
        }*/
        cout<<sum<<'\n';
        memset(hea,0,sizeof(hea));
        memset(len,0,sizeof(len));
        memset(h,0,sizeof(h));
        tot=0;
        for(int i=1;i<=n;i++)
        {
            son[i].clear();
        }
    }
    return 0;
}


