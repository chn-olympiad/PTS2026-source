#include<bits/stdc++.h>
using namespace std;

#define int long long

const int N=1e5+5;

bool st;
int c,n,deg[N],dep[N],fa[N][18],m,maxdep[N],ans[N];
vector<pair<int,int> > query[N];
struct ask{int s,t,ox,oy,r;}q[N];
int rk[N];
vector<int> g[N];
vector<int> h[N];
vector<pair<int,vector<int> > > temp;
bool cmp(pair<int,vector<int> > a,pair<int,vector<int> > b) {
	for(int i=0;i<min(a.second.size(),b.second.size());i++) {
		if(a.second[i]!=b.second[i]) return a.second[i]<b.second[i];
	}if(a.second.size()!=b.second.size()) return a.second.size()<b.second.size();
	return a.first<b.first;
}
inline void dfs(int u,int last) {
	dep[u]=dep[last]+1;maxdep[u]=dep[u];fa[u][0]=last;
	if(!(c>=5&&c<=11)) {
		for(int i=1;i<=16;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
	}
	for(int i=0;i<g[u].size();i++) {
		int v=g[u][i];
		if(v==last) continue;
		dfs(v,u);maxdep[u]=max(maxdep[v],maxdep[u]);
	}
	if(c>=5&&c<=11) {
		h[maxdep[u]-dep[u]].push_back(u);
	}
}
bool cmpp(int a,int b) {return a>b;}
inline int lca(int u,int v) {
	if(u==v) return u;
	if(dep[u]<dep[v]) swap(u,v);
	if(dep[u]!=dep[v]){
		for(int i=16;i>=0;i--) {
			if(dep[fa[u][i]]>=dep[v]) u=fa[u][i];
		}
	}if(u==v) {return u;}
	for(int i=16;i>=0;i--) {
		if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
	}return fa[u][0];
}
bool ed;

signed main() {
	freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>c;
	cin>>n;
	int rt=1;
	for(int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);deg[u]++,deg[v]++;
	}cin>>m;
	for(int i=1;i<=n;i++) if(deg[i]!=1) rt=i;
	if(!(c>=5&&c<=11)) dfs(rt,0);
	for(int i=1;i<=m;i++) {
		if(c>=5&&c<=11) {
			cin>>q[i].s>>q[i].t>>q[i].ox>>q[i].oy>>q[i].r;
			query[q[i].s].push_back({q[i].t,i});
			continue;
		}
		int S,T,OX,OY,R;
		cin>>S>>T>>OX>>OY>>R;
		if(S==T) {
			cout<<1<<'\n';
			continue;
		}
		if(R==1) {
			int x=lca(S,T);
			if(OX) {
				if(OY) {
					cout<<dep[S]+dep[T]-dep[x]*2+1<<'\n';
				}else {
					cout<<1<<'\n';
				}
			}else {
				if(OY) cout<<1<<'\n';
				else cout<<0<<'\n';
			}
			continue;
		}
		if(c==1) {
			int y=dep[S]+dep[T]-dep[lca(S,T)]*2+1;
			if(R>=3) {
				cout<<(OX?y:1)*(OY?y:1)<<'\n';
			}else if(R==2) {
				if(y==2) {cout<<(OX?y:1)*(OY?y:1)<<'\n';}
				else {
					if(OX&&!OY) cout<<2<<'\n';
					else if(OX&&OY) cout<<7<<'\n';
					else if(!OX&&OY) cout<<2<<'\n';
					else cout<<0<<'\n';
				}
			}else {
				if(!OY) cout<<0<<'\n';
				else if(OX&&OY) cout<<1<<'\n';
				else cout<<y<<'\n';
			}
			continue;
		}
	}
	if(c>=5&&c<=11) {
		for(int l=1;l<=n;l++) {
			if(!query[l].size()) continue;
			for(int i=0;i<=n;i++) h[i].clear(),rk[i]=0;
			dfs(l,0);
			int cnt=0;
			for(int i=0;i<=maxdep[l]-dep[l];i++) {
				temp.clear();
				for(int j=0;j<h[i].size();j++) {
					vector<int> newa;newa.clear();
					for(int k=0;k<g[h[i][j]].size();k++)  {
						if(g[h[i][j]][k]==fa[h[i][j]][0]) continue;
						newa.push_back(rk[g[h[i][j]][k]]);
					}sort(newa.begin(),newa.end(),cmpp);
					temp.push_back({h[i][j],newa});
				}sort(temp.begin(),temp.end(),cmp);
				for(int j=0;j<temp.size();j++) {
					if(j==0) rk[temp[j].first]=++cnt;
					else { 
						if(temp[j].second.size()==temp[j-1].second.size()) {
							bool flag=0;
							for(int k=0;k<temp[j].second.size();k++) {
								if(temp[j].second[k]!=temp[j-1].second[k]) {flag=1;break;}
							}
							if(!flag) {rk[temp[j].first]=cnt;continue;}
						}
						rk[temp[j].first]=++cnt;
					}
				}
			}
			for(int i=0;i<query[l].size();i++) {
				int id=query[l][i].second;
				int x=query[l][i].first;
				if(cnt-rk[x]+1<=q[id].r) ans[id]=1;
			}
		}
		for(int i=1;i<=m;i++) cout<<ans[i]<<'\n';
	}
	return 0;
}
