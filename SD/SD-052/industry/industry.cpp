#include<bits/stdc++.h>
using namespace std;
int read(){
	int x=0;
	char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) x=x*10+(c-'0'),c=getchar();
	return x;
}
int c,n,m,x,y,k1,k2,k,p;
int check(int x,int y){
	if(x==y) return 1;
	if(x==p) return k<=1?0:1;
	if(y==p) return k<=1?0:1;
	return k<=2?0:1;
}
vector<int> v[100005];
int fa[100005][25],d[100005];
void dfs(int x,int fat,int k){
	fa[x][0]=fat,d[x]=k;
	for(int i=0;i<v[x].size();i++){
		if(v[x][i]==fat) continue;
		dfs(v[x][i],x,k+1);
	}
}
int lca(int x,int y){ 
	if(x==y) return x;
	if(d[x]<d[y]) swap(x,y);
	for(int i=20;i>=0;i--) if(d[fa[x][i]]>d[y])
		x=fa[x][i];
	if(d[x]!=d[y]) x=fa[x][0];
	for(int i=20;i>=0;i--) if(fa[x][i]!=fa[y][i])	
		x=fa[x][i],y=fa[y][i];
	if(x==y) return x;
	return fa[x][0];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();
	if(c==1){
		n=read();
		p=0;
		int p1=0,p2=0;
		for(int i=1;i<n;i++){
			x=read(),y=read();
			if(p1==x||p1==y) p=p1;
			else p=p2;
			p1=x,p2=y;
		}
		m=read();
		for(int i=1;i<=m;i++){
			x=read(),y=read(),k1=read(),k2=read(),k=read();
			int sum=0;
			if(x==y) sum=1;
			else if(k1==0&&k2==0) sum=check(x,y);
			else if(k1==0){
				if(x==p||y==p) sum=check(x,x)+check(x,y);
				else sum=check(x,x)+check(x,p)+check(x,y);
			}
			else if(k2==0){
				if(x==p||y==p) sum=check(x,x)+check(y,x);
				else sum=check(x,x)+check(p,x)+check(y,x);
			}
			else{
				if(x==p||y==p) sum=check(x,x)+check(x,y)+check(y,x)+check(y,y);
				else sum=check(x,x)+check(x,y)+check(y,x)+check(y,y)+check(x,p)+check(y,p)+check(p,x)+check(p,y)+check(p,p);
			}
			printf("%d\n",sum);
		}
	}
	if(c==2){
		n=read();
		for(int i=1;i<n;i++){
			x=read(),y=read();
			v[x].push_back(y),v[y].push_back(x);
		}
		dfs(1,0,1);
		for(int i=1;i<=20;i++) for(int j=1;j<=n;j++)
			fa[j][i]=fa[fa[j][i-1]][i-1];
		m=read();
		for(int i=1;i<=m;i++){
			x=read(),y=read(),k1=read(),k2=read(),k=read();
			if(k1==0&&k2==0) printf("%d\n",x==y);
			else if(x==y) printf("1\n");
			else{
				if(k1==0||k2==0) printf("1\n");
				else printf("%d\n",d[x]+d[y]-d[lca(x,y)]-d[fa[lca(x,y)][0]]);
			}
		}
	}
	return 0;
}
