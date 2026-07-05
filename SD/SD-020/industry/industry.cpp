#include<bits/stdc++.h>
using namespace std;
namespace lkwbian{
int cas,n,m;
namespace sub1{
	const int N=100005;
	int deg[N];
	int rt;
	inline int grk(int a,int b){
		if(a==rt)return b==rt?1:2;
		if(b==a)return 1;
		if(b==rt)return 2;
		return 3;
	}
	#define pb emplace_back
	void solve(){
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			deg[u]++,deg[v]++;
		}
		rt=(max_element(deg+1,deg+n+1)-deg);
//		cout<<rt<<'\n';
		cin>>m;
//		m=1;
		while(m--){
			int s,t,op,rp,r;
			cin>>s>>t>>op>>rp>>r;
			vector<int>X,Y;
			X.pb(s),Y.pb(t);
			if(op and s!=t){
				X.pb(t);
				if(s!=rt and t!=rt)X.pb(rt);
			}
			if(rp and s!=t){
				Y.pb(s);
				if(s!=rt and t!=rt)Y.pb(rt);
			}
			int ans=0;
			for(int a:X)
				for(int b:Y)
					ans+=(grk(a,b)<=r);
//			for(int i:X)cout<<i<<' ';
//			cout<<'\n';
//			for(int j:Y)cout<<j<<' ';
//			cout<<'\n';
			cout<<ans<<'\n';
		}
	}
}
namespace sub2{
	const int N=100005;
	#define pb emplace_back
	vector<int>vc[N];
	int dep[N];
	int f[N][19];
	void dfs(int x,int fa){
		dep[x]=dep[fa]+1;
		f[x][0]=fa;
		for(int i=1;i<=17;i++)f[x][i]=f[f[x][i-1]][i-1];
		for(int e:vc[x]){
			if(e^fa)dfs(e,x);
		}
	}
	int lca(int x,int y){
		if(dep[x]<dep[y])swap(x,y);
		for(int i=17;~i;--i)
			if(dep[f[x][i]]>=dep[y])x=f[x][i];
		if(x==y)return x;
		for(int i=17;~i;--i)
			if(f[x][i]^f[y][i])x=f[x][i],y=f[y][i];
		return f[x][0];
	}
	void solve(){
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			vc[u].pb(v),vc[v].pb(u);
		}
		dfs(1,0);
		cin>>m;
		while(m--){
			int s,t,op,rp,r;
			cin>>s>>t>>op>>rp>>r;
			int kkk=lca(s,t);
			int ans=0;
			if(!op and !rp)ans=(s==t);
			if(op and rp)ans=dep[s]+dep[t]-dep[kkk]-dep[kkk]+1;
			if(op+rp==1)ans=1;
			cout<<ans<<'\n';
		}
	}
}
void Main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(0);
	cin>>cas>>n;
	if(cas==1)
		sub1::solve();
	else
		sub2::solve();
}

}
signed main(){
	lkwbian::Main();
	return 0;
} 
