#include<bits/stdc++.h>
using namespace std;
int n,m;
vector<int>e[1000001];
int f[25][100001],dep[1000001],in[1000001];
void dfs(int u,int fa){
	for(int v:e[u]){
		if(v==fa)continue;
		f[0][v]=u;
		dep[v]=dep[u]+1;
		dfs(v,u);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=20;i>=0;i--){
		if(dep[f[i][x]]>=dep[y]){
			x=f[i][x];
		}
	}
	if(x==y)return x;
	for(int i=20;i>=0;i--){
//		printf("%d ",i);
		if(f[i][x]!=f[i][y]){
			x=f[i][x];
			y=f[i][y];
		}
	}
	return f[0][x];
}
int xx[1000001],yy[1000001],tot=0,cnt=0,rt;
void lux(int x,int y){
	xx[++tot]=x;
	if(x==y)return ;
	xx[++tot]=y;
	if(x!=rt&&y!=rt){
		xx[++tot]=rt;
	}
}
void luy(int x,int y){
	yy[++cnt]=x;
	if(x==y)return ;
	yy[++cnt]=y;
	if(x!=rt&&y!=rt){
		yy[++cnt]=rt;
	}
}
int dis(int x,int y){
	if(x==y){
		return 1;
	}else if(x==rt&&y!=rt){
		return 2;
	}else if(y==rt&&x!=rt){
		return 2;
	}else if(x!=rt&&y!=rt){
		return 3;
	}
	return 114514;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int opt;
	scanf("%d",&opt);
	scanf("%d",&n);
	for(int i=1;i<=n-1;i++){
		int u,v;
		scanf("%d %d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
		in[u]++;
		in[v]++;
	}
	scanf("%d",&m);
	if(opt==2){
		dfs(1,0);
		f[0][1]=1;
		for(int i=1;i<=20;i++){
			for(int j=1;j<=n;j++){
				f[i][j]=f[i-1][f[i-1][j]];
			}
		}
		for(int i=1;i<=m;i++){
			int s,t,optx,opty,r;
			scanf("%d %d %d %d %d",&s,&t,&optx,&opty,&r);
			if(s==t){
				puts("1");
				continue;
			}else{
				if(optx==1&&opty==0){
					puts("1");
					continue;
				}else if(optx==0&&opty==1){
					puts("1");
					continue;
				}else if(optx==0&&opty==0){
					puts("0");
					continue;
				}else{
					printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
				}
			}
		}
	}else if(opt==1){
		rt=0;
		for(int i=1;i<=n;i++){
			if(in[i]==n-1){
				rt=i;
			}
		}
		dfs(rt,0);
		for(int i=1;i<=m;i++){
			int s,t,optx,opty,r;
			scanf("%d %d %d %d %d",&s,&t,&optx,&opty,&r);
			tot=0;cnt=0;
			if(optx==1){
				lux(s,t);
			}else{
				xx[++tot]=s;
			}
			if(opty==1){
				luy(s,t);
			}else{
				yy[++cnt]=t;
			}
			int ans=0;
			for(int j=1;j<=tot;j++){
				for(int k=1;k<=cnt;k++){
					if(dis(xx[j],yy[k])<=r)ans++;
				}
			}
			printf("%d\n",ans);
		}
	}
} 
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

*/