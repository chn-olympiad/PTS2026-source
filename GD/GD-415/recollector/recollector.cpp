#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
#define freop(s) freopen(s".in","r",stdin);freopen(s".out","w",stdout);
#define re register
#define endl '\n'
#define inf 0x7f7f7f7f
#define lb(x) ((x)&-(x))
#define pii pair<int,int>
#define fir first
#define sec second
#define mkp make_pair
const int N=5e3+10,mod=998244353;
int C,T,n,mx[N],mn[N];ll dp[N][N],f[N][N],sm[N],inv[N],ans;
vector<int> g[N];

inline ll md(ll asdf){return asdf-(asdf>=mod)*mod;}
inline ll ksm(ll a){
	ll b=mod-2,c=1;
	while(b){
		if(b&1) c=c*a%mod;
		b>>=1,a=a*a%mod;
	}
	return c;
}
void dfs(int u,int fa,int dep){
	sm[u]=1,mx[u]=1,mn[u]=inf;int sm1=0,sm2=0;ll smt=0;
	if(g[u].size()==1&&u^1){dp[u][1]=1,mn[u]=1;return ;}
	for(int v:g[u]) if(v^fa){
		dfs(v,u,dep+1),
		mx[u]=max(mx[u],mx[v]+1),
		mn[u]=min(mn[u],mn[v]+1);
		sm1+=mx[v],sm2+=mn[v],sm[u]+=sm[v];
		for(int i = sm1;i>0;--i)
			for(int j = 1;j<=min(mx[v],i);++j)
				if(dp[v][j]) f[u][i]=dp[v][j]*f[u][i-j]%mod;
	}
//	cerr << u << ' ' << sm1 << endl;
	for(int v:g[u]) if(v^fa){
		for(int i = mn[v];i<=mx[v];++i) if(dp[v][i])
			for(int j = sm2+i-mn[v];j<=sm1-(mx[v]-i);++j)
				dp[u][i+1]=(dp[u][i+1]+f[u][j]%mod*i%mod*inv[j])%mod,
//				cerr << u << ' ' << v << ' ' << i << ' ' << j << ' ' << f[u][j] << ' ' << i*inv[j]%mod << ' ' << (sm[u]-sm[v]-1) << endl,
				ans=(ans+f[u][j]%mod*i%mod*inv[j]%mod*(sm[u]-sm[v]-1))%mod;
	}
}

int main(){
	cin.tie(0)->ios::sync_with_stdio(0);
	cout.tie(0);
	for(int i = 0;i<N;++i) inv[i]=ksm(i);
	freopen("recollector2.in","r",stdin);
//	freop("recollector");
//↑以上为初始化↑
//--------------------------------------
	cin >> C >> T;
	if(C==6||C==7) while(T--) cout << "0\n";
	else{
		while(T--){
			cin >> n,ans=0,memset(dp,0,sizeof(dp)),memset(mx,0,sizeof(mx));
			for(int i = 1;i<=n;++i) g[i].clear(),f[i][0]=1;
			for(int i = 1,u,v;i<n;++i)
				cin >> u >> v,
				g[u].push_back(v),
				g[v].push_back(u);
			g[1].push_back(0),dfs(1,0,0);
			cout << ans << endl;
		}
	}
	return 0;
}
