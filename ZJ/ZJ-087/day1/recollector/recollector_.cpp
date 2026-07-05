#include <bits/stdc++.h>
using namespace std;

namespace zyc{
	#define rep(i,l,r) for(int i=(l);i<=(r);i++)
	#define req(i,l,r) for(int i=(l);i< (r);i++)
	#define per(i,r,l) for(int i=(r);i>=(l);i--)
	#define pb push_back
	typedef long long ll;
	const int N=5e3+5,MOD=998244353;
	inline int  add (int  a,int b){return (a+b)%MOD;}
	inline void addt(int &a,int b){a=(a+b)%MOD;}
	inline int  mul (int  a,int b){return 1ll*a*b%MOD;}
	inline void mult(int &a,int b){a=1ll*a*b%MOD;}
	inline int ginv(int a,int p=MOD-2,int ans=1){
		for(;p;p>>=1,mult(a,a))if(p&1)mult(ans,a);
		return ans;
	}
	int n,u,v,sz[N],hs[N][N],h[N][N],ls[N][N],l[N][N];
	vector<int>g[N];
	int inv[N];
	void dfs(int p=1,int f=0){
		sz[p]=1;
		hs[p][0]=1;
		h[p][1]=1;
		for(auto i:g[p]){
			if(i==f)continue;
			dfs(i,p);
			sz[p]+=sz[i];
			per(j,n,1){
				rep(k,1,j){
					addt(hs[p][j],mul(hs[p][j-k],h[i][k]));
				}
			}
			per(j,n,1){
				rep(k,1,j){
					addt(ls[p][j],mul(ls[p][j-k],l[i][k]));
				}
			}
		}
	}
	void run(){
		cin>>n;
		rep(i,1,n)g[i].clear();
		memset(hs,0,sizeof hs);
		memset(h ,0,sizeof h );
		memset(ls,0,sizeof ls);
		memset(l ,0,sizeof l );
		rep(i,2,n){
			cin>>u>>v;
			g[u].pb(v),g[v].pb(u);
		}
		dfs();
		
	}
	int main(){
		int c,T;cin>>c>>T;
		req(i,1,N)inv[i]=ginv(i);
		while(T--){
			run();
		}
		return 0;
	}
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	zyc::main();
	
	return 0;
}
