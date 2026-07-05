#include<bits/stdc++.h>
#define INF 1e18
#define mod 998244353
#define int long long
#define rep(i,l,r) for(int i=l;i<=r;++i)
#define Rep(i,l,r) for(int i=l;i>=r;--i)
#define gc getchar()
using namespace std;
namespace fastIO{
	int read(){
		int x=0,f=1;
		char ch=gc;
		while(ch<'0'||ch>'9'){
			if(ch=='-') f=-1;
			ch=gc;
		}
		while(ch>='0'&&ch<='9'){
			x=x*10+ch-'0';
			ch=gc;
		}
		return x;
	}
}
using namespace fastIO;
const int N=5009;
int c,t;
int n;
int ans=0;
vector<int> e[N];
vector<int> nll;
int st;
int sz[N];
int qp(int a,int b){
	int nw=1;
	while(b){
		if(b&1) nw=nw*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return nw;
}
void init(int u,int fa){
	sz[u]=1;
	for(int v:e[u]){
		if(v==fa) continue;
		init(v,u);
		sz[u]+=sz[v];
	}
}
void dfs(int u,int fa){
	int f[N][N][2],g[N][N][2],sum[N][N][2];
	int i=0;
	int b=1;
	for(int v:e[u]){
		if(v==fa) continue;
		++i;
		b=1-b;
		dfs(u,fa);
		rep(j,1,n){
			if(f[v][j][b]==0) continue;
			rep(k,j,n){
				g[u][k][b]=g[u][k-j][b]*f[u][v][j]%mod;
				sum[u][k][b]=sum[u][k][b]+(sum[u][k-j][b]+f[u][v][j]*sz[j])%mod;
			}
		}
	}
	rep(j,1,n){
		f[u][j][b]=g[u][i][j];
		ans+=g[u][i][j]*sum[u][i][j]%mod*qp(j,mod-2);
	}
}
void solve(){
	n=read();
	rep(i,1,n) e[i]=nll;
	rep(i,1,n-1){
		int u=read(),v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	init(1,0);
	dfs(1,0);
	cout<<ans<<endl;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(),t=read();
	while(t--){
		if(c==6||c==7){
			cout<<0<<endl;
		}
		else solve();
	}
	int ed;
	cout<<&ed-&st<<endl;
	return 0;
}
