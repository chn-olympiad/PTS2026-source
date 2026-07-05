#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int N=5010,mod=998244353;
int FID,T;
int poww(int x,int p) {
	int res=1;
	while(p) {
		if(p&1) res=res*x%mod;
		x=x*x%mod;
		p>>=1;
	}
	return res;
}
int inv[N];
int n,sz[N],f[N],sf[N],g[N][N],dep[N],ans;//f:总长为i的概率，g：重链长为i的概率 
vector<int>ld[N];
void dfs(int u,int fa) {
	sz[u]=1;
	for(int v:ld[u]) {
		if(v==fa) continue;
		dfs(v,u);
		sz[u]+=sz[v];
		dep[u]=max(dep[v],dep[u]);
	}
	dep[u]++;
	for(int i=0;i<=dep[u];i++) g[u][i]=0;
	for(int v:ld[u]) {
		if(v==fa) continue;
		int mx=0;
		f[0]=1;
		for(int sv:ld[u]) {
			if(sv==fa||sv==v) continue;
			for(int i=0;i<=mx;i++)
				for(int j=1;j<=dep[sv];j++)
					sf[i+j]=(sf[i+j]+f[i]*g[sv][j]%mod)%mod;
			mx+=dep[sv];
			for(int i=0;i<=mx;i++) f[i]=sf[i],sf[i]=0;
		}
		for(int i=0;i<=mx;i++)
			for(int j=1;j<=dep[v];j++) {
				int p=f[i]*g[v][j]%mod*j%mod*inv[i+j]%mod;
				g[u][j+1]=(g[u][j+1]+p)%mod;
				ans=(ans+((sz[u]-sz[v]-1)*p)%mod)%mod;
			}
		for(int i=0;i<=mx;i++) f[i]=0;
	}
	if(ld[u].size()==1&&u!=1) g[u][1]=1;
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	for(int i=1;i<=N-5;i++) inv[i]=poww(i,mod-2);
	cin>>FID>>T;
	while(T--) {
		cin>>n;
		if(n==1) {
			cout<<0<<"\n";
			continue;
		}
		for(int i=1;i<=n;i++) ld[i].clear();
		for(int i=1;i<n;i++) {
			int u,v;
			cin>>u>>v;
			ld[u].push_back(v);
			ld[v].push_back(u);
		}
		for(int i=1;i<=n;i++) dep[i]=0;
		ans=0;
		dfs(1,0);
		cout<<ans<<"\n";
	}
}
