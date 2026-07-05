#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e5+7,MOD=998244353;
ll c,T,n,s1,s2,inv[1000005],jc[1000005],siz[1000005],dep[1000005],f[1000005],sum[1000005],pz[1000005],pq[1000005],ans=0;
vector<int> ve[1000005];
int read()
{
    int inp=0,sign=1;
    char ch=getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-') sign=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9')
    {
        inp=inp*10+ch-'0';
        ch=getchar();
    }
    return inp*sign;
}
ll quickpow(ll a,ll b)
{
    ll d=1;
    while(b)
    {
        if(b&1) d=d*a%MOD;
        a=a*a%MOD;
        b>>=1;
    }
    return d;
}
void getinv()
{
    jc[0]=1;
    for(int i=1;i<=N;i++) jc[i]=jc[i-1]*i%MOD;
    inv[N]=quickpow(jc[N],MOD-2);
    for(int i=N-1;i>=0;i--) inv[i]=inv[i+1]*(i+1)%MOD;
}
ll C(ll a,ll b)
{
    if(a<0||b<0||a<b) return 0;
    return jc[a]*inv[b]%MOD*inv[a-b]%MOD;
}
ll iv(ll x){return inv[x]*jc[x-1]%MOD;}
void dfs(int x,int fa)
{
    f[x]=fa,dep[x]=dep[fa]+1,siz[x]=1;
    for(int i=0;i<ve[x].size();i++)
    {
        if(ve[x][i]==fa) continue;
        dfs(ve[x][i],x);
        siz[x]=max(siz[x],siz[ve[x][i]]+1);
        sum[x]+=siz[ve[x][i]];
    }
}
void work(ll x,ll num,ll now)
{
    if(x==1)
    {
        ans=(ans+num*now%MOD)%MOD;
        //cout<<ans<<' ';
        return;
    }
    if(pz[x]) work(f[x],num,now*pz[x]%MOD);
    if(pq[x]) work(f[x],num+1,now*pq[x]%MOD);
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    c=read(),T=read();
    getinv();
    while(T--)
    {
        n=read();
        ans=0;
        for(int i=1;i<=n;i++) dep[i]=pq[i]=pz[i]=sum[i]=0,ve[i].clear(),f[i]=i;
        for(int i=1;i<=n-1;i++) s1=read(),s2=read(),ve[s1].push_back(s2),ve[s2].push_back(s1);
        dfs(1,0);
        for(int i=1;i<=n;i++) pz[i]=siz[i]*iv(sum[f[i]])%MOD,pq[i]=(MOD+1-pz[i])%MOD;//cout<<siz[i]<<' '<<sum[f[i]]<<'\n';
        for(int i=1;i<=n;i++) work(i,0,1);
        cout<<ans<<'\n';
    }
    return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
