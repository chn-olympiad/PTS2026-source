#include<bits/stdc++.h>
#define pbk push_back
#define ll long long
#define void inline void
using namespace std;
const int N=5005,mod=998244353;
int wst,T,n;
void upd(ll &x,ll y){
    x+=y;
    if(x>=mod)x-=mod;
    if(x<0)x+=mod;
}
inline ll qpow(ll x,int c){
    ll re=1;
    while(c>0){
        if(c&1)re=re*x%mod;
        x=x*x%mod;c>>=1;
    }
    return re;
}
vector<int>adj[N];
ll f[N][N];
int len[N],siz[N];
ll tmp[N],invv[N],ans;
ll now[N];
ll cp[N];
void add(int u,int v){
    for(int i=0;i<=len[u];i++)for(int j=0;j<=len[v];j++)upd(tmp[i+j],f[u][i]*f[v][j]%mod);
    for(int i=0;i<=len[u]+len[v];i++)f[u][i]=tmp[i],tmp[i]=0;
    len[u]+=len[v];
}
void del(int u,int v){
    ll inv=qpow(f[v][len[v]],mod-2);
    for(int i=len[u]-len[v];i>=0;i--){
        tmp[i]=f[u][i+len[v]]*inv%mod;
        //cout<<"??"<<u<<" "<<v<<" "<<i<<" "<<tmp[i]<<'\n';
        for(int j=0;j<=len[v];j++)upd(f[u][i+j],-tmp[i]*f[v][j]%mod);
        //cout<<"u";for(int j=0;j<=len[u];j++)cout<<f[u][j]<<" ";
        //cout<<'\n';
    }
    for(int i=0;i<=len[u]-len[v];i++)f[u][i]=tmp[i],tmp[i]=0;
    len[u]-=len[v];
}
void dfs(int u,int fa){
    f[u][0]=1;
    for(int v:adj[u]){
        if(v==fa)continue;
        dfs(v,u);
        siz[u]+=siz[v];
        add(u,v);
    }
    for(int i=0;i<=len[u];i++)cp[i]=f[u][i];
    for(int v:adj[u]){
        if(v==fa)continue;
        del(u,v);
        for(int i=0;i<=len[u];i++)for(int j=0;j<=len[v];j++){
            ll tt=f[u][i]*f[v][j]%mod*j%mod*invv[i+j]%mod;
            upd(ans,(siz[u]-siz[v])*tt%mod);
            upd(now[j+1],tt);
        }
        len[u]+=len[v];
        for(int i=0;i<=len[u];i++)f[u][i]=cp[i];
    }
    siz[u]++;
    len[u]++;
    for(int i=0;i<=len[u];i++)f[u][i]=now[i],now[i]=0;
    if(siz[u]==1)f[u][1]=1;
    while(len[u]>0&&f[u][len[u]]==0)len[u]--;
    //for(int i=0;i<=len[u];i++)cout<<"~~"<<u<<" "<<i<<" "<<f[u][i]<<'\n';
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    //cerr<<sizeof(f)/1024/1024<<'\n';
    cin>>wst>>T;
    for(int i=1;i<=5000;i++)invv[i]=qpow(i,mod-2);
    //cout<<(invv[2]+invv[5])%mod<<'\n';
    while(T--){
        cin>>n;
        for(int i=1,u,v;i<n;i++)cin>>u>>v,adj[u].pbk(v),adj[v].pbk(u);
        dfs(1,0);
        cout<<ans<<'\n';
        memset(siz,0,sizeof(siz));
        memset(len,0,sizeof(len));
        memset(f,0,sizeof(f));
        for(int i=1;i<=n;i++)adj[i].clear();
        ans=0;
    }
    return 0;
}
