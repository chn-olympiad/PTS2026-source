#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,s,t,ox,oy,r,root;
inline int read(){
	int x=0,f=1;
	char ch=getchar();
	while(!isdigit(ch)){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)){
		x=(x<<1)+(x<<3)+(ch^48);
		ch=getchar();
	}
	return x*f;
}
vector <int> e[N]; 
int fa[N][25],dep[N];
int lg2[N];
void dfs(int x,int f){
	for(int i=0;i<e[x].size();i++){
		int v=e[x][i];
		if(f==v) continue;
		dep[v]=dep[x]+1;
		fa[v][0]=x;
		dfs(v,x);
	}
}
int lca(int x,int y){
	if(dep[y]>dep[x]) swap(x,y);
	int fx=x,fy=y;
	if(dep[x]>dep[y]){
		int dist=dep[x]-dep[y];
		for(int i=lg2[n];i>=0;i--){
			if((1<<i)&dist) fx=fa[fx][i];
		}
	} 
	if(fx==fy) return fy;
	for(int i=lg2[n];i>=0;i--){
		if(fa[fx][i]!=fa[fy][i]){
			fx=fa[fx][i],fy=fa[fy][i];
		}
	}
	if(fx!=fy) fx=fa[fx][0],fy=fa[fy][0];
	return fx;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read(),n=read();
	lg2[0]=-1;
	for(int i=1;i<=100000;i++)lg2[i]=lg2[i>>1]+1;
	for(int i=1;i<n;i++){
		int u,v;
		u=read(),v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if(c==1){
		for(int i=1;i<=n;i++){
			if(e[i].size()>1){
				root=i;
				break;
			}
		}
	}
	else if(c==2){
		dep[1]=1;
		fa[1][0]=0;
		dfs(1,0);
		for(int i=1;(1<<i)<=n;i++){
			for(int j=1;j<=n;j++){
				fa[j][i]=fa[fa[j][i-1]][i-1];
			}
		}
	}
	m=read();
	for(int i=1;i<=m;i++){
		s=read(),t=read(),ox=read(),oy=read(),r=read();
		int ans=0;
		if(c==1){
			if(ox==0 && oy==0){
				if(s!=root && t!=root){
					if(r>=3) ans=1;
				}
				else{
					if(r>=2) ans=1;
				}
			}
			else if(ox==1 && oy==0){
				if(s!=root && t!=root){
					if(r>=3) ans=3;
					else if(r==2) ans=2;
					else ans=1;
				}
				else{
					if(r>=2) ans=2;
					else ans=1;
				}
			}
			else if(ox==0 && oy==1){
				if(s!=root && t!=root){
					if(r>=3) ans=3;
					else if(r==2) ans=2;
					else ans=1;
				}
				else{
					if(r>=2) ans=2;
					else ans=1;
				}
			}
			else{
				if(s!=root && t!=root){
					if(r>=3) ans=9;
					else if(r==2) ans=7;
					else ans=3;
				}
				else{
					if(r>=2) ans=4;
					else ans=2;
				}
			}
		}
		else if(c==2){
			int nd=lca(s,t);
			if(ox==1 && oy==1)ans=dep[s]+dep[t]-2*dep[nd]+1;
			else ans=1;
		}
		printf("%d\n",ans);
	}
	return 0;
} 
/*
2
5
1 2
2 3
4 5
3 4
1
1 5 1 1 1
*/ 