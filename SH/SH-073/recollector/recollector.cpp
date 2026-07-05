#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const ll N=5005,mod=998244353;
ll c,T,n,h[N],sz[N],f[N],inv[N],g[N][N],a[N],b[N];
vector<ll> to[N];
void dfs1(ll u,ll fa){
	h[u]=h[fa]+1;
	sz[u]=1;
	for(ll v:to[u])if(v!=fa){
		dfs1(v,u);
		sz[u]+=sz[v];
	}
}
void dfs2(ll u,ll fa){
	for(ll v:to[u])if(v!=fa){
		dfs2(v,u);
	}
	if(((ll)to[u].size()==1&&u!=1)||(ll)to[u].size()==0){
		g[u][1]=1;
		return;
	}
	for(ll i=0;i<(ll)to[u].size();++i){
		ll v=to[u][i];
		if(v==fa)continue;
		for(ll j=1;j<=n;++j)a[j]=0;
		a[0]=1;
		for(ll o:to[u])if(o!=v&&o!=fa){
			for(ll j=0;j<=n;++j){
				b[j]=0;
				for(ll k=1;k<=j;++k){
					b[j]+=a[j-k]*g[o][k]%mod;
					b[j]%=mod;
				}
			}
			for(ll j=0;j<=n;++j)a[j]=b[j];
		}
		for(ll j=1;j<=n;++j){
			if(g[v][j]==0)continue;
			ll num=0;
			for(ll k=0;j+k<=n;++k){
				ll pk=a[k];
				num=j*inv[j+k]%mod*g[v][j]%mod*pk%mod;
				g[u][j+1]=(g[u][j+1]+num)%mod;
				f[v]=(f[v]+num)%mod;
			}
		}
	}
}
void solveBF(){
	dfs1(1,0);
	dfs2(1,0);
	ll ans=0;
	for(ll i=2;i<=n;++i){
		ans+=(mod+1-f[i])*sz[i]%mod;
		ans%=mod;
	}
	cout<<ans<<"\n";
}
void solveA(){
	cout<<"0\n";
}
ll d[N][N],e[N][N];
void dfs3(ll u,ll fa){
	for(ll v:to[u])if(v!=fa){
		dfs3(v,u);
	}
	if(((ll)to[u].size()==1&&u!=1)||(ll)to[u].size()==0){
		g[u][1]=1;
		return;
	}
	d[0][0]=1;
	for(ll j=1;j<=sz[u];++j)d[0][j]=0;
	for(ll i=0;i<(ll)to[u].size();++i){
		ll v=to[u][i];
		if(v==fa){
			for(ll j=0;j<=sz[u];++j)d[i+1][j]=d[i][j];
			continue;
		}
		for(ll j=0;j<=sz[u];++j){
			d[i+1][j]=0;
			for(ll k=1;k<=j;++k){
				d[i+1][j]+=d[i][j-k]*g[v][k]%mod;
				d[i+1][j]%=mod;
			}
		}
	}
	e[(ll)to[u].size()][0]=1;
	for(ll j=1;j<=sz[u];++j)e[(ll)to[u].size()][j]=0;
	for(ll i=(ll)to[u].size()-1;i>=0;--i){
		ll v=to[u][i];
		if(v==fa){
			for(ll j=0;j<=sz[u];++j)e[i][j]=e[i+1][j];
			continue;
		}
		for(ll j=0;j<=sz[u];++j){
			e[i][j]=0;
			for(ll k=1;k<=j;++k){
				e[i][j]+=e[i+1][j-k]*g[v][k]%mod;
				e[i][j]%=mod;
			}
		}
	}
	for(ll i=0;i<(ll)to[u].size();++i){
		ll v=to[u][i];
		if(v==fa)continue;
		for(ll j=0;j<=sz[u];++j){
			a[j]=0;
			for(ll k=0;k<=j;++k){
				a[j]+=d[i][k]*e[i+1][j-k]%mod;
				a[j]%=mod;
			}
		}
		for(ll j=1;j<=sz[v];++j){
			if(g[v][j]==0)continue;
			ll num=0;
			for(ll k=0;j+k<=sz[u];++k){
				num=j*inv[j+k]%mod*g[v][j]%mod*a[k]%mod;
				g[u][j+1]=(g[u][j+1]+num)%mod;
				f[v]=(f[v]+num)%mod;
			}
		}
	}
}
void solve(){
	dfs1(1,0);
	dfs3(1,0);
	ll ans=0;
	for(ll i=2;i<=n;++i){
		ans+=(mod+1-f[i])*sz[i]%mod;
		ans%=mod;
	}
	cout<<ans<<"\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	inv[0]=inv[1]=1;
	for(ll i=2;i<N;++i){
		inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	}
	cin>>c>>T;
	ll u,v;
	while(T--){
		cin>>n;
		for(ll i=1;i<n;++i){
			cin>>u>>v;
			to[u].push_back(v);
			to[v].push_back(u);
		}
		if(1<=c&&c<=5)solveBF();
		else if(6<=c&&c<=7)solveA();
		else solve();
		for(ll i=1;i<=n;++i){
			to[i].clear();
			for(ll j=1;j<=n;++j)g[i][j]=0;
			f[i]=0;
		}
	}
	return 0;
}
