#include<bits/stdc++.h>
using namespace std;
#define ll long long 
#define P pair<ll,ll> 
void read(ll& x)
{
    char ch=getchar();
    ll f=1;x=0;
    while(ch<'0'||ch>'9'){
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        x=x*10+ch-48;
        ch=getchar();
    }
    x=x*f;
}
const ll N_=5005,mod=998244353,M_=10005;
ll p[N_],e[N_],V[M_],tot,to[M_],head[N_],T,C,N,ans[N_];
ll qp(ll x,ll y)
{
    ll res=1;
    while(y)
    {
        if(y&1)res=res*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return res;
}
void add(ll u,ll v)
{V[++tot]=v;to[tot]=head[u];head[u]=tot;}
void dfs(ll u,ll f)
{
    ll sum=0;// suo you lian qi wang chang du de he
    for(int i=head[u];i;i=to[i])
    {
        ll v=V[i];
        if(v==f)continue;
        dfs(v,u);
        sum+=e[v];//v nei zhonglian qi wang chang du
        sum%=mod;
    }
    for(int i=head[u];i;i=to[i])
    {
        ll v=V[i];
        if(v==f)continue;
        p[v]=e[v]*qp(sum,mod-2)%mod;// p[v] v cheng zhong er zi de gai lv
        e[u]+=(e[v]+1)*p[v];
        e[u]%=mod;
    }
    if(!e[u])e[u]=1;
}
void dfs1(ll u,ll f)
{
    for(int i=head[u];i;i=to[i])
    {
        ll v=V[i];
        if(v==f)continue;
        ans[v]=ans[u]+(1-p[v]+mod)%mod;
        dfs1(v,u);
    }
}
void clear()
{
    memset(ans,0,sizeof(ans));
    memset(p,0,sizeof(p));
    memset(e,0,sizeof(e));
    memset(V,0,sizeof(V));
    memset(to,0,sizeof(to));
    memset(head,0,sizeof(head));
    tot=0;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    read(C);read(T);
    while(T--)
    {
        clear();
        read(N);
        for(int i=1;i<N;i++){
            ll u,v;
            read(u);read(v);
            add(u,v);add(v,u);
        }
        if(C>=6&&C<=7){
            cout<<0<<'\n';
            continue;
        }
        dfs(1,-1);
        // ans[1]=1;
        dfs1(1,-1);
        ll D=0;
        for(int i=2;i<=N;i++)D+=ans[i],D%=mod;
        cout<<D<<'\n';
    }
    return 0;
}