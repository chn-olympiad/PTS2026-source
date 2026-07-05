#include<iostream>
#include<vector>
#define ll long long 
using namespace std;
const int N=507;
const ll mod=998244353;
int C,T,n; 
vector<int> G[N];
int c[N],fa[N];
ll l[N],ls[N],siz[N],ans,r1,r2;
ll powx(ll x,ll y){
	ll r=1,w=x;
	while(y){
		if(y&1) r=(r*w)%mod;
		w=(w*w)%mod;
		y>>=1;
	}
	return r;
}
void dfs(int u){
	if((G[u].size()==1&&u!=1)||(G[u].size()==0)) return;
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==fa[u]) continue;
		dfs(v);
		if(i==c[u]) l[u]=l[v]+1;
		ls[u]+=l[v];
	}
	r1=(r1*l[G[u][c[u]]]*powx(ls[u],mod-2))%mod;
	r2=(r2+siz[u]-siz[G[u][c[u]]]-1)%mod;
}
void find(int u){
	if(u>n){
		for(int i=1;i<=n;i++) l[i]=1,ls[i]=0;
		r1=1;r2=0;
//		for(int i=1;i<=n;i++) if(G[i].size()>1) printf("%d %d\n",i,G[i][c[i]]);
//		printf("\n");
		dfs(1);
//		printf("%lld %lld\n",r1,r2);
//		for(int i=1;i<=n;i++) printf("%lld %lld\n",l[i],ls[i]);
//		printf("\n");
		ans=(ans+r1*r2)%mod;
		return;
	}
	if(G[u].size()<=1) find(u+1);
	else {
		for(int i=0;i<G[u].size();i++){
			if(G[u][i]==fa[u]) continue;
			c[u]=i;find(u+1);
		}
	}
}
void dfs0(int u,int Fa){
	siz[u]=1;
	fa[u]=Fa;
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==Fa) continue;
		dfs0(v,u);
		siz[u]+=siz[v];
	}
}
void clear(){
	for(int i=1;i<=n;i++) {
		siz[i]=1;
		l[i]=1;ls[i]=0;
		G[i].clear();
	}
	ans=0;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--){
		scanf("%d",&n);
		clear();
		for(int i=1;i<n;i++){
			int u,v;
			scanf("%d%d",&u,&v);
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs0(1,0);
		find(1); 
		printf("%lld\n",ans);
	}
	return 0;
}
/*
0 1
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12

*/
