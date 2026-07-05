#include<cstdio>
#include<algorithm>
const int N=5e5+5,T=21;
int c;
int n,m;
struct node{
	int nxt,v;
}s[N];
int p[N],slen;
void push(int u,int v){
	s[++slen]={p[u],v};
	p[u]=slen;
	return ;
}int fa[N][T+2],dep[N];
void dfs(int x){
	dep[x]=dep[fa[x][0]]+1;
	for(int i=1;i<=T;++i){
		fa[x][i]=fa[fa[x][i-1]][i-1];
	}for(int i=p[x];i;i=s[i].nxt) if(s[i].v!=fa[x][0]){
		fa[s[i].v][0]=x;
		dfs(s[i].v);
	}
	return ;
}int lca(int u,int v){
	if(dep[u]>dep[v]) std::swap(u,v);
	int step=T;
	while(step>=0){
		if((1<<step)<=dep[v]-dep[u]) v=fa[v][step];
		--step;
	}if(u==v) return u;
	step=T;
	while(step>=0){
		if(fa[u][step]!=fa[v][step]) u=fa[u][step],v=fa[v][step];
		--step;
	}return fa[u][0];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d", &c);
	scanf("%d", &n);
	for(int i=1,u,v;i<n;++i){
		scanf("%d%d", &u, &v);
		push(u,v);
		push(v,u);
	}dfs(1);
	scanf("%d", &m);
	for(int i=1,s,t,ox,oy,r;i<=m;++i){
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		if(!ox&&!oy){
			printf("%d\n", s==t);
		}else if(!ox||!oy){
			puts("1");
		}else{
			printf("%d\n", dep[s]+dep[t]-2*dep[lca(s,t)]+1);
		}
	}
	return 0;
}