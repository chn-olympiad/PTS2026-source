#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll mod=998244353;
const int N=5005;
vector<int> G[N],vec[N];
int son[N],fa[N];
int dep[N],siz[N],len[N];
ll ans;
ll qpow(ll a,ll b)
{
    ll tmp=1;
    while(b)
    {
        if(b&1) tmp=(tmp*a)%mod;
        a=(a*a)%mod;
        b>>=1;
    }
    return tmp;
}
void DFS(int x,int pre)
{
    dep[x]=dep[pre]+1;
    fa[x]=pre;
    for(auto i:G[x])
    {
        if(i==pre) continue;
        DFS(i,x);
    }
    return ;
}
int n,maxd;
void check()
{
    //cout<<"check?"<<endl;
    ll all=1;
    for(int i=maxd;i>=1;i--)
    {
        for(auto j:vec[i])
        {
            siz[j]=1;
            if(G[j].size()==1) continue;
            ll tot=0;
            for(auto x:G[j])
            {
                if(x==fa[j]) continue;
                tot+=siz[x];
            }
            siz[j]+=siz[son[j]];
            //cout<<j<<" "<<siz[son[j]]<<" "<<tot<<endl;
            all=(all*siz[son[j]]*qpow(tot,mod-2)%mod)%mod;
        }
    }
    //all gailv
    //for(int i=1;i<=n;i++) cout<<son[i]<<" ";
    //cout<<endl;
    len[1]=0;
    for(int i=1;i<maxd;i++)
    {
        for(auto j:vec[i])
        {
            for(auto x:G[j])
            {
                if(x==fa[j]) continue;
                if(x==son[j]) len[x]=len[j];
                else len[x]=len[j]+1;
            }
        }
    }
    ll sum=0;
    for(int i=1;i<=n;i++) sum+=len[i];
    //cout<<sum<<" "<<all<<endl;
    //cout<<ans<<"---->";
    ans=(ans+(sum*all%mod)%mod)%mod;
    //cout<<ans<<endl;
    return ;
}
void solve(int x)
{
    //cout<<"dep "<<x<<" "<<fa[x]<<endl;
    if(x==n+1)
    {
        check();
        return ;
    }
    if(G[x].size()>1)
    {
        for(auto i:G[x])
        {
            if(i==fa[x]) continue;
            son[x]=i;
            solve(x+1);
        }
    }
    else solve(x+1);
    return ;
}
bool check_chain()
{
    int cnt1=0,cnt2=0;
    for(int i=1;i<=n;i++)
    {
        if(G[i].size()==1) cnt1++;
        else if(G[i].size()==2) cnt2++;
    }
    if(cnt1==2&&cnt2==n-2) return 1;
    return 0;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T;
    cin>>c>>T;
    while(T--)
    {
        ans=0;
        cin>>n;
        maxd=0;
        for(int i=1;i<=n;i++) G[i].clear();
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            G[u].push_back(v),G[v].push_back(u);
        }
        if(check_chain())
        {
            cout<<0<<endl;
            continue;
        }
        DFS(1,0);
        for(int i=1;i<=n;i++) vec[i].clear();
        for(int i=1;i<=n;i++) maxd=max(maxd,dep[i]),vec[dep[i]].push_back(i);
        solve(1);
        cout<<ans%mod<<endl;
    }
    return 0;
}
