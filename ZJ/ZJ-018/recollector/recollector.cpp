#include <bits/stdc++.h>
using namespace std;
#define int long long
#define inf 0x3f3f3f3f3f3f3f3fll
#define For(i,l,r) for(int i=(l);i<=(r);++i)
#define Rof(i,l,r) for(int i=(l);i>=(r);--i)
namespace cjr2010{
	const int mod=998244353;
	int qpow(int a,int b){
		int c=1;
		for(;b;a=a*a%mod,b>>=1) if(b&1) c=c*a%mod;
		return c;
	}
	void ADD(int&a,int b){if((a+=b)>=mod) a-=mod;}
	const int N=5005;
	int inv[N*N];
	int n,ans;
	vector<int> e[N];
	int f[N][N],g[N],sz[N];
	int b[N],len;
	int m,p[N],q[N],mem[15][N];
	void dfs(int u,int fa){
		int son=(int)e[u].size()-(fa!=0);
		if(!son){
			sz[u]=1;
			f[u][g[u]=1]=1;
			return ;
		}
		sz[u]=1;
		for(int v:e[u]) if(v!=fa){
			dfs(v,u),sz[u]+=sz[v];
		}
		len=0;
		for(int v:e[u]) if(v!=fa){
			b[++len]=v;
		}
		p[m=0]=1,g[u]=1;
		function<void(int,int,int)> solve=[&](int d,int l,int r){
			if(l==r){
				int v=b[l];
				For(y,1,g[v]){
					int res=0;
					For(x,0,m){
						ADD(res,p[x]*inv[x+y]%mod);
					}
					res=res*f[v][y]%mod*y%mod;
					ADD(ans,(sz[u]-sz[v]-1)*res%mod);
					ADD(f[u][y+1],res);
				}
				g[u]=max(g[u],g[v]+1);
				return ;
			}
			int mid=(l+r)>>1;
			int m0=m;
			For(i,0,m) mem[d][i]=p[i];
			For(_v,l,mid){
				int v=b[_v];
				For(i,0,m) For(j,0,g[v]) ADD(q[i+j],p[i]*f[v][j]%mod);
				m+=g[v];For(i,0,m) p[i]=q[i],q[i]=0;
			}
			solve(d+1,mid+1,r);
			m=m0;
			For(i,0,m) p[i]=mem[d][i];
			For(_v,mid+1,r){
				int v=b[_v];
				For(i,0,m) For(j,0,g[v]) ADD(q[i+j],p[i]*f[v][j]%mod);
				m+=g[v];For(i,0,m) p[i]=q[i],q[i]=0;
			}
			solve(d+1,l,mid);
		};
		solve(0,1,len);
	}
	void MAIN1(){
		cin>>n;
		For(i,1,n-1){
			int u,v;cin>>u>>v;
			e[u].push_back(v),e[v].push_back(u);
		}
		dfs(1,0);
		cout<<ans<<"\n";
	}
	void _MAIN1(){
		ans=0;
		For(i,1,n) e[i].clear();
		For(i,1,n) For(j,1,g[i]) f[i][j]=0;
	}
	int SUB,T;
	void MAIN(){
		inv[1]=1;For(i,2,N-1) inv[i]=inv[mod%i]*(mod-mod/i)%mod;
		cin>>SUB>>T;
		For(_,1,T) MAIN1(),_MAIN1();
	}
}
signed main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);cjr2010::MAIN();
	return 0;
}