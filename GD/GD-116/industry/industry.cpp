#include<bits/stdc++.h>
using namespace std;
#define N 100005
#define M 20
#define pb push_back
int n,m,i,j,ans,a,b,c,T,q,dep[N],f[N][M];
int s,t,ox,oy,r;
std::vector<int>G[N];

void dfs(int x,int k){
	f[x][0]=k,dep[x]=dep[k]+1;
	for(int y:G[x]){
		if(y==k) continue;
		dfs(y,x);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=18;i>=0;i--){
		if(dep[f[x][i]]>=dep[y]) x=f[x][i];
	}
	if(x==y) return x;
	for(int i=18;i>=0;i--){
		if(f[x][i]==f[y][i]) continue;
		x=f[x][i],y=f[y][i];
	}
	return f[x][0];
}
void solve2(){
	scanf("%d",&n);
	for(i=1;i<n;i++){
		scanf("%d%d",&a,&b);
		G[a].pb(b),G[b].pb(a);
	}
	dfs(1,0);
	for(j=1;j<=18;j++){
		for(i=1;i<=n;i++) f[i][j]=f[f[i][j-1]][j-1];
	}
	scanf("%d",&m);
	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(!ox && !oy){
			if(s==t) puts("1");
			else puts("0");
		}
		else if(ox && !oy) puts("1");
		else if(!ox && oy) puts("1");
		else printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
	}
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&c);
	if(c==2) solve2();
//	if(c>=5 && c<=6) solve56();
	return 0;
}
