#include <bits/stdc++.h>
using namespace std;
using ll=long long;
namespace A{
	const int maxn=1e5+5;
	int n,m,h;
	int d[maxn];
	int f(int x,int y){
		if(x==y) return 1;
		if(x==h||y==h) return 2;
		return 3;
	}
	void mymain(){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			d[u]++,d[v]++;	
		}
		h=1;
		for(int i=1;i<=n;i++) if(d[i]>1) h=i;
		cin>>m;
		while(m--){
			int u,v,o1,o2,k;
			cin>>u>>v>>o1>>o2>>k;
			vector<int> x1,x2;
			x1.push_back(u),x2.push_back(v);
			if(o1&&u!=v){
				x1.push_back(v);
				if(u!=h&&v!=h) x1.push_back(h);
			}
			if(o2&&u!=v){
				x2.push_back(u);
				if(u!=h&&v!=h) x2.push_back(h);
			}
			int ans=0;
			for(int x:x1) for(int y:x2) ans+=(f(x,y)<=k);
			cout<<ans<<'\n';
		}
	}
}
namespace B{
	const int maxn=1e5+5;
	const int H=17;
	int n,m;
	vector<int> T[maxn];
	int dep[maxn],fa[maxn][H];
	void dfs(int u,int f){
		fa[u][0]=f,dep[u]=dep[f]+1;
		for(int i=1;i<H;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
		for(int v:T[u]){
			if(v==f) continue;
			dfs(v,u);
		}
	}
	int lca(int u,int v){
		if(dep[u]<dep[v]) swap(u,v);
		for(int i=H-1;i>=0;i--) if(dep[fa[u][i]]>=dep[v]) u=fa[u][i];
		if(u==v) return u;
		for(int i=H-1;i>=0;i--) if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
		return fa[u][0]; 
	}
	int dis(int u,int v){return dep[u]+dep[v]-dep[lca(u,v)]*2;}
	void mymain(){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			T[u].push_back(v),T[v].push_back(u);
		}
		dfs(1,0);
		cin>>m;
		while(m--){
			int u,v,o1,o2,k;
			cin>>u>>v>>o1>>o2>>k;
			if(!o1&&!o2){
				cout<<(u==v)<<'\n';
				continue;
			}
			if(o1&&o2){
				cout<<dis(u,v)+1<<'\n';
				continue;
			}
			cout<<1<<'\n';
		}
	}
}
namespace C{
	const int maxn=2e3+5;
	int n,m,tot;
	vector<int> T[maxn];
	int cmp[maxn][maxn];
	int dfn[maxn],nfd[maxn],dfc;
	void dfs(int u,int f){
		dfn[u]=++dfc;
		for(int v:T[u]){
			if(v==f) continue;
			dfs(v,u);
		}
		nfd[u]=dfc;
	}
	int work(int x,int y){
		if(x==y) return 1;
		if(~cmp[x][y]) return cmp[x][y];
		vector<int> X,Y;
		for(int i=1;i<=n;i++) if(dfn[x]<dfn[i]&&dfn[i]<=nfd[x]) X.push_back(i);
		for(int i=1;i<=n;i++) if(dfn[y]<dfn[i]&&dfn[i]<=nfd[y]) Y.push_back(i);
		sort(X.begin(),X.end(),[](int u,int v){return work(u,v)==2;});
		sort(Y.begin(),Y.end(),[](int u,int v){return work(u,v)==2;});
		int len=min(X.size(),Y.size());
		for(int i=0;i<len;i++){
			if(work(X[i],Y[i])==0) return cmp[x][y]=0;
			if(work(X[i],Y[i])==2) return cmp[x][y]=2;
		}
		if(X.size()==Y.size()) return cmp[x][y]=1;
		return cmp[x][y]=(X.size()<Y.size()?0:2);
	}
	void mymain(){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			T[u].push_back(v),T[v].push_back(u);
		}
		cin>>m;
		while(m--){
			int u,v,o1,o2,k;
			cin>>u>>v>>o1>>o2>>k;
			for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) cmp[i][j]=-1;
			dfc=0;
			dfs(u,0);
			int c=1;
			for(int i=1;i<=n;i++) if(work(i,v)==2) c++;
			cout<<(c<=k)<<'\n';
		}
	}
}
int main(){
	assert(freopen("industry.in","r",stdin));
	assert(freopen("industry.out","w",stdout));
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int Typ;cin>>Typ;
	if(Typ==1) return A::mymain(),0;
	if(Typ==2) return B::mymain(),0;
	if(Typ>=5&&Typ<=8) return C::mymain(),0;
	return 0;
}