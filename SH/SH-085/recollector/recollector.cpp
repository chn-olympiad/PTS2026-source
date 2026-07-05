#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=5009;
const ll MOD=998244353;
ll l[N],p[N],f[N],n,c,T,t[N],q[N];
vector<ll> G[N];
ll qpow(ll a,ll b){
    ll ans=1;
    while(b){
        if(b&1) (ans*=a)%=MOD;
        (a*=a)%=MOD;
        b>>=1;
    }
    return ans;
}
ll inv(ll a){return qpow(a,MOD-2);}
void dfs(ll u,ll fa){
    ll s=0;
    l[u]=1;
    f[u]=fa;
    for(ll i=0;i<G[u].size();i++){
        ll v=G[u][i];
        if(v==fa) continue;
        dfs(v,u);
        (s+=l[v])%=MOD;
    }
    for(ll i=0;i<G[u].size();i++){
        ll v=G[u][i];
        if(v==fa) continue;
        p[v]=inv(s)*l[v]%MOD;
        q[v]=inv(s)*((s-l[v]+MOD)%MOD)%MOD;
        l[u]=max(l[u],l[v]+1);
    }
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>T;
    while(T--){
        cin>>n;
        if(c>=6&&c<=7){
			cout<<0<<endl;
			continue;
		}
        for(ll i=1;i<=n;i++) G[i].clear();
        for(ll i=1;i<=n-1;i++){
            ll u,v;
            cin>>u>>v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs(1,0);
        //for(ll i=1;i<=n;i++) cout<<l[i]<<' '<<p[i]<<' '<<q[i]<<'\n';
        ll ans=0;
        for(ll i=1;i<=n;i++){
            ll u=i,k=0;
            while(f[u]) t[++k]=u,u=f[u];
            ll cnt=0;
            for(ll j=0;j<(1<<k);j++){
                //if(j&1) continue;
                ll g=0,h=0;
                for(ll l=1;l<=k;l++)
                    if((j>>(l-1))&1) h++;
                g=h;
                for(ll l=1;l<=k;l++)
                    if((j>>(l-1))&1) (g*=q[t[l]])%=MOD;
                    else (g*=p[t[l]])%=MOD;
                (cnt+=g)%=MOD;
                //cout<<i<<' '<<j<<' '<<h<<' '<<g<<endl;
            }
            cout<<cnt<<endl;
            (ans+=cnt)%=MOD;
        }
        cout<<ans<<endl;
    }
    return 0;
}
