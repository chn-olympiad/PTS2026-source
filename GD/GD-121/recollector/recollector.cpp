//3h = 8pts ???
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005,P=998244353;
int T,n,f[N],sz[N];
struct node{int v,p;};
vector<node>to[N];
int fp(int x,int y){
	int res=1;
	while(y){
		if(y&1)
		res=res*x%P;
		y>>=1,x=x*x%P;
	}
	return res;
}
void dfs(int x,int fa){
	int sum=0;
	for(auto v:to[x]){
		if(v.v==fa)
		continue;
		dfs(v.v,x);
		sum=(sum+f[v.v])%P;
	}
	if(sum==0)return ;
	int div=fp(sum,P-2),up=to[x].size();
	for(int i=0;i<up;i++){
		if(to[x][i].v==fa)
		continue;
		f[x]=(f[x]+f[to[x][i].v]*f[to[x][i].v]%P*div%P)%P;
		to[x][i].p=(1ll-f[to[x][i].v]*div%P+P)%P;
	}
}
int ans;
void dfs1(int x,int fa){
	sz[x]=1;
	for(auto v:to[x]){
		if(v.v==fa)
		continue;
		dfs1(v.v,x);
		sz[x]+=sz[v.v];
		ans=(ans+sz[v.v]*v.p%P)%P;
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c;
//	printf("%lld\n",35*fp(6,P-2)%P);
	scanf("%lld%lld",&c,&T);
	while(T--){
		scanf("%lld",&n);
		for(int i=1;i<=n;i++)
		to[i].clear();
		for(int i=1;i<n;i++){
			int x,y;
			scanf("%lld%lld",&x,&y);
			to[x].push_back({y,0});
			to[y].push_back({x,0});
		}
		for(int i=1;i<=n;i++)
		f[i]=1;
		ans=0;
		dfs(1,0);
		dfs1(1,0);
//		printf("f : ");
//		for(int i=1;i<=n;i++)
//		printf("%lld ",f[i]);
//		printf("\n");
		printf("%lld\n",ans);
	}
	return 0;
}
