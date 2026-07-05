#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
const int N=5005;
int fast_pow(int x,int y=mod-2){
	int ans=1;
	while(y){
		if(y&1)
			(ans*=x)%=mod;
		(x*=x)%=mod;
		y>>=1;
	}
	return ans;
}
int di(int x,int y){
	return x*fast_pow(y)%mod;
}
int n,m,sz[N],f[N],g[N],ans[N],vis[21];
//f[i]:边i是重边的概率,g[i]:点i所对应的重边的长度期望
struct node{
	int v,id;
};
vector<node>e[N];
void init(){
	scanf("%lld",&n);
	for(int i=1;i<=n;i++){
		e[i].clear();
		ans[i]=f[i]=g[i]=0;
	}
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%lld%lld",&u,&v);
		e[u].push_back({v,i});
		e[v].push_back({u,i});
	}
}
void dfs1(int u,int fa){
	f[u]=1;
	int sum=0;
	for(node o:e[u]){
		if(o.v==fa)
			continue;
		dfs1(o.v,u);
		(sum+=f[o.v])%=mod;
	}
	for(node o:e[u]){
		if(o.v==fa)
			continue;
		g[o.id]=di(f[o.v],sum);
		(f[u]+=(f[o.v])*di(f[o.v],sum)%mod)%=mod;
	}
}
void dfs2(int u,int fa){
	for(node o:e[u]){
		if(o.v==fa)
			continue;
		ans[o.v]=(ans[u]+mod+1-g[o.id])%mod;
		dfs2(o.v,u);
	}
}
void work1(){
	dfs1(1,0);
	dfs2(1,0);
	int anss=0;
	for(int i=1;i<=n;i++)
		(anss+=ans[i])%=mod;
//	for(int i=1;i<=n;i++)
//		printf("%lld ",f[i]);
//	putchar('\n');
//	for(int i=1;i<=n;i++)
//		printf("%lld ",g[i]);
//	putchar('\n');
//	for(int i=1;i<=n;i++)
//		printf("%lld ",ans[i]);
//	putchar('\n');
	printf("%lld\n",anss);
}
int len[21];
int check(int u,int fa){
//	printf("--- %lld\n",u);
	len[u]=1;
	if(e[u].size()==1u)
		return 1;
	int anss=1,t=0,s=0;
	for(node o:e[u]){
		if(anss==0)
			return 0;
		if(o.v==fa)
			continue;
		if(vis[o.id]){
			if(t)
				return 0;
			t=o.v;
			(anss*=check(o.v,u))%=mod;
			len[u]=len[o.v]+1;
			s+=len[o.v];
			continue;
		}
		(anss*=check(o.v,u))%=mod;
		s+=len[o.v];
	}
//	printf("%lld %lld %lld\n",u,t,len[t]);
	return anss*di(len[t],s)%mod;
}
int S(int u,int fa){
	len[u]=0;
	int anss=0;
	for(node o:e[u]){
		if(o.v==fa)
			continue;
		if(!vis[o.id]){
			(anss+=sz[o.v])%=mod;
//			printf("--- %lld %lld\n",o.v,sz[o.v]);
		}
		(anss+=S(o.v,u))%=mod;
	}
	return anss;
}
void dfs(int u,int fa){
	sz[u]=1;
	for(node o:e[u]){
		if(o.v==fa)
			continue;
		dfs(o.v,u);
		sz[u]+=sz[o.v];
	}
}
void work2(){
	dfs(1,0);
	int anss=0;
	for(int i=1;i<(1<<(n-1));i++){
		memset(len,0,sizeof(len));
		for(int j=1;j<n;j++)
			vis[j]=(i>>(j-1))&1;
		int p=check(1,0);
		if(p==0)
			continue;
		int now=S(1,0);
//		printf("%lld %lld %lld\n",i,p,p*now);
		(anss+=p*now%mod)%=mod;
	}
	printf("%lld\n",anss);
//	int i=6;
//	memset(len,0,sizeof(len));
//	for(int j=1;j<n;j++)
//		vis[j]=(i>>(j-1))&1;
//	int p=check(1,0);
//	printf("%lld\n",p);
//	for(int i=1;i<=n;i++)
//		printf("%lld ",len[i]);
//	printf("\n");
//	printf("%lld\n",p*S(1,0));
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	scanf("%lld%lld",&c,&t);
	while(t--){
		init();
		if(n<=20){
			work2();
		}
		else
			work1();
	}
	return 0;
}