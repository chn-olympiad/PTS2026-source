#include<bits/stdc++.h>

using namespace std;
const int N=1e5+5;
int read(){
	int sum=0,fg=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-') fg=-1;
		c=getchar();
	}
	while('0'<=c&&c<='9'){
		sum=sum*10+c-'0';
		c=getchar();
	}
	return sum*fg;
}

void init();
void solve();

int main(){
#ifdef LOCAL
	freopen("industry8.in","r",stdin);
#else
	freopen("industry.in","r",stdin);
#endif
	freopen("industry.out","w",stdout);
	int T=1;
	while(T--){
		init();
		solve();
	}
	return 0;
}

int c,n,deg[N];
vector<int> G[N];

struct node{
	int siz,dep,top,fa,wc;
	#define siz(x) t[x].siz
	#define dep(x) t[x].dep
	#define top(x) t[x].top
	#define fa(x) t[x].fa
	#define wc(x) t[x].wc
} t[N];

void dfs1(int u){
	siz(u)=1;
	dep(u)=dep(fa(u))+1;
	for(int v: G[u]){
		if(v==fa(u)) continue;
		fa(v)=u;
		dfs1(v);
		siz(u)+=siz(v);
		if(siz(v)>siz(wc(u))) wc(u)=v;
	}
}

void dfs2(int u,int Top){
	top(u)=Top;
	if(!wc(u)) return;
	dfs2(wc(u),Top);
	for(int v: G[u]){
		if(v==fa(u)||v==wc(u)) continue;
		dfs2(v,v);
	}
}

int lca(int u,int v){
	while(top(u)^top(v))
		if(dep(top(u))<dep(top(v))) v=fa(top(v));
		else u=fa(top(u));
	return dep(u)<dep(v)? u: v;
}

void init(){
	c=read(),n=read();
	for(int i=1;i<n;++i){
		int u=read(),v=read();
		G[u].push_back(v),G[v].push_back(u);
		deg[u]++,deg[v]++;
	}
	dfs1(1);
	dfs2(1,1);
}

void solve(){
	int m=read();
	while(m--){
		int u=read(),v=read(),ox=read(),oy=read(),r=read();
		if(r==1){
			if(!ox&&!oy) printf("%d\n",bool(u==v));
			else if(!ox||!oy) puts("1");
			else printf("%d\n",dep(u)+dep(v)-dep(lca(u,v))*2+1);
		} else{
			if(u==v) puts("1");
			else if(deg[u]==deg[v]){
				if(!ox&&!oy) printf("%d\n",bool(r>=3));
				else if(!ox||!oy) printf("%d\n",min(r,3));
				else{
					if(r>=3) puts("9");
					else puts("7");
				}
			} else printf("%d\n",1<<(ox+oy));
		}
	}
}

