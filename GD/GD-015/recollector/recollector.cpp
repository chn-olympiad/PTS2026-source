#include <bits/stdc++.h>
#define fo(i,l,r) for(int i(l); i<=(r); ++i)
#define fu(i,l,r) for(int i(l); i<(r); ++i)
#define fd(i,l,r) for(int i(l); i>=(r); --i)
#define eb emplace_back
#define pb push_back
#define fi first
#define se second
using namespace std;
const int N=5e3+5,P=998244353;
int n,sz[N],mn[N],mx[N],len[N];
vector<int> e[N];
int inv[N];
int f[N][N],g[N],h[N],t[N];
int w[N];
int qpow(int a,int n) {
	int x=1;
	for(; n; n>>=1,a=1ll*a*a%P) if(n&1) x=1ll*x*a%P;
	return x;
}
inline void ad(int &x,int y) { (x+=y)<P||(x-=P); }
void dfs1(int u,int p) {
	mx[u]=1,mn[u]=n+1;
	sz[u]=1;
	for(auto v : e[u]) if(v!=p) {
		dfs1(v,u);
		mx[u]=max(mx[u],mx[v]+1);
		mn[u]=min(mn[u],mn[v]+1);
		sz[u]+=sz[v];
	}
	if(mn[u]>n) mn[u]=mx[u]=1;
	len[u]=mx[u]-mn[u];
}
void dfs(int u,int p) {
	memset(f[u],0,sizeof(f[u]));
	if(mx[u]==1) {
		f[u][0]=1;
		return ;
	}
	for(auto v : e[u]) if(v!=p) dfs(v,u);
	memset(g,0,sizeof(g));
	g[0]=1;
	int siz=0,L=0;
	for(auto v : e[u]) if(v!=p) {
		fd(i,siz,0) {
			fo(j,1,len[v]) ad(g[i+j],1ll*g[i]*f[v][j]%P);
			g[i]=1ll*g[i]*f[v][0]%P;
		}
		siz+=len[v];
		L+=mn[v];
	}
	for(auto v : e[u]) if(v!=p) {
		memcpy(h,g,sizeof(h));
		int c=qpow(f[v][0],P-2);
		siz-=len[v];
		L-=mn[v];
		fo(i,0,siz) {
			int x=1ll*h[i]*c%P;
			fo(j,0,len[v]) {
				int y=1ll*x*f[v][j]%P;
				ad(h[i+j],P-y);
				y=1ll*y*(j+mn[v])%P*inv[j+mn[v]+L+i]%P;
				ad(w[v],y);
				ad(f[u][j+mn[v]+1-mn[u]],y);
			}
		}
		siz+=len[v];
		L+=mn[v];
	}
}
void dfs2(int u,int p) {
	for(auto v : e[u]) if(v!=p) {
		ad(w[v],w[u]),h[v]=h[u]+1;
		dfs2(v,u);
	}
}
void solve() {
	cin>>n;
	fo(i,1,n-1) {
		int u,v;
		cin>>u>>v;
		e[u].eb(v),e[v].eb(u);
	}
	dfs1(1,0);
	dfs(1,0);
	h[1]=0;
	dfs2(1,0);
	int ans=0;
	fo(i,1,n) ad(ans,h[i]);
	fo(i,1,n) ad(ans,P-w[i]);
	cout<<ans<<'\n';
}
void clear() {
	fo(i,1,n) e[i].clear();
	memset(w,0,sizeof(w));
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int tid,Ts;
	cin>>tid>>Ts;
	fu(i,1,N) inv[i]=qpow(i,P-2);
	while(Ts--) solve(),clear();
	return 0;
}