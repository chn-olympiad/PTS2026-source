#include<cstdio>
typedef long long ll;
void SWAP(int &x,int &y){x^=y,y^=x,x^=y;return;}
const int N=1e5+8;
int h[N],total_edge;
struct Edge{int v,nxt;}edge[N<<2];
void add_edge(int u,int v){
	total_edge++;
	edge[total_edge].v=v;
	edge[total_edge].nxt=h[u];
	h[u]=total_edge;
	return;
}
int sz[N],dep[N],son[N],f[N],top[N];
int c,n,m;
void dfs1(int u){
	sz[u]=1;
	dep[u]=dep[f[u]]+1;
	for(int i=h[u];i;i=edge[i].nxt){
		int v=edge[i].v;
		if(v==f[u]) continue;
		f[v]=u;
		dfs1(v);
		sz[u]+=sz[v];
		if(sz[v]>sz[son[u]]) son[u]=v;
	}
	return;
}
void dfs2(int u){
	if(!son[u]) return;
	top[son[u]]=top[u];
	dfs2(son[u]);
	for(int i=h[u];i;i=edge[i].nxt){
		int v=edge[i].v;
		if(v==f[u]||v==son[u]) continue;
		top[v]=v;
		dfs2(v);
	}
	return;
}
int LCA(int u,int v){
	while(top[u]!=top[v]){
		if(dep[top[u]]<dep[top[v]]) SWAP(u,v);
		u=f[top[u]];
	}
	if(dep[u]>dep[v]) SWAP(u,v);
	return u;
}
int road_len(int u,int v){
	int lca=LCA(u,v);
	return dep[u]+dep[v]-2*dep[lca];
}
int newsz[N];
void dfs3(int fa,int u){
	newsz[u]=1;
	for(int i=h[u];i;i=edge[i].nxt){
		int v=edge[i].v;
		if(fa==v) continue;
		dfs3(u,v);
		newsz[u]+=newsz[v];
	}
	return;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		add_edge(u,v),add_edge(v,u);
	}
	top[1]=1;
	dfs1(1);
	dfs2(1);
	scanf("%d",&m);
	while(m--){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(r==1){
			if(!ox&&!oy){
				if(ox==oy) puts("1");
				else puts("0");
			}
			else if(ox&&!oy) puts("1");
			else if(!ox&&oy) puts("1");
			else printf("%d\n",road_len(s,t));
			continue;
		}
		if(!ox&&!oy){
			dfs3(s,s);
			int rk=1;
			for(int i=1;i<=n;i++) if(newsz[i]>newsz[t]) rk++;
			printf("%d\n",rk<=r); 
			continue;
		}
	}
	return 0;
}
