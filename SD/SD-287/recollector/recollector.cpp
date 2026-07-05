#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5005;
const ll mod=998244353;
int inv(int x){
	int p=mod-2,res=1;
	while(p){
		if(p&1) res=1ll*res*x%mod;
		x=1ll*x*x%mod;
		p>>=1;
	}
	return res;
}
int Mod(int x){
	return x>=mod?x-mod:x;
}
struct edge{
	int to,ne,val;
}e[N*2];
int h[N],dp[N][N],dep[N],up[N],idx=0;
void add(int a,int b){
	e[++idx]={b,h[a],0};
	h[a]=idx;
}
int n,f[N],fa[N];
int maxdep[N],point[N],L[N];
vector<int> g[N];
void dfs(int u,int fath){
	maxdep[u]=dep[u]=dep[fath]+1;
	fa[u]=fath;
	vector<int> vec;
	for(int i=h[u];i;i=e[i].ne) if(fath^e[i].to){
		int v=e[i].to;
		vec.push_back(v);
		dfs(v,u);
		maxdep[u]=max(maxdep[u],maxdep[v]);
	}
	L[u]=maxdep[u]-dep[u]+1;
	int cnt=vec.size();
	if(!cnt){
		dp[u][1]=1;
		g[u].push_back(1);
		L[u]=1;
		return ;
	}
	int tmp=1;
	for(int i=0;i<cnt;++i) point[i]=0,tmp*=L[vec[i]];
	for(int i=0;i<cnt;++i) up[vec[i]]=0;
	for(int i=0;i<=L[u];++i) dp[u][i]=0;
	while(tmp--){
		int Ep=1,sum=0;
		for(int i=0;i<cnt;++i){
			int len=g[vec[i]][point[i]];
			Ep=1ll*Ep*dp[vec[i]][len]%mod;
			sum+=len;
		}
		if(Ep){
			int Inv=inv(sum);
			for(int i=0;i<cnt;++i){
				int len=g[vec[i]][point[i]];
				int tmp=1ll*len*Inv%mod*Ep%mod;
				up[vec[i]]=Mod(up[vec[i]]+ tmp );
				dp[u][len+1] = Mod(dp[u][len+1] + tmp); 
			}
		}
		
		int x=0;
		point[x]++;
		while(x<cnt && point[x]>=L[vec[x]]){
			point[x]=0;
			point[x+1]++;
			++x;
		}
	}
	for(int i=0;i<=L[u];++i) if(dp[u][i]>0){
		g[u].push_back(i);
	}
	L[u]=g[u].size();
}

int ans=0;
void dfs_(int u){
	if(u>1){
		int d=dep[u]-1;
	for(int i=0;i<=d;++i) dp[d][i]=0;
	int VAL=up[u];
	int d_VAL=Mod(1-VAL+mod);
	for(int i=0;i<d;++i){
		dp[d][i]=Mod(dp[d][i]+1ll*dp[d-1][i]*VAL%mod);
	}
	for(int i=1;i<=d;++i){
		dp[d][i]=Mod(dp[d][i]+1ll*dp[d-1][i-1]*d_VAL%mod);
	}
	int tmp=0;
	for(int i=1;i<=d;++i) tmp=Mod(tmp+1ll*dp[d][i]*i%mod);
	ans=Mod(ans+tmp);
	}
	
	for(int i=h[u];i;i=e[i].ne) if(e[i].to^fa[u]){
		int v=e[i].to;
		dfs_(v);
	}
}

void sol(){
	scanf("%d",&n);
	for(int i=1;i<=idx;++i) e[i]={0,0,0};
	idx=0;
	for(int i=1;i<=n;++i) h[i]=0,g[i].clear();
	for(int i=1;i<n;++i){
		int u,v; scanf("%d%d",&u,&v);
		add(u,v);
		add(v,u);
	}
	dfs(1,0);
	if(maxdep[1]==n){
		printf("0\n"); return ;
	}
	ans=0;
	dp[0][0]=1;
	dfs_(1);
//	printf(" 2/3 %d\n",2ll*inv(3)%mod);
//	printf(" 1/3 %d\n",1ll*inv(3)%mod);
//	for(int i=1;i<=n;++i,printf("\n")){
//		for(int j=1;j<=L[i];++j) printf("%d ",dp[i][j]);
//	}
//	f[1]=33ll*inv(10)%mod;

//	int ans=0;
//	for(int x=1;x<=n;++x){
//		int d=dep[x]-1;
//		for(int i=0;i<=d;++i){
//			for(int j=0;j<=d;++j){
//				dp[i][j]=0;
//			}
//		}
//		dp[0][0]=1;
//		int now=x;
//		for(int c=1;c<=d;++c){
//			int VAL=up[now];
//			int d_VAL=(1-VAL+mod)%mod;
//			now=fa[now];
//			for(int i=0;i<d;++i){
//				dp[c][i]=(dp[c][i]+1ll*dp[c-1][i]*VAL%mod)%mod;
//			}
//			for(int i=1;i<=d;++i){
//				dp[c][i]=(dp[c][i]+1ll*dp[c-1][i-1]*d_VAL%mod)%mod;
//			}
//		}
//		int tmp=0;
//		for(int i=1;i<=d;++i) tmp=(tmp+1ll*dp[d][i]*i%mod)%mod;
//		ans=(ans+tmp)%mod;
//	}

	printf("%d\n",ans);
//	for(int i=1;i<=n;++i) printf(" > %d\n",f[i]);
//	printf("%d\n",5ll*inv(2)%mod);
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	int c,T; scanf("%d%d",&c,&T);
	while(T--) sol();
}

/*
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

*/
