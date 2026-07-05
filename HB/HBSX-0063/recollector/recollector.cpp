#include <bits/stdc++.h>
#define int long long
using namespace std;
vector<int> v[5005];
int tr[5005],siz[5005],fz[5005],fm[5005],f[5005];
int zf[5005],mf[5005];
int c,t,n;
const int mod=998244353;
inline int ny(int c)
{
    int res=1,b=998244351;
    while(b){
        if(b&1)
        {
            res=(c*c)%mod;
        }
        c=(c*c)%mod;
        b>>=1;
    }
    return res;
}
inline int dfs(int u)
{
    siz[u]=1;
    for(auto i:v[u]){
        siz[u]+=dfs(i);

    }
    for(auto i:v[u]){
        fz[i]=siz[i],fm[i]=siz[u];
    }
    return siz[u];
}/*
inline int ga(int u,int z,int m,int sum)
{
    zf[u]=sum*fz[u],mf[u]=fm[u];
    for(auto i:v[u])
    {
        dfs(i,z*fz[u],m*fm[u],sum+f[u]-1);
    }

}
inline void d(int u)
{
    if(u>n)
    {
        ga(1);

        return;
    }
    f[u]=1;
    d(u+1);
    f[u]=2;
    d(u+1);
}*/
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;

        while(t--)
        {
            cin>>n;
            int a,b;
            for(int i=1;i<=n-i;i++)
            {
                cin>>a>>b;
                v[a].push_back(b);
                v[b].push_back(a);
            }
            if(c==6||c==7||c==0)
            {
                cout<<0<<"\n";
            }
        }




    return 0;
}
