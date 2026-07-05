#include<bits/stdc++.h>
#define pb push_back
using namespace std;
const int N=1e5+5;
int cid,n,u,v,d[N],rt,m,s,t,op1,op2,r,f[N][20],dep[N],ans;
vector<int> g[N],ps,pt;
void dfs(int u,int fa){
	dep[u]=dep[fa]+1;
	for(int v:g[u]){
		if(v==fa) continue;
		f[v][0]=u;
		for(int i=1;i<19;i++) f[v][i]=f[f[v][i-1]][i-1];
		dfs(v,u);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=18;~i;i--) if(dep[f[x][i]]>=dep[y]) x=f[x][i];
	if(x==y) return x;
	for(int i=18;~i;i--) if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	return f[x][0];
}
int chk(int s,int t){
	int ans;
	if(s==t) ans=1;
	else if(s==rt) ans=(r>=2);
	else if(t==rt) ans=(r>=2);
	else ans=(r>=3);
	return ans;
}
vector<int> get(int x,int y){
	vector<int> v;
	if(dep[x]<dep[y]) swap(x,y);
	while(dep[x]!=dep[y]) v.pb(x),x=f[x][0];
	while(x!=y) v.pb(x),v.pb(y),x=f[x][0],y=f[y][0];
	v.pb(x);
	return v;
}
void sol1(){
	rt=1;
	for(int i=1;i<=n;i++) if(d[i]>1) rt=i;
	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&op1,&op2,&r); 
		ans=0; ps.clear(); pt.clear();
		if(!op1) ps=get(s,s);
		else ps=get(s,t);
		if(!op2) pt=get(t,t);
		else pt=get(s,t);
		for(int x:ps) for(int y:pt) ans+=chk(x,y);
		printf("%d\n",ans);
	}
}
void sol2(){
	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&op1,&op2,&r);
		if(!op1&&!op2) ans=(s==t);
		else if(op1^op2) ans=1;
		else ans=dep[s]+dep[t]-2*dep[lca(s,t)]+1; 
		printf("%d\n",ans);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&cid,&n);
	for(int i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		g[u].pb(v); g[v].pb(u);
		d[u]++,d[v]++;
	}
	dfs(1,0);
	scanf("%d",&m);
	if(cid==0) sol1();
	else sol2();
	return 0;
}
