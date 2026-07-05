#include<iostream>
#include<algorithm>
#include<queue>
auto III=freopen("recollector.in","r",stdin);
auto OOO=freopen("recollector.out","w",stdout);
auto SSS=std::cin.tie(0)->sync_with_stdio(0);
#define LL long long
#define vec vector
#define pb push_back
#define SIZ(x) (x).size()
#define ALL(x) begin(x), end(x)
#define RNG(x,l,r) &(x)[l], 1 + &(x)[r]
#define rep(i,l,r) for(int i=(l), i##_=(r); i<=i##_; i++)
#define per(i,l,r) for(int i=(l), i##_=(r); i>=i##_; i--)
using namespace std;

constexpr int N=5000+5, P=998244353;
#define pl(x,y) (((x)+=(y))>=P ? (x)-=P : (x))
inline int fpw(int a,int b,int r=1){for(;b;b>>=1,a=1LL*a*a%P)if(b&1)r=1LL*r*a%P;return r;}
int n,ans;
vec<int> G[N];

void clear(){
	ans=0;
	rep(i,0,n+3) auto _=move(G[i]);
}

int fac[N],ifac[N],inv[N];
void init(int n=5000){
	fac[0]=1; rep(i,1,n) fac[i] = 1LL * fac[i-1] * i % P;
	ifac[n]=fpw(fac[n],P-2); per(i,n,1) ifac[i-1] = 1LL * ifac[i] * i % P;
	rep(i,1,n) inv[i] = 1LL * ifac[i] * fac[i-1] % P;	
}

namespace n3{

int siz[N],dep[N];
int f[N][N];

void dfs(int u,int frm){
	dep[u]=dep[frm]+1, siz[u]=1;
	vec<vec<int>> g(SIZ(G[u])+5), h(SIZ(G[u])+5);
	g[0].resize(5);
	g[0][0]=1;
	int c=0;
	for(auto v:G[u]) if(v!=frm){
		dfs(v,u);
		g[++c].resize(siz[u]+siz[v]+5);
		rep(i,0,siz[u]){
			rep(j,0,siz[v]){
				pl(g[c][i+j], 1LL * g[c-1][i] * f[v][j] % P);
				// cout<<c<<' '<<i+j<<' '<<g[c][i+j]<<' '<<j<<' '<<f[v][j]<<endl;
			}
		}
		siz[u]+=siz[v];
	}
	fill(RNG(f[u],0,siz[u]+3),0);
	if(SIZ(G[u])==1) f[u][1]=1;
	h[++c].resize(5);
	h[c][0]=1;
	reverse(ALL(G[u]));
	int su=0;
	for(auto v:G[u]) if(v!=frm){
		h[--c].resize(su+siz[v]+5);
		rep(i,0,su){
			rep(j,0,siz[v]){
				pl(h[c][i+j], 1LL * h[c+1][i] * f[v][j] % P);
			}
		}

		int lst=siz[u]-su-siz[v];
		vec<int> t(siz[u]+5);
		rep(i,0,lst){
			rep(j,0,su){
				pl(t[i+j], 1LL * g[c-1][i] * h[c+1][j] % P);
			}
		}
		// cout<<c<<' '<<u<<' '<<v<<" | ";rep(i,0,siz[u]) cout<<t[i]<<' ';cout<<endl;
		rep(i,0,siz[u]-siz[v]){
			rep(j,0,siz[v]){
				pl(ans, 1LL * t[i] * f[v][j] % P * j % P * inv[i+j] % P * siz[v] % P);
				// cout<<"ans "<<v<<' '<<i<<' '<<j<<' '<<t[i]<<' '<<f[v][j]<<' '<<1LL * t[i] * f[v][j] % P * j % P * inv[i+j] % P * siz[v] % P<<endl;
			}
		}

		rep(i,0,siz[u]-siz[v]){
			rep(j,0,siz[v]){
				pl(f[u][j+1], 1LL * t[i] * f[v][j] % P * j % P * inv[i+j] % P);
				// cout<<v<<' '<<i<<' '<<j<<' '<<t[i]<<' '<<f[v][j]<<' '<<1LL * t[i] * f[v][j] % P * j % P * inv[i+j] % P<<endl;
			}
		}

		su+=siz[v];
	}
	// cout<<u<<": ";rep(i,0,siz[u]) cout<<f[u][i]<<' ';cout<<endl;
}

void main(){
	dfs(1,0);
	// cout<<ans<<'\n';
	rep(i,1,n){
		pl(ans, P-(dep[i]-1));
	}
	cout<<(P-ans)%P<<'\n';
}
}

signed main(){
	init();
	signed tid,cse; for(cin>>tid>>cse; cse--; clear()){
		cin>>n;
		rep(i,2,n){
			int u,v; cin>>u>>v;
			G[u].pb(v), G[v].pb(u);
		}
		n3::main();
	}
}
