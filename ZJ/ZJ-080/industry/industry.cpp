#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,m,fa[N][30],dep[N];
vector<int>v[N];
int read(){
	int f=1,x=0;
	char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<3)+(x<<1)+ch-'0';
		ch=getchar();
	}
	return x*f;
}
void dfs(int u,int la){
	fa[u][0]=la;
	dep[u]=dep[la]+1;
	for(auto e:v[u]){
		if(e==la)continue;
		dfs(e,u);
	}
	return;
}
void ini(){
	for(int i=1;i<=20;i++){
		for(int j=1;j<=n;j++){
			fa[j][i]=fa[fa[j][i-1]][i-1];
		}
	}
	return;
}
int LCA(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=20;i>=0;i--){
		if(dep[fa[x][i]]>=dep[y]){
			x=fa[x][i];
		}
	}
	if(x==y)return x;
	for(int i=20;i>=0;i--){
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i];
			y=fa[y][i];
		}
	}
	return fa[x][0];
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();n=read();
	for(int i=1;i<n;i++){
		int u,e;u=read();e=read();
		v[u].push_back(e);v[e].push_back(u);
	}
	int rt=0;
	dfs(1,0);
	ini();
	m=read();
	for(int i=1;i<=n;i++){
		if(v[i].size()==n-1)rt=i;
	}
	while(m--){
		int s,t,ox,oy,r;
		s=read();t=read();ox=read();oy=read();r=read();
		if(r==1){
			int lca=LCA(s,t);
			if(ox==0&&oy==0){
				if(s==t)printf("1\n");
				else printf("0\n");
			}else if(ox==0&&oy==1){
				printf("1\n");
			}else if(ox==1&&oy==0){
				printf("1\n");
			}else{
				if(s!=lca&&t!=lca)printf("%d\n",dep[s]+dep[t]-dep[lca]*2+1);
				else printf("%d\n",max(dep[s]-dep[t]+1,dep[t]-dep[s]+1));
			}
			continue;
		}
		if(rt){
			int ret=0;
			if(s==rt&&t==rt){
				printf("1\n");
				continue;
			}else if(s==rt){
				if(ox==0&&oy==0){
					if(r>=2)ret++;
				}else if(ox==0&&oy==1){
					ret=1;
					if(r>=2)ret++;
				}else if(ox==1&&oy==0){
					ret=1;
					if(r>=2)ret++;
				}else{
					ret=2;
					if(r>=2)ret+=2;
				}
			}else if(t==rt){
				if(ox==0&&oy==0){
					if(r>=2)ret++;
				}else if(ox==0&&oy==1){
					ret=1;
					if(r>=2)ret++;
				}else if(ox==1&&oy==0){
					ret=1;
					if(r>=2)ret++;
				}else{
					ret=2;
					if(r>=2)ret+=2;
				}
			}else{
				if(ox==0&&oy==0){
					if(r>=3)ret++;
				}else if(ox==0&&oy==1){
					ret=1;
					if(r>=2)ret++;
					if(r>=3)ret++;
				}else if(ox==1&&oy==0){
					ret=1;
					if(r>=2)ret++;
					if(r>=3)ret++;
				}else{
					ret=3;
					if(r>=2)ret+=4;
					if(r>=3)ret+=2;
				}
			}
			printf("%d\n",ret);
		}
	}
	return 0;
}/*
0
3
1 2
3 2
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2 
*/