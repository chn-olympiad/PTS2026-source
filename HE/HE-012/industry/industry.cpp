#include<bits/stdc++.h>
using namespace std;
int c,n,m,x,y,opx,opy,r;
vector<int> v[100005];
namespace sub1{
	int rt;
	int f(int x,int y){
		if(x==y) return 1;
		if(x==rt){
			if(y==rt) return 1;
			else return 2;
		}else{
			if(y==rt) return 2;
			else return 3;
		}
	} 
	vector<int> get(int x,int y){
		vector<int> v;
		if(x==y) v.push_back(x);
		else if(x==rt || y==rt) v.push_back(x),v.push_back(y);
		else v.push_back(x),v.push_back(y),v.push_back(rt);
		return v;
	}
	void solve(){
		for(int i=1;i<=n;i++) if(v[i].size()>1) rt=i;
		vector<int> vx,vy;
		cin>>m;
		for(int i=1;i<=m;i++){
			vx.clear(),vy.clear();
			cin>>x>>y>>opx>>opy>>r;
			if(opx==0) vx.push_back(x);
			else vx=get(x,y);
			if(opy==0) vy.push_back(y);
			else vy=get(x,y);
			int ans=0;
			for(int x:vx) for(int y:vy) if(f(x,y)<=r) ans++;
			cout<<ans<<'\n';
		} 
	}
}
namespace sub2{
	int dep[100005],f[100005][21];
	void dfs(int x,int fa){
		dep[x]=dep[fa]+1;
		f[x][0]=fa;
		for(int i=1;i<=__lg(n);i++) f[x][i]=f[f[x][i-1]][i-1];
		for(int y:v[x]){
			if(y==fa) continue;
			dfs(y,x);
		}
	}
	int lca(int x,int y){
		if(dep[x]<dep[y]) swap(x,y);
		for(int i=__lg(n);i>=0;i--) if(f[x][i] && dep[f[x][i]]>=dep[y]) x=f[x][i];
		if(x==y) return x;
		for(int i=__lg(n);i>=0;i--) if(f[x][i] && f[y][i] && f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
		return f[x][0];
	}
	void solve(){
		dfs(1,0);
		cin>>m;
		for(int i=1;i<=m;i++){
			cin>>x>>y>>opx>>opy>>r;
			if(opx==0 && opy==0) cout<<(x==y)<<'\n';
			else if(opx==1 && opy==1) cout<<dep[x]+dep[y]-2*dep[lca(x,y)]+1<<'\n';
			else cout<<1<<'\n';
		}
	} 
}
namespace sub3{
	vector<int> g[100005];
	bool cmp(int x,int y){
		if(!g[x].size()) return false;
		if(!g[y].size()) return true;
		int len=min(g[x].size(),g[y].size());
		for(int i=0;i<len;i++){
			if(cmp(g[x][i],g[y][i])) return true;
			if(cmp(g[y][i],g[x][i])) return false;
		}
		return g[x].size()>g[y].size();
	}
	void dfs(int x,int fa){
		g[x].clear();
		for(int y:v[x]){
			if(y==fa) continue;
			dfs(y,x);
			g[x].push_back(y);
		}
		sort(g[x].begin(),g[x].end(),cmp);
	}
	int f(int x,int y){
		dfs(x,0);
		int ans=0;
		for(int i=1;i<=n;i++) if(cmp(i,y)) ans++;
		return ans+1;
	}
	void solve(){
		cin>>m;
		for(int i=1;i<=m;i++){
			cin>>x>>y>>opx>>opy>>r;
			cout<<(f(x,y)<=r)<<'\n';
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++) cin>>x>>y,v[x].push_back(y),v[y].push_back(x);
	if(c==1) sub1::solve();
	else if(c==2) sub2::solve();
	else sub3::solve();
	return 0;
}
