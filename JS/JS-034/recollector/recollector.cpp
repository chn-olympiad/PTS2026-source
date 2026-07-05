#include <bits/stdc++.h>
using namespace std;
#define test(x) cerr << "Test: " << (x) << '\n';
#define eb emplace_back
const int N=5019,mod=998244353;
#define ll long long
void add(int &x,int y) {
	if ((x+=y)>=mod) x-=mod;
}
int ksm(int a,int b) {
	int res=1;
	while (b) {
		if (b&1) res=1LL*a*res%mod;
		b>>=1; a=1LL*a*a%mod;
	} return res;
}
int n, ans, siz[N], f[N][N], inv[N], tmp[N], tot[N];
vector<int> G[N];
void dfs(int u,int fa) {
	f[u][0]=1; int sum=0; tot[u]=0; siz[u]=0;
	for (int v:G[u]) if (v^fa) {
		dfs(v,u);
		for (int i=0;i<=siz[u]+siz[v];++i) tmp[i]=0;
		for (int i=0;i<=siz[u];++i) for (int j=0;j<=siz[v];++j) {
			add(tmp[j],1LL*j*f[u][i]%mod*f[v][j]%mod);
			add(tmp[i],1LL*i*f[u][i]%mod*f[v][j]%mod);
		}
		for (int j=0;j<=siz[v];++j) add(sum,1LL*inv[v]*f[v][j]%mod*j%mod);
		for (int i=0;i<=siz[u]+siz[v];++i) f[u][i]=tmp[i];
		siz[u]+=siz[v];
	}
	sum=ksm(sum,mod-2); // test(sum);
	for (int v:G[u]) if (v^fa) {
		for (int j=0;j<=siz[v];++j) add(ans,1LL*(mod+1-1LL%mod*j%mod*sum%mod)*siz[v]%mod*f[v][j]%mod*inv[v]%mod);
	} // test(ans);
	for (int i=siz[u];~i;--i) f[u][i+1]=f[u][i], add(tot[u],f[u][i]);
	inv[u]=ksm(tot[u],mod-2);
	++siz[u]; f[u][0]=0;

}
void solve() {
	memset(f,0,sizeof f);
	scanf("%d",&n);
	for (int i=1,u,v;i<n;++i) {
		scanf("%d%d",&u,&v); G[u].eb(v); G[v].eb(u);
	}
	dfs(1,0);
	printf("%d\n",ans);
	for (int i=1;i<=n;++i) G[i].clear();
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int tc,t; scanf("%d%d",&tc,&t);
	while (t--) {
		solve();
	}
	return 0;
}