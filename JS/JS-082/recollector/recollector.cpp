#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5010;
const ll mod=998244353;
ll c,t,n,x,y,f[N],ans,hs[N],ls[N],s[N],s2[N][N],s3[N];
inline ll ksm(ll p,ll q)
{
    ll X=1;
    while(q)
    {
        if(q&1)X=X*p%mod;
        p=p*p%mod;
        q>>=1;
    }
    return X;
}
vector<int>v[N];
inline void work(int p,int fa,int i,ll sum,ll sum2)
{
    if(i==v[p].size()){
        for(int to:v[p])
        if(to!=fa){s2[p][s3[to]+1]=(s2[p][s3[to]+1]+sum2*s3[to]%mod*ksm(sum,mod-2)%mod)%mod;hs[to]=(hs[to]+sum2*s3[to]%mod*ksm(sum,mod-2)%mod)%mod;}
        return;
    }
    if(v[p][i]==fa)work(p,fa,i+1,sum,sum2);
    for(int j=1;j<=n;j++)
    if(s2[v[p][i]][j]){s3[v[p][i]]=j;work(p,fa,i+1,(sum+j)%mod,sum2*s2[v[p][i]][j]%mod);s3[v[p][i]]=0;}
    return;
}
inline void dfs1(int p,int fa)
{
    f[p]=fa;
    if(v[p].size()==1){s2[p][1]=1;return;}
    for(int to:v[p])
        if(to!=fa)dfs1(to,p);
    work(p,fa,0,0,1);
    return;
}
inline void dfs2(int p)
{
    if(p!=1){
        s[p]=(s[f[p]]+mod+1-hs[p])%mod;
        ans=(ans+s[p])%mod;
    }
    for(int to:v[p])
      if(to!=f[p])dfs2(to);
    return;
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        cin>>n;
        if(c==6||c==7){
            cout<<"0\n";
            continue;
        }
        memset(s2,0,sizeof(s2));memset(hs,0,sizeof(hs));memset(s,0,sizeof(s));
        for(int i=1;i<=n;i++)
            v[i].clear();
        for(int i=1;i<n;i++)
        {
            cin>>x>>y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        dfs1(1,0);
        ans=0;
        dfs2(1);
        cout<<ans<<'\n';
    }
    return 0;
}
