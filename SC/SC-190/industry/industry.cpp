#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,f[18][N],dep[N];
vector<int>g[N];
void dfs(int u,int ff){
	f[0][u]=ff;dep[u]=dep[ff]+1;
	for(int v:g[u])if(v!=ff)dfs(v,u);
}
int lca(int u,int v){
	if(dep[u]<dep[v])swap(u,v);
	int tmp=dep[u]-dep[v];
	for(int i=0;i<18;i++)if((tmp>>i)&1)u=f[i][u];
	if(u==v)return u;
	for(int i=17;i>=0;i--)
		if(f[i][u]!=f[i][v])u=f[i][u],v=f[i][v];
	return f[0][u];
}
int main(){
//	system("fc industry.out industry9.ans");
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		g[u].emplace_back(v);g[v].emplace_back(u);
	}
	scanf("%d",&m);
	if(c==2){//r=1,4pts
		dfs(1,0);
		for(int i=1;i<18;i++)
			for(int j=1;j<=n;j++)f[i][j]=f[i-1][f[i-1][j]];
		for(int _=1,s,t,ox,oy,r;_<=m;_++){
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(ox==1&&oy==1){
				int ll=lca(s,t);
				printf("%d\n",dep[s]+dep[t]-2*dep[ll]+1);
			}else if((ox+oy==1)||(ox+oy==0&&s==t)){
				printf("1\n");
			}else{
				printf("0\n");
			}
		}
	}
	return 0;
}