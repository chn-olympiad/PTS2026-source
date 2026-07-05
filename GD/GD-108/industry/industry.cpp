#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n;
int q;
int dep[N];
int fa[N][20];
int e[2*N],ls[N],nx[2*N],em;
void insert(int x,int y){
	e[++em]=y;
	nx[em]=ls[x];
	ls[x]=em;
	return;
}
void dfs(int x,int Fa){
	fa[x][0]=Fa;
	for(int i=1; i<20; i++){
		fa[x][i]=fa[fa[x][i-1]][i-1];
	}
	dep[x]=dep[Fa]+1;
	for(int i=ls[x]; i; i=nx[i]){
		if(e[i]==Fa) continue;
		dfs(e[i],x);
	}
	return;
}
int lca(int x,int y){
	if(dep[x]<dep[y]){
		swap(x,y);
	}
	for(int i=19; i>=0; i--){
		if(dep[fa[x][i]]>=dep[y]){
			x=fa[x][i];
		}
	}
	if(x==y) return x;
	for(int i=19; i>=0; i--){
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i];
			y=fa[y][i];
		}
	}
	return fa[x][0];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&n,&q);
	for(int i=1; i<n; i++){
		int u,v;
		scanf("%d%d",&u,&v);
		insert(u,v);
		insert(v,u);
	}
	dfs(1,0);
	while(q--){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(ox==0&&oy==0){
			if(s==t){
				printf("1\n");
			}else{
				printf("0\n");
			}
			continue;
		}
		if((ox==1&&oy==0)||(ox==0&&oy==1)){
			printf("1\n");
			continue;
		}
		printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
	}
	return 0;
}