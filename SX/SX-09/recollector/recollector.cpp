#include<bits/stdc++.h>
#define N 5005
using namespace std;
#define int long long
const int M=998244353;
inline int fast_power(int a,int p){
	int res=1;
	while(p){
		if(p&1) res=res*a%M;
		p>>=1;
		a=a*a%M;
	}
	return res;
}
int f[N][N],g[N][N],h[N];
int n,ans;
vector<int> G[N];
void dfs(int u,int p){
	int son=0;
	for(int v:G[u]){
		if(v==p) continue;
		son++;
		dfs(v,u);
	}
	if(!son){
		f[u][1]=1;
		return;
	}
	for(int v:G[u]){
		if(v==p) continue;
		for(int i=0;i<=n;++i){
			for(int j=0;j<=n;++j) g[i][j]=0;
		}
		g[0][0]=1;
		int c=0;
		for(int w:G[u]){
			if(w==p||w==v) continue;
			++c;
			for(int j=n;j>=0;--j){
				for(int i=1;i<=n;++i){
					if(!f[w][i]) continue;
					if(j>=i) g[c][j]=(g[c][j]+g[c-1][j-i]*f[w][i]%M)%M;
				}
			}
		}
		for(int i=1;i<=n;++i){
			int k=0;
			for(int j=0;j<=n;++j) k=(k+g[c][j]*f[v][i]%M*i%M*fast_power(i+j,M-2)%M)%M;
			h[v]=(h[v]+k)%M;
			f[u][i+1]=(f[u][i+1]+k)%M;
		}
		h[v]=(1+M-h[v])%M;
	}
}
void sum(int u,int p,int x){
	ans=(ans+x)%M;
	for(int v:G[u]){
		if(v==p) continue;
		sum(v,u,(x+h[v])%M);
	}
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;++i){
		G[i].clear();
		h[i]=0;
		for(int j=0;j<=n;++j) f[i][j]=0;
	}
	for(int u,v,i=1;i<n;++i){
		cin>>u>>v;
		G[u].push_back(v),G[v].push_back(u);
	}
	dfs(1,0);
	ans=0;
	sum(1,0,0);
	cout<<ans<<'\n';
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,T;
	cin>>c>>T;
	while(T--) solve();
	return 0;
}