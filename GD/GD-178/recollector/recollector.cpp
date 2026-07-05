#include <iostream>
#include <vector>
 
using namespace std;

const int N=5010,mod=998244353;

int c,t,n,inv[N],f[N][N],g[N][N],h1[N],h2[N],t1[N],t2[N],sz[N];
vector<int> e[N];

int qpow(int x,int k){
	int v=1;
	while (k){
		if (k&1) v=1ll*v*x%mod;
		x=1ll*x*x%mod,k>>=1;
	}
	return v;
}

void dfs(int u,int fa){
	for (auto v:e[u])
		if (v^fa)
			dfs(v,u);
	sz[u]=1,h1[0]=1,h2[0]=0;
	for (auto v:e[u])
		if (v^fa){
			for (int i=sz[u];i<sz[u]+sz[v];i++)
				h1[i]=h2[i]=0;
			for (int i=sz[u]-1;~i;h1[i]=h2[i]=0,i--)
				for (int j=1;j<=sz[v];j++)
					h1[i+j]=(h1[i+j]+1ll*h1[i]*f[v][j])%mod,
					h2[i+j]=(h2[i+j]+1ll*h2[i]*f[v][j]+1ll*h1[i]*g[v][j])%mod;
			sz[u]+=sz[v];
		}
	for (int i=1;i<=sz[u];i++)
		f[u][i]=g[u][i]=0;
	if (sz[u]==1)
		return (void)(f[u][1]=1);
	for (auto v:e[u])
		if (v^fa){
			int o=1;
			while (!f[v][o]) o++;
			int iv=qpow(f[v][o],mod-2);
			for (int i=0;i<sz[u]-sz[v];i++)
				t1[i]=t2[i]=0;
			for (int i=0;i<sz[u]-sz[v];i++){
				t1[i]=h1[i+o],t2[i]=h2[i+o];
				for (int j=o+1;j<=sz[v]&&i+o-j>=0;j++)
					t1[i]=(t1[i]-1ll*t1[i+o-j]*f[v][j])%mod,
					t2[i]=(t2[i]-1ll*t2[i+o-j]*f[v][j]-1ll*t1[i+o-j]*g[v][j])%mod;
				t1[i]=1ll*t1[i]*iv%mod,t2[i]=(t2[i]-1ll*t1[i]*g[v][o])%mod*iv%mod;
			}
			for (int i=0;i<sz[u]-sz[v];i++)
				for (int j=1;j<=sz[v];j++)
					f[u][j+1]=(f[u][j+1]+1ll*t1[i]*f[v][j]%mod*j%mod*inv[i+j])%mod,
					g[u][j+1]=(g[u][j+1]+(1ll*t2[i]*f[v][j]+1ll*t1[i]*g[v][j]+(sz[u]-sz[v]-1ll)*t1[i]%mod*f[v][j])%mod*j%mod*inv[i+j])%mod;
		}
}

void work(){
	cin>>n;
	for (int i=1;i<=n;i++)
		e[i].clear();
	for (int i=1,u,v;i<n;i++)
		cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
	dfs(1,0);
	int ans=0;
	for (int i=1;i<=n;i++)
		ans=(ans+g[1][i])%mod;
	cout<<(ans+mod)%mod<<"\n";
}

int main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout); 
	ios::sync_with_stdio(0),cin.tie(0);
	for (int i=1;i<N;i++)
		inv[i]=qpow(i,mod-2);
	cin>>c>>t;
	while (t--)
		work();
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
