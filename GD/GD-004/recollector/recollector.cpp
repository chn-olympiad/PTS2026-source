#include <bits/stdc++.h>
using namespace std;

#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define mkp make_pair
#define rep(i,l,r) for(int i=l;i<=r;++i)
#define per(i,r,l) for(int i=r;i>=l;--i)

bool MemoryST;

const int N=5010;
const int mod=998244353;

int ans;
int n, f[N][N], sz[N], dp[N], iv[N], dpg[N];
vi e[N];

void init(int n) {
	iv[1]=1;
	rep(i,2,n) iv[i]=1ll*(mod-mod/i)*iv[mod%i]%mod;
}

int ksm(int x, int y = mod-2) {
	int res=1;
	while(y) {
		if(y&1)res=1ll*res*x%mod;
		x=1ll*x*x%mod;y>>=1; 
	}
	return res;
}

void dfs(int u, int fa) {
	sz[u]=1;
	rep(i,1,n) f[u][i]=0;
	for (auto v : e[u]) if (v != fa) dfs(v,u), sz[u]+=sz[v];
	rep(i,0,sz[u]) dp[i]=0;
	sz[u]=1; dp[0]=1;
	for (auto v : e[u]) if (v != fa) {
		rep(i,0,sz[u]+sz[v]) dpg[i]=0;
		per(i,sz[u],0)
			per(j,sz[v],0)
				dpg[i+j]=(dpg[i+j]+1ll*dp[i]*f[v][j]%mod)%mod;
		rep(i,0,sz[u]+sz[v]) dp[i]=dpg[i];
		sz[u]+=sz[v];
	}
	for (auto v : e[u]) if (v != fa) {
		int k=sz[u]-sz[v], l=0;
		while(l<sz[v] && !f[v][l]) ++l;
		rep(i,0,sz[u]) dpg[i]=0;
		rep(i,l,l+k) dpg[i-l]=dp[i];
		int inv=ksm(f[v][l]);
		rep(i,0,k) {
			rep(j,1,sz[v]-l) if(i-j>=0) dpg[i]=(dpg[i]+mod-1ll*dpg[i-j]*f[v][j+l]%mod)%mod;
			dpg[i] = 1ll * dpg[i] * inv % mod;
		}
		rep(i,1,sz[v]) 
			rep(j,0,k)
				ans=(ans+1ll*i*iv[i+j] % mod * f[v][i] % mod * dpg[j] % mod * (sz[u]-sz[v]-1) % mod) % mod,
				 f[u][i]=(f[u][i]+1ll*1ll*i*iv[i+j] % mod * f[v][i] % mod * dpg[j] % mod)%mod;
	}
	per(i,sz[u],1) f[u][i]=f[u][i-1]; 
	f[u][0]=0;
	if(sz[u]==1) f[u][1]=1;
}

void Mainsolve() {
	cin>>n; init(n);
	rep(i,1,n) e[i].clear();
	rep(i,1,n-1){
		int u,v;cin>>u>>v; e[u].pb(v); e[v].pb(u);
	}
	ans = 0;
	dfs(1,0);
	cout << ans << "\n";
}

bool MemoryED;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	
	cerr << fixed << setprecision(6) << (&MemoryST-&MemoryED)/1024.0/1024.0 << "\n";
	
	int c,T=1;cin>>c>>T;
	while(T--) Mainsolve();
	
	cerr << "\n" << 1e3*clock() / CLOCKS_PER_SEC << "ms\n"; 
}
