#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
int C,T,n,u,v,f[5050][5050],finv[5050][5050],sz[5050],mxdep[5050],sdep[5050];
long long s[5050],ss[5050],sss[5050],ans,invv[22222];
vector<int>b[5050];
long long ksm(long long a,int b)
{
    long long res=1;
    while(b)
    {
        if(b&1)
        {
            res=res*a%mod;
        }
        a=a*a%mod;
        b>>=1;
    }
    return res;
}
void dfs(int x,int syg)
{
    sz[x]=1;
    mxdep[x]=1;
    sdep[x]=0;
    for(int i=0;i<b[x].size();i++)
    {
        int y=b[x][i];
        if(y==syg)
        {
            continue;
        }
        dfs(y,x);
        sz[x]+=sz[y];
        mxdep[x]=max(mxdep[x],mxdep[y]+1);
        sdep[x]+=mxdep[y];
    }
    for(int i=0;i<=sdep[x];i++)
    {
        s[i]=0;
        ss[i]=0;
        f[x][i]=0;
    }
    s[0]=1;
    for(int ii=0;ii<b[x].size();ii++)
    {
        int y=b[x][ii];
        
        if(y==syg)
        {
            continue;
        }
        
        for(int i=0;i<=sdep[x];i++)
        {
            
            for(int j=1;j<=mxdep[y];j++)
            {
                if(i+j>sdep[x])
                {
                    continue;
                }
                ss[i+j]=(ss[i+j]+s[i]*f[y][j]%mod)%mod;
            }
        }
        for(int i=0;i<=sdep[x];i++)
        {
            s[i]=ss[i];
            ss[i]=0;
        }
    }
    for(int i=0;i<=mxdep[x];i++)
    {
        f[x][i]=0;
    }
    for(int ii=0;ii<b[x].size();ii++)
    {
        int y=b[x][ii];
        if(y==syg)
        {
            continue;
        }
        for(int i=0;i<=sdep[x];i++)
        {
            ss[i]=s[i];
            sss[i]=0;
        }
        for(int i=0;i<=sdep[x];i++)
        {
            int kg=0;
            for(int j=1;j<=mxdep[y];j++)
            {
                if(i+j>sdep[x])
                {
                    continue;
                }
                if(f[y][j]!=0)
                {
                    if(kg==0)
                    {
                        sss[i]=ss[i+j]*finv[y][j]%mod;
                        kg=1;
                    }
                    ss[i+j]=(ss[i+j]-sss[i]*f[y][j]%mod+mod)%mod;
                }
            }
        }
        long long _=0;
        for(int i=1;i<=mxdep[y];i++)
        {
            for(int j=0;j<=sdep[x];j++)
            {
                f[x][i+1]=(f[x][i+1]+sss[j]*f[y][i]%mod*i%mod*invv[i+j]%mod)%mod;
                _=(_+sss[j]*f[y][i]%mod*i%mod*invv[i+j]%mod)%mod;
            }
        }
//        cout<<x<<"|"<<y<<'|'<<_<<endl;
        ans=(ans+(1-_+mod)%mod*sz[y]%mod)%mod;
    }
    if(b[x].size()==1&&x!=1)
    {
        f[x][1]=1;
    }
    for(int i=0;i<=mxdep[x];i++)
    {
        if(f[x][i]==0)
        {
            finv[x][i]=1;
        }
        else
        {
            finv[x][i]=ksm(f[x][i],mod-2);
        }
    }
//    cout<<x<<' '<<ans<<endl;
//    for(long long i=1;i<=n;i++)
//    {
//        cout<<f[x][i]<<" ";
//    }
//    cout<<endl;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    invv[0]=1;
    for(int i=1;i<=22000;i++)
    {
        invv[i]=ksm(i,mod-2);
    }
    cin>>C>>T;
    for(int qwer=1;qwer<=T;qwer++)
    {
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            b[i].clear();
        }
        for(int i=1;i<=n-1;i++)
        {
            cin>>u>>v;
            b[u].push_back(v);
            b[v].push_back(u);
        }

        ans=0;
        dfs(1,0);
        cout<<ans<<endl;
    }
}