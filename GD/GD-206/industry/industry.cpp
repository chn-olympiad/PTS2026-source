#include<bits/stdc++.h>
#define ll long long
#define ld long double
#define pii pair<int,int>
#define ve vector<int>
#define fi first
#define se second
#define pb push_back
#define lx (x<<1)
#define rx (x<<1|1)
#define mid ((l+r)>>1)
#define pcnt __builtin_popcount
using namespace std;
const int N=4002;
int T,n,m,k,fa[N],dfn[N],dfm[N],f[N][N],g[N][N],h[N][N];
vector<int>e[N];
void dfs(int x,int y){
	dfn[x]=++k,fa[x]=y;
	for(int i:e[x])
		if(i!=y)dfs(i,x);
	dfm[x]=k;
}
int in(int x,int y){
	return dfn[x]<=dfn[y]&&dfn[y]<=dfm[x];
}
int cmp(int x,int y){
	if(~f[x][y])return f[x][y];
	f[x][y]=0;
	ve cx,cy;
	if(x<=n){
		for(int i:e[x])
			if(i!=fa[x])cx.pb(i);
	}
	else{
		for(int i:e[fa[x-n]])
			if(i!=x-n&&i!=fa[fa[x-n]])cx.pb(i);
		if(fa[x-n])cx.pb(fa[x-n]+n);
	}
	if(y<=n){
		for(int i:e[y])
			if(i!=fa[y])cy.pb(i);
	}
	else{
		for(int i:e[fa[y-n]])
			if(i!=y-n&&i!=fa[fa[y-n]])cy.pb(i);
		if(fa[y-n])cy.pb(fa[y-n]+n);
	}
	sort(cx.begin(),cx.end(),cmp);
	sort(cy.begin(),cy.end(),cmp);
	for(int i=0;i<int(min(cx.size(),cy.size()));i++)
		if(cmp(cx[i],cy[i]))return f[x][y]=1;
	return f[x][y]=(cx.size()>cy.size());
}
int opt(int x,int y){
	if(~g[x][y])return g[x][y];
	if(!in(y,x))return g[x][y]=y;
	int z=x;
	while(fa[z]!=y)z=fa[z];
	return g[x][y]=z+n;
}
int qry(int x,int y){
	if(~h[x][y])return h[x][y];
	h[x][y]=1;
	for(int i=1;i<=n;i++)
		h[x][y]+=cmp(opt(x,y),opt(x,i));
	return h[x][y];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>T>>n;
	for(int i=1,x,y;i<n;i++)
		cin>>x>>y,e[x].pb(y),e[y].pb(x);
	dfs(1,0);
	memset(f,-1,sizeof f);
	memset(g,-1,sizeof g);
	memset(h,-1,sizeof h);
	cin>>m;
	for(int i=1,x,y,z,t0,t1;i<=m;i++){
		cin>>x>>y>>t0>>t1>>z;
		cout<<(qry(x,y)<=z)<<'\n';
	}
	return 0;
}