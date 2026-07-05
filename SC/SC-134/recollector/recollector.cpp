#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,f[5005][5005],sz[1000001],g[100001],h[100001],c[100001],inv[100001];
vector<int>e[1000001];
const int mod=998244353; 
int qpow(int x,int y){
	int res=1;
	while(y){
		if(y&1)res=res*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return res;
}
int ans=0;
void dfs(int u,int fa){
	sz[u]=1;
	for(int v:e[u]){
		if(v==fa)continue;
		dfs(v,u);
		sz[u]+=sz[v];
	}
//	printf("%d %d 243859036430954390 \n",u,f[5][1]);
	for(int qd:e[u]){
		if(qd==fa)continue;
		for(int i=0;i<=sz[qd];i++)c[i]=f[qd][i];
		for(int i=0;i<=sz[qd];i++)f[qd][i]=0;
		f[qd][0]=1;
		for(int i=0;i<=sz[u];i++)g[i]=0;
		for(int i=0;i<=sz[u];i++)h[i]=0;
		g[0]=1;
		for(int v:e[u]){
			if(v==fa||v==qd)continue;
			for(int i=0;i<=sz[u];i++){
				if(g[i]==0)continue;
				for(int j=0;j<=sz[v];j++){
					if(f[v][j]==0)continue;
					h[i+j]+=g[i]*f[v][j]%mod;
					h[i+j]%=mod;
				}
			}
			for(int i=0;i<=sz[u];i++)g[i]=h[i];
			for(int i=0;i<=sz[u];i++)h[i]=0;
		}
		for(int i=0;i<=sz[qd];i++)f[qd][i]=c[i];
		for(int i=0;i<=sz[qd];i++){
			if(!f[qd][i])continue;
			for(int j=0;j<=sz[u];j++){
				if(!g[j])continue;
//				if(u==5){
//					printf("%d %d %d %d %d\n",qd,i,j,g[j],f[5][1]);
//				}
				f[u][i+1]+=i*inv[i+j]%mod*g[j]%mod*f[qd][i]%mod;
				f[u][i+1]%=mod;
				ans=ans+i*inv[i+j]%mod*g[j]%mod*f[qd][i]%mod*(sz[u]-sz[qd]-1)%mod;
				ans%=mod;
			}
		}
	}
	if(e[u].size()==1&&fa!=0)f[u][1]=1;
//	printf("%d:",u);
//	for(int i=0;i<=sz[u];i++){
//		printf("%d ",f[u][i]);
//	}
//	puts("");
}
signed main(){
	freopen("recollector.in","r",stdin); 
	freopen("recollector.out","w",stdout); 
	int T,opt;
	for(int i=1;i<=100000;i++)inv[i]=qpow(i,mod-2);
	scanf("%lld %lld",&opt,&T);
	while(T--){
		scanf("%lld",&n);
		for(int i=1;i<=n-1;i++){
			int u,v;
			scanf("%lld %lld",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		ans=0;
		dfs(1,0);
		printf("%lld\n",ans);
		for(int i=1;i<=n;i++)e[i].clear();
		memset(f,0,sizeof(f));
	}
} 
/*
发现期望是做除法，所以不能乱搞 

开场一个小时后我会了 n<=500
 
但是存在优化空间 
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

2h 拿到了 40 pts 
*/