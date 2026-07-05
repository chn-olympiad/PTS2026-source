#include<bits/stdc++.h>
using namespace std;
inline int rd(){
	int x=0,y=1;char c=getchar();
	for(;c<'0'||c>'9';c=getchar())if(c=='-')y=-1;
	for(;c>='0'&&c<='9';c=getchar())x=(x<<1)+(x<<3)+(c^48);
	return x*y;
}
const int N=1e5+5;
int c,m,n,dep[N],deg[N],rt,f[N][20];
vector<int> e[N];
void dfs(int u,int fa){
	f[u][0]=fa;dep[u]=dep[fa]+1;
	for(int i=1;i<20;i++)f[u][i]=f[f[u][i-1]][i-1];
	for(auto v:e[u])if(v^fa)dfs(v,u);
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=19;~i;i--)
		if((1<<i)<=dep[x]-dep[y])x=f[x][i];
	if(x==y)return x;
	for(int i=19;~i;i--)
		if(f[x][i]^f[y][i])x=f[x][i],y=f[y][i];
	return f[x][0];
}
int dis(int x,int y){
	return dep[x]+dep[y]-dep[lca(x,y)];
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=rd();
	n=rd();
	for(int i=1,x,y;i<n;i++){
		x=rd(),y=rd();
		e[x].push_back(y);
		e[y].push_back(x);
		deg[x]++,deg[y]++;
	}
	dfs(1,0);
	for(int i=1;i<=n;i++)if(deg[i]==n-1)rt=i;
	m=rd();
	for(int s,t,ox,oy,r;m--;){
		s=rd(),t=rd(),ox=rd(),oy=rd(),r=rd();
		if(c==2){
			cout<<(s==t)<<'\n';
		}else{
			if(s==t)cout<<1<<'\n';
			else {
				if(s==rt){
					cout<<(r>=2)<<'\n';
				}else{
					if(t==rt)cout<<(r>=2)<<'\n';
					else cout<<(r>=3)<<'\n';
				}
			}
		}
	}
	return 0;
}