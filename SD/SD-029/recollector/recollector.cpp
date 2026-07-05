#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mod=998244353;
const int N=5005;
int c,t;
int n;
int u,v;
vector<int> e[N];
ll f[N],dep[N],mdep[N],smdep[N],ans,g[N][N];
ll qpow(ll a,ll b){
	ll sum=1ll;
	while(b){
		if(b&1)sum=sum*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return sum;
}
void dfs1(int u,int fa){
	dep[u]=dep[fa]+1;
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(v==fa)continue;
		dfs1(v,u);
	}
}
void dfs2(int u,int fa){
	mdep[u]=1;
	smdep[u]=0;
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(v==fa)continue;
		dfs2(v,u);
		mdep[u]=max(mdep[u],mdep[v]+1);
		smdep[u]+=mdep[v];
	}
}
void dfs3(int u,int fa){
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(v==fa)continue;
		f[v]=mdep[v]*qpow(smdep[u],mod-2)%mod;
//		cout<<v<<" "<<mdep[v]<<" "<<smdep[u]<<"\n";
		dfs3(v,u);
	}
}
void dfs4(int u,int fa){
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(v==fa)continue;
		g[v][0]=(g[u][0]*f[v]%mod);
		for(int j=1;j<=n;j++){
			g[v][j]=(g[u][j-1]*(1-f[v]+mod)%mod)%mod;
			g[v][j]=(g[v][j]+g[u][j]*f[v]%mod)%mod;
//			cout<<v<<" "<<j<<" "<<g[v][j]<<"\n";
			ans=(ans+g[v][j]*j*1ll%mod)%mod;
		}
		dfs4(v,u);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			e[i].clear();
		}
		for(int i=1;i<=n;i++){
			for(int j=0;j<=n;j++){
				g[i][j]=0*1ll;
			}
		}
		g[1][0]=1ll;
		for(int i=1;i<=n;i++){
			f[i]=0*1ll;
			dep[i]=0*1ll;
			mdep[i]=0*1ll;
			smdep[i]=0*1ll;
		}
		ans=0*1ll;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs1(1,0);
//		int max_dep=0;
//		for(int i=1;i<=n;i++){
//			max_dep=max(max_dep,dep[i]);
//		} 
//		for(int i=1;i<=n;i++){
//			udep[i]=max_dep-dep[i]+1;
//		}
		dfs2(1,0);
		dfs3(1,0);
		dfs4(1,0);
//		cout<<qpow(2,5)<<"\n";
		cout<<ans<<"\n";
	}
	return 0;
}
