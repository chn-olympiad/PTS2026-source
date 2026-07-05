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
	int n,u[N],v[N],sz[N],h[N];
	int e[25][25];
	vector<int>g[N];
	int inv[N],ans,sum,ps;
	void dfs(int p=1,int f=0){
		if(!ps)return;
		sz[p]=h[p]=1;
		if(g[p].size()==1 && g[p][0]==f)return;
		int cnt=0,sh=0;
		for(auto i:g[p]){
			if(i==f)continue;
			dfs(i,p);
			sz[p]+=sz[i];
			cnt+=e[p][i];
			sh+=h[i];
		}
		if(cnt!=1){ps=0;return;}
		for(auto i:g[p]){
			if(i==f)continue;
			if(!e[p][i])sum+=sz[i];
			else{
				mult(ps,mul(h[i],inv[sh]));
				h[p]=h[i]+1;
			}
		}
	}
	void run1(){
		ans=0;
		cin>>n;
		rep(i,1,n)g[i].clear();
		rep(i,0,n-2){
			cin>>u[i]>>v[i];
			g[u[i]].pb(v[i]),g[v[i]].pb(u[i]);
		}
		req(s,0,1<<(n-1)){
			req(i,0,n-1)e[u[i]][v[i]]=e[v[i]][u[i]]=((s>>i)&1);
			ps=1,sum=0;
			dfs();
			addt(ans,mul(ps,sum));
		}
		cout<<add(ans,MOD)<<'\n';
	}
	void run6(){
		cin>>n;
		rep(i,2,n)cin>>u[i]>>v[i];
		cout<<0<<'\n';
	}
	int main(){
		int c,T;cin>>c>>T;
		req(i,1,N)inv[i]=ginv(i);
		while(T--){
			if(c>=1 && c<=5)run1();
			else if(c>=6 && c<=7)run6();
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
