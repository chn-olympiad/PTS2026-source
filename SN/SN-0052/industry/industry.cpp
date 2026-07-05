#include <bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
const int N=1e5+5,M=6e3+5;
int ID,CT=1;
int n,m,f[N][20],d[N],fv[M][M],g[M][M],id[M][M],tt,p[M][M];
struct no{
	vector<int> a;
	no(){a.clear();}
} b[M];
int cmp(int x,int y){//x>y
	if(fv[x][y]!=9) return fv[x][y];
	int lx=b[x].a.size(),ly=b[y].a.size();
	for(int i=0;i<min(lx,ly);i++){
		int re=cmp(b[x].a[i],b[y].a[i]);
		if(re) return fv[x][y]=re;
	}
	if(lx==ly) return fv[x][y]=0;
	return fv[x][y]=lx<ly?-1:1;
}
int scmp(int x,int y){
	return cmp(x,y)==1;
}
vector<int> e[N];
void dfs(int z,int u,int fa){
	if(id[u][fa]){
		p[z][u]=id[u][fa];
		for(int v:e[u]) if(v!=fa) dfs(z,v,u);
		return;
	}
	p[z][u]=id[u][fa]=++tt;
	for(int v:e[u]) if(v!=fa){
		dfs(z,v,u);
		b[id[u][fa]].a.pb(id[v][u]);
	}
	sort(b[id[u][fa]].a.begin(),b[id[u][fa]].a.end(),scmp);
}
void dfss(int u,int fa){
	d[u]=d[fa]+1;
	f[u][0]=fa;
	for(int i=0;i<19;i++) f[u][i+1]=f[f[u][i]][i];
	for(int v:e[u]) if(v!=fa) dfss(v,u);
}
int lca(int u,int v){
	if(d[u]>d[v]) swap(u,v);
	for(int i=19;~i;i--) if(d[f[v][i]]>=d[u]) v=f[v][i];
	if(u==v) return u;
	for(int i=19;~i;i--) if(f[u][i]!=f[v][i]) u=f[u][i],v=f[v][i];
	return f[u][0];
}
void sol(){
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].pb(v);
		e[v].pb(u);
	}
	cin>>m;
	if(ID==1){
		int po=0;
		for(int i=1;i<=n;i++) if(e[i].size()==n-1) po=i;
		for(int _=1,s,t,r,ox,oy;_<=m;_++){
			cin>>s>>t>>ox>>oy>>r;
			vector<int> ss,tt;
			ss.clear(),tt.clear();
			if(ox){
				ss.pb(s);
				if(s!=t){
					ss.pb(t);
					if(s!=po&&t!=po) ss.pb(po);
				}
			}
			else ss.pb(s);
			if(oy){
				tt.pb(t);
				if(s!=t){
					tt.pb(s);
					if(s!=po&&t!=po) tt.pb(po);
				}
			}
			else tt.pb(t);
			int re=0;
			for(int i:ss) for(int j:tt){
				if(i==po){
					if(j==po) re++;
					else if(r>=2) re++;
				}
				else{
					if(j==i) re++;
					else if(j==po){
						if(r>=2) re++;
					}
					else if(r>=3) re++;
				}
			}
			cout<<re<<endl;
		}
		return;
	}
	if(ID==2){
		dfss(1,0);
		for(int _=1,s,t,ox,oy,r;_<=m;_++){
			cin>>s>>t>>ox>>oy>>r;
			if(ox&&oy){
				int l=lca(s,t);
				cout<<d[s]+d[t]-d[l]-d[l]+1<<endl;
			}
			else cout<<1<<endl;
		}
		return;
	}
	for(int i=1;i<M;i++) for(int j=1;j<M;j++) fv[i][j]=9;
	for(int i=1;i<=n;i++){
		dfs(i,i,0);
		for(int j=1;j<=n;j++) g[i][j]=j;
		sort(g[i]+1,g[i]+n+1,[&](int x,int y){return scmp(p[i][x],p[i][y]);});
	}
	for(int _=1,s,t,ox,oy,r;_<=m;_++){
		cin>>s>>t>>ox>>oy>>r;
		int re=0;
		for(int i=1;i<=r;i++) if(g[s][i]==t) re=1;
		for(int i=r+1;i<=n;i++) if(g[s][i]==t&&!cmp(p[s][t],p[s][g[s][r]])) re=1;
		cout<<re<<endl;
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>ID;
//	cin>>CT;
	while(CT--) sol();
}
