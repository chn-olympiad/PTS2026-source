#include <cstdio>
#include <algorithm>
using namespace std;
const int N=100000;
struct edge{
	int v,p;
}e[(N<<1)+5];
int n,m,h[N+5],ec;
void adde(int u,int v){
	e[++ec]={v,h[u]};
	h[u]=ec;
}
int fa[N+5][20],dep[N+5];
void dfs(int u){
	dep[u]=dep[fa[u][0]]+1;
	for(int i=1;i<20;++i)fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int i=h[u],v;i;i=e[i].p){
		v=e[i].v;
		if(v==fa[u][0])continue;
		fa[v][0]=u;dfs(v);
	}
}
int lca(int u,int v){
	if(dep[u]<dep[v])swap(u,v);
	for(int i=19;~i;--i)
		if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
	if(u==v)return u;
	for(int i=19;~i;--i)
		if(fa[u][i]!=fa[v][i]){
			u=fa[u][i];v=fa[v][i];
		}
	return fa[u][0];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int C;scanf("%d%d",&C,&n);
	for(int i=1,u,v;i<n;++i){
		scanf("%d%d",&u,&v);
		adde(u,v);adde(v,u);
	}
	dfs(1);scanf("%d",&m);
	for(int i=0,s,t,ox,oy,r;i<m;++i){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(ox&&oy)printf("%d\n",dep[s]+dep[t]-dep[lca(s,t)]*2+1);
		else if(ox||oy||s==t)puts("1");
		else puts("0");
	}
	return 0;
}
