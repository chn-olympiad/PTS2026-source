#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5,K=20;
int n,m,dep[N],fa[N][K],len[N],lstrk[N],rk[N],nd[N],p[N];
vector<int> G[N];
inline void dfs(int u,int fu) {
	dep[u]=dep[fu]+1,fa[u][0]=fu;
	for (int i=1;i<K;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
	for (int v:G[u])
		if (v!=fu) dfs(v,u);
}
inline int LCA(int u,int v) {
	if (dep[u]>dep[v]) swap(u,v);
	for (int i=K-1;i>=0;i--)
		if (dep[fa[v][i]]>=dep[u]) v=fa[v][i];
	if (u==v) return u;
	for (int i=K-1;i>=0;i--)
		if (fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
inline int dis(int u,int v) {return dep[u]+dep[v]-2*dep[LCA(u,v)]+1;}
vector<int> S[N];
inline void dfs1(int u,int fu) {
	int son=0;
	for (int v:G[u]) {
		if (v==fu) continue;
		dfs1(v,u); son++;
		for (int x:S[v]) S[u].push_back(x);
		S[u].push_back(v); len[u]+=(len[v]+1);
	}
	if (!son) rk[u]=1;
}
inline bool cmp(int x,int y) {return len[x]<len[y];}
inline bool cmp1(int x,int y) {return rk[x]<rk[y];}
inline bool cmp2(int x,int y) {
	int mn=min(len[x],len[y]);
	for (int i=0;i<mn;i++)
		if (rk[S[x][i]]!=rk[S[y][i]]) return rk[S[x][i]]<rk[S[y][i]];
	return len[x]>len[y];
}
inline bool eq(int x,int y) {
	if (len[x]!=len[y]) return 0;
	for (int i=0;i<len[x];i++)
		if (lstrk[S[x][i]]!=lstrk[S[y][i]]) return 0;
	return 1;
}
inline void work() {
	for (int i=1;i<=n;i++) p[i]=i;
	sort(p+1,p+n+1,cmp);
	for (int i=1;i<=n;i++) {
		nd[i]=p[i];
		if (!len[p[i]]) continue;
		sort(S[p[i]].begin(),S[p[i]].end(),cmp1);
		sort(nd+1,nd+i+1,cmp2); memcpy(lstrk,rk,sizeof(lstrk)); rk[nd[1]]=1;
		for (int j=2;j<=i;j++) {
			if (eq(nd[j-1],nd[j])) rk[nd[j]]=rk[nd[j-1]];
			else rk[nd[j]]=j;
		}
	}
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int id; cin>>id>>n; int rt,u,v;
	for (int i=1;i<n;i++) cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
	if (id==1) {
		for (int i=1;i<=n;i++)
			if ((int)G[i].size()==n-1) rt=i;
	}
	else if (id==2) dfs(1,0);
	cin>>m; int s,t,ox,oy,r;
	while (m--) {
		cin>>s>>t>>ox>>oy>>r;
		if (id==1) {
			vector<int> X,Y; X.clear(); Y.clear(); int res=0,k;
			if (s==t) ox=oy=0;
			if (ox) {
				if (s!=rt&&t!=rt) X.push_back(s),X.push_back(t),X.push_back(rt);
				else X.push_back(t),X.push_back(s);
			}
			else X.push_back(s);
			if (oy) {
				if (s!=rt&&t!=rt) Y.push_back(s),Y.push_back(t),Y.push_back(rt);
				else Y.push_back(t),Y.push_back(s);
			}
			else Y.push_back(t);
			for (int x:X) {
				for (int y:Y) {
					if (x==rt) k=(y==rt?1:2);
					else k=(x==y?1:(y==rt?2:3));
					if (k<=r) res++;
				}
			}
			cout<<res<<"\n";
		}
		else if (id==2) {
			if (!ox&&!oy) cout<<(s==t)<<"\n";
			else if (ox&&oy) cout<<dis(s,t)<<"\n";
			else cout<<"1\n";
		}
		else {
			for (int i=1;i<=n;i++) p[i]=nd[i]=len[i]=rk[i]=0,S[i].clear();
			dfs1(s,0); work();
			if (rk[t]<=r) cout<<"1\n";
			else cout<<"0\n";
		}
	}
	return 0;
}