#include <bits/stdc++.h>
#define fo(i,l,r) for(int i(l); i<=(r); ++i)
#define fu(i,l,r) for(int i(l); i<(r); ++i)
#define fd(i,l,r) for(int i(l); i>=(r); --i)
#define eb emplace_back
using namespace std;
const int N=1e5+5;
int tid,n,m,fa[N],dep[N];
vector<int> e[N];
vector<int> get(int x,int y,int t) {
	if(!t) return {x};
	vector<int> res;
	while(x!=y) {
		if(dep[x]>dep[y]) swap(x,y);
		res.eb(y);
		y=fa[y];
	}
	res.eb(x);
	return res;
}
namespace Sub1 {
	const int N=2e3+5;
	string f[N];
	int a[N][N],b[N];
	void dfs(int u,int p) {
		vector<string> t;
		for(auto v : e[u]) if(v!=p) {
			dfs(v,u);
			t.eb(f[v]);
		}
		sort(t.rbegin(),t.rend());
		f[u]="1";
		for(const auto &i : t) f[u]+=i;
		f[u]+='0';
	}
	void solve() {
		fo(i,1,n) {
			dfs(i,0);
			fo(j,1,n) b[j]=j;
			stable_sort(b+1,b+n+1,[](auto x,auto y) { return f[x]>f[y]; });
			int k=0;
			fo(j,1,n) a[i][b[j]]=j>1&&f[b[j]]==f[b[j-1]]?k:(k=j);
		}
		cin>>m;
		fo(ii,1,m) {
			int s,t,x,y,r;
			cin>>s>>t>>x>>y>>r;
			vector<int> S=get(s,t,x),T=get(t,s,y);
			int ans=0;
			for(auto i : S) for(auto j : T) if(a[i][j]<=r) ++ans;
			cout<<ans<<'\n';
		}
	}
}
namespace SubA {
	int rt;
	int calc(int x,int y) {
		if(x==y) return 1;
		if(x==rt||y==rt) return 2;
		return 3;
	}
	void solve() {
		rt=-1;
		fo(i,1,n) if(e[i].size()==n-1) rt=i;
		cin>>m;
		fo(ii,1,m) {
			int s,t,x,y,r;
			cin>>s>>t>>x>>y>>r;
			vector<int> S=get(s,t,x),T=get(t,s,y);
			int ans=0;
			for(auto i : S) for(auto j : T) if(calc(i,j)<=r) ++ans;
			cout<<ans<<'\n';
		}
	}
}
namespace Sub2 {
	int calc(int x,int y) {
		if(x==y) return 1;
		return 2;
	}
	void init() {
		
	}
	void solve() {
		cin>>m;
		if(tid>2) init();
		fo(ii,1,m) {
			int s,t,x,y,r;
			cin>>s>>t>>x>>y>>r;
			vector<int> S=get(s,t,x),T=get(t,s,y);
			int ans=0;
			if(r==1&&(x||y)) ans=min(S.size(),T.size());
			else {
				for(auto i : S) for(auto j : T) if(calc(i,j)<=r) ++ans;
			}
			cout<<ans<<'\n';
		}
	}
}
void dfs(int u,int p) {
	fa[u]=p;
	for(auto v : e[u]) if(v!=p) {
		dep[v]=dep[u]+1;
		dfs(v,u);
	}
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>tid>>n;
	fo(i,1,n-1) {
		int u,v;
		cin>>u>>v;
		e[u].eb(v);
		e[v].eb(u);
	}
	dfs(1,0);
	if(tid==1) {
		SubA::solve();
		return 0;
	}
	if(2<=tid&&tid<=4) {
		Sub2::solve();
		return 0;
	}
	if(5<=tid&&tid<=8) {
		Sub1::solve();
		return 0;
	}
	return 0;
}