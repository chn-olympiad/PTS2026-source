#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=5e3+5,mod=998244353;
int qpow(int a,int b){
	int ans=1,base=a;
	while(b){
		if(b&1) ans=ans*base%mod;
		base=base*base%mod;
		b>>=1;
	}
	return ans;
}
int inv[100005];

int cid,T;
int n;
vector<int> e[MAXN];
int ans,siz[MAXN];
int dp[MAXN][MAXN],low[MAXN];
int f[MAXN],g[MAXN];
void dfs(int x,int dad){
	siz[x]=1;
	memset(dp[x],0,sizeof(dp[x]));

	int son=0;
	for(int to:e[x]){
		if(to==dad) continue;
		dfs(to,x);
		son++;
		siz[x]+=siz[to];
	}

	if(!son){
		dp[x][1]=1;
	}
	else{
		memset(f,0,sizeof(f));
		f[0]=1;
		int sum=1,delta=0;
		for(int to:e[x]){
			if(to==dad) continue;
			for(int i=0;i<=sum+siz[to];i++) g[i]=0;
			low[to]=0;
			while(!dp[to][low[to]]) low[to]++;
			for(int i=0;i<=sum;i++)
				for(int j=low[to];j<=siz[to];j++)
					g[i+j-low[to]]=(g[i+j-low[to]]+f[i]*dp[to][j])%mod;
			sum+=siz[to];
			delta+=low[to];
			for(int i=0;i<=sum;i++) f[i]=g[i];
		}

		for(int to:e[x]){
			if(to==dad) continue;
			sum-=siz[to];
			delta-=low[to];

			memset(g,0,sizeof(g));
			int I=qpow(dp[to][low[to]],mod-2);
			for(int i=0;i<=sum;i++){
				g[i]=f[i];
				for(int j=1;j<=min(siz[to]-low[to],i);j++)
					g[i]=(g[i]-g[i-j]*dp[to][j+low[to]]%mod+mod)%mod;
				g[i]=g[i]*I%mod;
			}

			for(int i=0;i<=siz[to];i++){
				for(int j=0;j<=sum;j++){
					int p=dp[to][i]*g[j]%mod;
					int q=i*inv[i+j+delta]%mod;
					dp[x][i+1]=(dp[x][i+1]+p*q)%mod;
					ans=(ans+p*(1-q+mod)%mod*siz[to])%mod;
				}
			}

			sum+=siz[to];
			delta+=low[to];
		}
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[0]=inv[1]=1;
	for(int i=2;i<=100000;i++)
		inv[i]=inv[mod%i]*(mod-mod/i)%mod;

	cin>>cid>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++)
			e[i].clear();
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		ans=0;
		dfs(1,0);
		cout<<ans<<endl;
	}
	return 0;
}