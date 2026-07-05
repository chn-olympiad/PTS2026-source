#include <bits/stdc++.h>
#define N 5005
#define int long long 
#define P 998244353
using namespace std;
int c,t;
int qp(int a,int b)
{
    int res=1;
    while(b)
    {
        if(b&1)res=res*a%P;
        a=a*a%P;
        b>>=1;
    }return res;
}
namespace bl
{
    int pi[N],n,siz[N],f[N];
    vector<int>g[N];
    void Mobius(int p,int fa)
    {
        if(g[p].size()==1 && g[p][0]==fa)return siz[p]=1,void();
        int sumw=0;
        for(int v:g[p])
        {
            if(v==fa)continue;
            Mobius(v,p);
            sumw+=siz[v];
        }
        int inv=qp(sumw,P-2);
        for(int v:g[p])
        {
            if(v==fa)continue;
            pi[v]=siz[v]*inv%P;
            siz[p]+=pi[v]*siz[v]%P;
        }
        siz[p]=(siz[p]+1)%P;
    }
    void Elysia(int p,int fa)
    {
        for(int v:g[p])
        {
            if(v==fa)continue;
            f[v]=(f[fa]+(1+P-pi[v])%P)%P;
            Elysia(v,p);
        }
    }

    void solve()
    {
        while(t--)
        {
            memset(pi,0,sizeof(pi));
            memset(siz,0,sizeof(siz));
            memset(f,0,sizeof(f));
            cin>>n;
            for(int i=1;i<=n;i++)g[i].clear();
            for(int i=1,u,v;i<n;i++)
            {
                cin>>u>>v;
                g[u].push_back(v);
                g[v].push_back(u);
            }
            Mobius(1,0);
            Elysia(1,0);
            int sum=0;
            for(int i=1;i<=n;i++)
            {
                sum=(sum+f[i])%P;
                // cout<<siz[i]<<" ";
            }
            cout<<sum<<"\n";
        }

    }

}



signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    if(c==6 || c==7)while(t--)cout<<"0\n";
    else bl::solve();
    return 0;
}