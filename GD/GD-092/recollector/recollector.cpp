#include<bits/stdc++.h>
using namespace std;
#define MAXN 5005
#define MOD 998244353
long long qpow(long long n,long long m){
	long long r=1;
	for(;m;m>>=1,n=n*n%MOD)if(m&1)r=r*n%MOD;
	return r; 
}
int n;
vector<int>e[MAXN];
int f[MAXN][MAXN];
int sz[MAXN];
int g[MAXN],h[MAXN],h2[MAXN];
int inv[MAXN*2];
long long ans=0;
void dfs(int u,int fa){
	sz[u]=1;
	for(auto v:e[u])if(v!=fa){
		dfs(v,u);
		sz[u]+=sz[v];
	}
	if(sz[u]==1){
		f[u][1]=1;
	}
	else{
		if(e[u].size()-!!fa==1){
			for(auto v:e[u])if(v!=fa){
				for(int j=0;j<=sz[v];++j){
					f[u][j+1]=f[v][j];
				}
			}
		}
		else{
			memset(g,0,sizeof(int)*(n+1));
			g[0]=1;
			int t=0;
			for(auto v:e[u])if(v!=fa){
				for(int j=0;j<=t;++j){
					for(int k=0;k<=sz[v];++k){
						h[j+k]=(h[j+k]+1ll*g[j]*f[v][k])%MOD;
					}
				}
				t+=sz[v];
				for(int j=0;j<=t;++j){
					g[j]=h[j];
					h[j]=0;
				}
			}
	//		for(int i=1)
			for(auto v:e[u])if(v!=fa){
				for(int i=0;i<=t;++i){
					h[i]=g[i];
					h2[i]=0;
				}
				int tt=0;
				while(!f[v][tt])++tt;
				int tmp=qpow(f[v][tt],MOD-2);
				for(int i=0;i<=t-sz[v];++i){
					h2[i]=1ll*h[i+tt]*tmp%MOD;
					for(int j=tt;j<=sz[v];++j){
						h[i+j]=(h[i+j]-1ll*h2[i]*f[v][j])%MOD;
						if(h[i+j]<0)h[i+j]+=MOD;
					}
				}
	//			cerr<<u<<"->"<<v<<'\n';
	//			for(int j=0;j<=t;++j)cerr<<h2[j]<<" \n"[j==t];
				for(int i=0;i<=t-sz[v];++i){
					for(int j=0;j<=sz[v];++j){
						auto w=1ll*f[v][j]*h2[i]%MOD*inv[i+j]%MOD;
						ans=(ans+1ll*i*sz[v]%MOD*w)%MOD;
						f[u][j+1]=(f[u][j+1]+1ll*j*w)%MOD;
					}
				}
				for(int i=0;i<=t;++i)h[i]=h2[i]=0;
			}
		}
	}
//	cerr<<u<<':';
//	for(int i=0;i<=sz[u];++i)cerr<<f[u][i]<<' ';
//	cerr<<'\n';
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;++i){
		e[i].clear();
		memset(f[i],0,sizeof(int)*(n+2));
	}
	for(int i=1,u,v;i<n;++i){
		cin>>u>>v;
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	ans=0;
	dfs(1,0);
	cout<<ans<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	inv[1]=1;
	for(int i=2;i<=10000;++i){
		inv[i]=1ll*(MOD-MOD/i)*inv[MOD%i]%MOD;
	}
	int c,t;cin>>c>>t;while(t--)solve();
}
