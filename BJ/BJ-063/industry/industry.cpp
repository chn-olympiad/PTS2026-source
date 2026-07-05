#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;
const int N=100010,M=200010,T=20;
int to[M],ne[M],h[N],idx;
int d[N];
int fa[N][T],depth[N];
inline void add(int a,int b){
	to[idx]=b,ne[idx]=h[a],h[a]=idx++;
	++d[a];
}
void dfs(int u,int from){
	depth[u]=depth[from]+1;
	fa[u][0]=from;
	for(int i=1;i<T;++i)
		fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int i=h[u];~i;i=ne[i]){
		int v=to[i];
		if(v==from)
			continue;
		dfs(v,u);
	}
}
inline int lca(int a,int b){
	if(depth[a]<depth[b])
		swap(a,b);
	for(int i=T-1;~i;--i)
		if(depth[fa[a][i]]>=depth[b])
			a=fa[a][i];
	if(a==b)
		return a;
	for(int i=T-1;~i;--i)
		if(fa[a][i]!=fa[b][i])
			a=fa[a][i],b=fa[b][i];
	return fa[a][0];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	memset(h,-1,sizeof h);
	int C,n;
	scanf("%d%d",&C,&n);
	for(int i=1;i<n;++i){
		int a,b;
		scanf("%d%d",&a,&b);
		add(a,b);
		add(b,a);
	}
	int root=1;
	for(int i=1;i<=n;++i)
		if(d[i]==n-1)
			root=i;
	dfs(root,0);
	int m;
	scanf("%d",&m);
	//printf("root=%d\n",root);
	while(m--){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		int cx=1,cy=1;
		int a=lca(s,t);
		int len=depth[s]+depth[t]-2*depth[a]+1;
		if(ox==1)
			cx=len;
		if(oy==1)
			cy=len;
		if(r==1)
			if(ox==0&&oy==0)
				printf("%d\n",s==t);
			else
				printf("%d\n",min(cx,cy));
		else if(r>=3)
			printf("%d\n",cx*cy);
		else
			if(s==root||t==root)
				printf("%d\n",cx*cy);
			else if(ox==0&&oy==0)
				printf("%d\n",s==t);
			else if(ox==0||oy==0)
				puts("2");
			else
				puts("7");
	}
	return 0;
}