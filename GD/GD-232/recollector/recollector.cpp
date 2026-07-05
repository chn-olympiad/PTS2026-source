#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
#define ll long long
using namespace std;
const int MAXN=5005;
vector<int>ed[MAXN];
ll dp[MAXN][MAXN],f[MAXN];
ll f2[MAXN],g[MAXN];
int dep[MAXN],fs[MAXN];
ll ans[MAXN];
int dfn[MAXN],siz[MAXN],dfl;
const int mod=998244353;
ll ni[MAXN];
int n;
ll qui(ll di,ll mi){
	ll res=1;
	while(mi){
		if(mi&1){
			(res*=di)%=mod;
		}
		(di*=di)%=mod;
		mi>>=1;
	}
	return res;
}
void dfs(int x,int fa){
	int ch=0;
	dfn[x]=++dfl;
	siz[x]=1;dep[x]=1;fs[x]=0;
	for(int i=0;i<ed[x].size();i++){
		if(ed[x][i]==fa)continue;
		dfs(ed[x][i],x);
		ch++;
		siz[x]+=siz[ed[x][i]];
		dep[x]=max(dep[x],dep[ed[x][i]]+1);
	}
	if(!ch){
		dp[x][1]=1;
		dep[x]=1;
		return ;
	} 
	for(int i=0;i<=n;i++)f[i]=0;
	f[0]=1;
	for(int i=0;i<ed[x].size();i++){
		if(ed[x][i]==fa)continue;
		for(int j=fs[x];j>=0;j--){
			for(int k=1;k<=dep[ed[x][i]];k++){
				(f[j+k]+=f[j]*dp[ed[x][i]][k])%=mod;
			}
			f[j]=0;
		}
		fs[x]+=dep[ed[x][i]];
	}
	for(int i=0;i<ed[x].size();i++){
		if(ed[x][i]==fa)continue;
		for(int j=0;j<=n;j++)f2[j]=f[j];
		int v=0;
		for(int j=1;j<=dep[ed[x][i]];j++){
			if(dp[ed[x][i]][j]){
				v=j;break;
			}
		}
		ll t=qui(dp[ed[x][i]][v],mod-2);
		ll p=0;
		for(int j=v;j<=v+fs[x]-dep[ed[x][i]];j++){
			g[j-v]=f2[j]*t%mod;
			ll tmp=0;
			for(int k=v;k<=dep[ed[x][i]];k++){
//				printf("%d %d %d %lld\n",x,j-v,k,ni[j-v+k]);
				tmp=g[j-v]*dp[ed[x][i]][k]%mod*ni[j-v+k]%mod*k;
				(dp[x][k+1]+=tmp)%=mod;
				(p+=tmp)%=mod;
				(f2[j-v+k]+=mod-g[j-v]*dp[ed[x][i]][k])%=mod;
			}
		}
		p=(mod+1-(p%mod))%mod;
		int u=ed[x][i];
		(ans[dfn[u]]+=p)%=mod;
		(ans[dfn[u]+siz[u]]+=mod-p)%=mod;
	}
//	printf("%d:",x);
//	for(int j=1;j<=dep[x];j++){
//		printf("%d ",dp[x][j]);
//	}printf("\n");
}
void did(){
	dfl=0;
	scanf("%d",&n);
	for(int i=1;i<=n;i++){
		ni[i]=qui(i,mod-2);
		for(int j=0;j<=n;j++)dp[i][j]=0;
		ed[i].clear();
		ans[i]=0; 
	}
	for(int i=1,x,y;i<n;i++){
		scanf("%d%d",&x,&y);
		ed[x].push_back(y);
		ed[y].push_back(x);
	}
	dfs(1,0);
	for(int i=1;i<=n;i++)(ans[i]+=ans[i-1])%=mod;
	ll sum=0;
	for(int i=1;i<=n;i++)(sum+=ans[i])%=mod;
	printf("%lld\n",sum);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int T;
	int c;
	scanf("%d%d",&c,&T);
	while(T--){
		did();
	}
}
