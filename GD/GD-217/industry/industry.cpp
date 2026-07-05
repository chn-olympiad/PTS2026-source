#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5,M=2010;
int FID,n,m,id[N];
vector<int>key[M];
vector<int>ld[N];
vector<int>group[N];
int s,t,ox,oy,r,rt1,rk;
int dep[N],sz[N],son[N],fa[N],top[N];
void dfs(int u){
	for(int v:ld[u]) {
		if(v==fa[u]) continue;
		fa[v]=u;
		dep[v]=dep[u]+1;
		dfs(v);
		if(sz[v]>sz[son[u]]) son[u]=v;
		sz[u]+=sz[v];
	}
	sz[u]++;
}
void dfss(int u,int t) {
	if(u==0) return ;
	top[u]=t;
	dfss(son[u],t);
	for(int v:ld[u]) {
		if(v==son[u]||v==fa[u]) continue;
		dfss(v,v);
	}
}
int lca(int x,int y) {
	int tx=top[x],ty=top[y];
	while(tx!=ty) {
		if(dep[tx]<dep[ty]) swap(tx,ty),swap(x,y);
		x=fa[tx],tx=top[x];
	}
	if(dep[x]>dep[y]) swap(x,y);
	return x;
}
void sdfs(int u) {
	dep[u]=0;
	for(int v:ld[u]) {
		if(v==fa[u]) continue;
		fa[v]=u;
		sdfs(v);
		dep[u]=max(dep[u],dep[v]+1);
	}
}
bool cmp(int x,int y) {return x>y;}
bool cmp1(int x,int y) {return key[x]>key[y];}
void nam(int rt) {
	fa[rt]=0;
	sdfs(rt);
	for(int i=0;i<n;i++) group[i].clear();
	for(int i=1;i<=n;i++) group[dep[i]].push_back(i),key[i].clear();
	rk=1;
	for(int i=0;i<n;i++) {
		for(int u:group[i]) {
			for(int v:ld[u]) {
				if(v==fa[u]) continue;
				key[u].push_back(id[v]);
			}
			sort(key[u].begin(),key[u].end(),cmp);
		}
		sort(group[i].begin(),group[i].end(),cmp1);
		rk+=group[i].size();
		int srk=rk-1;
		for(int j=0;j<group[i].size();j++) {
			if(j==0) {
				id[group[i][j]]=srk,srk--;
				continue;
			}
			int u=group[i][j],v=group[i][j-1];
			if(key[u]==key[v]) id[u]=id[v],srk--;
			else id[u]=srk,srk--;
		}
	}
	for(int i=1;i<=n;i++) id[i]=n-id[i]+1;
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>FID;
	cin>>n;
	for(int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		ld[u].push_back(v);
		ld[v].push_back(u);
	}
	for(int i=1;i<=n;i++) if(ld[i].size()==n-1) rt1=i;
	dep[1]=1;
	dfs(1);
	dfss(1,1);
	cin>>m;
	for(int i=1;i<=m;i++) {
		cin>>s>>t>>ox>>oy>>r;
		if(FID==1) {
			int L=(s!=rt1)+(t!=rt1)+1;
			if(s==t) L=1;
			if(r>=3) cout<<(ox?L:1)*(oy?L:1)<<"\n";
			else if(r==1) cout<<((ox&&oy)?L:(int)(s==t||ox||oy))<<"\n";
			else if(L<=2) cout<<(ox?L:1)*(oy?L:1)<<"\n";
			else {
				if(!ox&&!oy) cout<<0<<"\n";
				else if(ox&&oy) cout<<7<<"\n";
				else cout<<2<<"\n";
			}
		}
		else if(FID==2) {
			int gf=lca(s,t);
			int L=dep[s]+dep[t]-dep[gf]-dep[fa[gf]];
			cout<<((ox&&oy)?L:(int)(s==t||ox||oy))<<"\n";
		}
		else {
			nam(s);
			cout<<(id[t]<=r)<<"\n";
		}
	}
}

