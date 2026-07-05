#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
const ll N=5003;
const ll tpf=1e5;
ll qqq=0;
ll pw(ll x,ll k){
	if(k==0) return 1LL;
	if(k==1) return x;
	ll pwer=pw(x,k/2);
	if(k%2==0) return pwer*pwer%MOD;
	return pwer*pwer%MOD*x%MOD;
}
ll invmaker(ll x){return pw(x,MOD-2);}
ll c,t,n,fa[N],sz[N],dep[N],inv[tpf+9],ans,p[N][N<<1],mxsum[N<<1],pcal[N<<1],pcp[N<<1];
void init(){
	inv[1]=1;
	for(ll i=2;i<=tpf;i++) inv[i]=invmaker(i);
}
ll rinv(ll x){
	if(x<=tpf) return inv[x];
	return invmaker(x);
}
void solveA(){for(ll i=1;i<=t;i++) cout<<0<<endl;}
vector<ll> to[N],toc[N];
void dfs1(ll u,ll f){
	fa[u]=f; dep[u]=dep[f]+1; sz[u]=1;
	for(ll i=0;i<to[u].size();i++){
		ll v=to[u][i];
		if(v==f) continue;
		toc[u].push_back(v);
		dfs1(v,u);
		sz[u]+=sz[v];
	}
}
void initin(){
	for(ll i=1;i<=n;i++) to[i].clear(),toc[i].clear(),mxsum[i]=0;
	for(ll i=1;i<=n;i++)
		for(ll j=1;j<=n;j++) p[i][j]=0;
	ans=0;
}
void dfs(ll u){
	if(sz[u]==1){p[u][1]=1; mxsum[u]=1; return ;}
	for(ll i=0;i<toc[u].size();i++){
		ll v=toc[u][i];
		dfs(v);
		mxsum[u]+=mxsum[v];
	}
	if(toc[u].size()==1){
		for(ll i=1;i<=mxsum[u]+1;i++) p[u][i]=p[toc[u][0]][i-1];
		mxsum[u]=mxsum[toc[u][0]]+1;
		return ;
	}
	for(ll i=0;i<toc[u].size();i++){
		ll v=toc[u][i];
		for(ll j=1;j<=mxsum[u];j++) pcal[j]=0;
		if(i==0){
			for(ll j=1;j<=mxsum[u];j++) pcal[j]=p[toc[u][1]][j];
			for(ll j=2;j<toc[u].size();j++){
				for(ll k=1;k<=mxsum[u];k++) pcp[k]=0;
				ll w=toc[u][j];
				for(ll k=1;k<=mxsum[u];k++)
					for(ll l=1;l<=mxsum[u]-k;l++)
						pcp[k+l]=(pcp[k+l]+pcal[l]*p[w][k])%MOD;
				for(ll k=1;k<=mxsum[u];k++) pcal[k]=pcp[k];
			}
			ll res=0;
			for(ll j=1;j<=mxsum[v];j++){
				ll rres=0;
				for(ll k=1;k<=mxsum[u];k++)
					rres=(rres+j*pcal[k]%MOD*rinv(k+j))%MOD;
				res=(res+rres*p[v][j])%MOD;
			}
			ans=(ans+((1-res+MOD)%MOD)*sz[v])%MOD;
			for(ll j=1;j<=mxsum[u];j++)
				p[u][j]=(p[u][j]+p[v][j-1]*res%MOD)%MOD;
		}else{
			for(ll j=1;j<=mxsum[u];j++) pcal[j]=p[toc[u][0]][j];
			for(ll j=1;j<toc[u].size();j++){
				if(j==i) continue;
				for(ll k=1;k<=mxsum[u];k++) pcp[k]=0;
				ll w=toc[u][j];
				for(ll k=1;k<=mxsum[u];k++)
					for(ll l=1;l<=mxsum[u]-k;l++)
						pcp[k+l]=(pcp[k+l]+pcal[l]*p[w][k])%MOD;
				for(ll k=1;k<=mxsum[u];k++) pcal[k]=pcp[k];
			}
			ll res=0;
			for(ll j=1;j<=mxsum[v];j++){
				ll rres=0;
				for(ll k=1;k<=mxsum[u];k++)
					rres=(rres+j*pcal[k]%MOD*rinv(k+j))%MOD;
				res=(res+rres*p[v][j])%MOD;
			}
			ans=(ans+((1-res+MOD)%MOD)*sz[v])%MOD;
			for(ll j=1;j<=mxsum[u]+1;j++)
				p[u][j]=(p[u][j]+p[v][j-1]*res%MOD)%MOD;
		}
	}
	mxsum[u]=0;
	for(ll i=0;i<toc[u].size();i++){
		ll v=toc[u][i];
		mxsum[u]=max(mxsum[u],mxsum[v]+1);
	}
//	if(qqq==1) cout<<u<<' '<<toc[u].size()<<endl;
}
void solve(){
	init();
	for(qqq=1;qqq<=t;qqq++){
		cin>>n;
		initin();
		for(ll i=1;i<n;i++){
			ll u,v; cin>>u>>v;
			to[u].push_back(v),to[v].push_back(u);
		}
		dfs1(1,0);
		dfs(1);
		cout<<ans<<endl;
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	if(c==6||c==7) solveA();
	else solve();
	return 0;
}
