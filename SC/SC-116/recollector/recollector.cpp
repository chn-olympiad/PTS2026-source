#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const ll N=5050,mod=998244353;
ll qp(ll a,ll b){
    ll r=1;
    for(;b;b>>=1,a=a*a%mod)
        if(b&1)r=r*a%mod;
    return r;
}
ll c,T,n,inv[N],siz[N],len[N],mnl[N],f[N][N],P[N];
vector<ll>g[N];
void dfs1(ll u,ll fa){
    siz[u]=len[u]=1;
    if((g[u].size()==1&&g[u][0]==fa)||!g[u].size())mnl[u]=1;
    else mnl[u]=1e18;
    for(ll v:g[u])if(v!=fa){
        dfs1(v,u),siz[u]+=siz[v];
        len[u]=max(len[u],len[v]+1);
        mnl[u]=min(mnl[u],mnl[v]+1);
    }
}
void dfs2(ll u,ll fa){
    if((g[u].size()==1&&g[u][0]==fa)||!g[u].size()){
        f[u][1]=1;return;
    }
    ll sml=0,snm=0;
    for(ll v:g[u])if(v!=fa)
        dfs2(v,u),sml+=len[v];
    vector<ll>gf(sml+3,0),h(sml+3,0),l(sml+3,0);
    gf[snm=sml=0]=1;
    for(ll v:g[u])if(v!=fa){
        for(ll i=snm;i<=sml;i++)
            for(ll j=mnl[v];j<=len[v];j++)
                (h[i+j]+=gf[i]*f[v][j])%=mod;
        sml+=len[v],snm+=mnl[v];
        for(ll i=0;i<=sml;i++)gf[i]=h[i],h[i]=0;
    }
    for(ll v:g[u])if(v!=fa){
        for(ll i=0;i<=sml;i++)h[i]=gf[i],l[i]=0;
        for(ll i=sml;i>=len[v];i--){
            ll dlt=h[i]*qp(f[v][len[v]],mod-2)%mod;
            l[i-len[v]]=(dlt+mod)%mod;
            for(ll j=mnl[v];j<=len[v];j++)
                if(i-len[v]+j>=0)
                    (h[i-len[v]+j]-=dlt*f[v][j])%=mod;
        }
        for(ll i=mnl[v];i<=len[v];i++){
            ll res=0,rs;
            for(ll sl=snm-mnl[v];i+sl<=sml&&sl<=sml-len[v];sl++)
                (res+=l[sl]*inv[i+sl])%=mod;
            rs=res*f[v][i]%mod*i;
            (P[v]+=rs)%=mod;
            (f[u][i+1]+=rs)%=mod;
        }
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    for(ll i=1;i<N;i++)inv[i]=qp(i,mod-2);
    for(cin>>c>>T;T--;){
        cin>>n;
        for(ll i=0;i<n+5;i++){
            g[i].clear(),P[i]=0,siz[i]=len[i]=0;
            memset(f[i],0,(n+5)*sizeof(ll));
        }
        for(ll i=1,u,v;i<n;i++){
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs1(1,0),dfs2(1,0);
        ll ans=0;
        for(ll i=2;i<=n;i++)
            (ans+=(1+mod-P[i])*siz[i])%=mod;
        cout<<ans<<"\n";
    }
    cout.flush();
    fclose(stdin);
    fclose(stdout);
    return 0;
}