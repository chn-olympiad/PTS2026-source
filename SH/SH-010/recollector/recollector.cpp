#include <bits/stdc++.h>
using namespace std;

using ui = unsigned;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define per(i,l,r) for(int i=(l);i>=(r);--i)
#define repn(i,n) for(int i=0;i<(n);++i)
#define sizc(x) ((int)(x).size())
#define allc(x) (x).begin(),(x).end()
#define fir first
#define sec second

bool Mst;

constexpr int N = 5005, mod = 998244353;

int tc;
int n;
vector<int> G[N];
ll ans;
ll inv[N];

int d[N],sz[N];
ll f[N][N],g[N][N];
ll h[N],hh[N],E[N];
void dfs(int u,int fa){
	d[u]=d[fa]+1;
	vector<int> son;
	for(auto v:G[u])if(v!=fa)son.push_back(v);
	if(son.empty()){
		f[u][1]=sz[u]=1;
		return;
	}
	ll *lst=E;
	for(auto v:son){
		dfs(v,u);
		per(i,sz[u],0){
			rep(j,0,sz[v])(g[v][i+j]+=lst[i]*f[v][j])%=mod;
		}
		sz[u]+=sz[v];lst=g[v];
	}
	int t=sz[u]++;
	h[0]=0;
	rep(i,1,t)h[i]=inv[i];
	per(_,sizc(son)-1,0){
		int v=son[_];
		if(_)lst=g[son[_-1]];
		else lst=E;
		t-=sz[v];
		rep(i,0,t)hh[i]=0;
		rep(i,0,t)rep(j,0,sz[v])if(f[v][j]){
			ll p=h[i+j]*f[v][j]%mod;
			ll pp=lst[i]*p%mod*j%mod;
			(f[u][j+1]+=pp)%=mod;
			(ans+=pp*sz[v])%=mod;
			(hh[i]+=p)%=mod;
		}
		rep(i,0,t)h[i]=hh[i];
	}
}

void solve(){
	cin>>n;
	rep(i,1,n)G[i].clear();
	rep(i,2,n){
		int u,v;cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	inv[1]=1;rep(i,2,n)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	memset(f,0,sizeof(f));
	memset(g,0,sizeof(g));
	rep(i,1,n)sz[i]=0;
	ans=0;E[0]=1;
	dfs(1,0);
	ll tot=0;rep(i,1,n)tot+=d[i]-1;
	cout<<(tot+mod-ans)%mod<<'\n';
}

bool Med;
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);

	int T;
	cin>>tc>>T;
	while(T--)solve();
}