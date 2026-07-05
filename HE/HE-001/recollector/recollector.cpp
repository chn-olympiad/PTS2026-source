#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+10,mod=998244353;
bool Mb_A; 
int n,dp[N][N],f[3][N],g[3][N],F[N][N],G[N][N],ans,siz[N],Siz[N],inv[N];
vector<int>e[N];
int Pow(int a,int k){
	int ans=1;
	while(k){
		if(k&1)ans=ans*a%mod;
		k>>=1;a=a*a%mod;
	}
	return ans;
}
bool cmp(int a,int b){return siz[a]<siz[b];}
void dfs(int a,int fa){
	siz[a]=1;Siz[a]=1;
	for(int to:e[a]){
		if(to==fa)continue;
		dfs(to,a);Siz[a]+=Siz[to];
	}
	for(int i=0;i<=n;i++)f[0][i]=f[1][i]=0;f[0][0]=1;
	int op=0;
	for(int to:e[a]){
		if(to==fa)continue;op=1;
		for(int x=0;x<=siz[a]+siz[to];x++)g[0][x]=g[1][x]=0;
		for(int x=0;x<=siz[a];x++)if(f[0][x]||f[1][x])for(int y=1;y<=siz[to];y++){
			g[0][x+y]=(g[0][x+y]+f[0][x]*dp[to][y])%mod;
			g[1][x+y]=(g[1][x+y]+f[1][x]*dp[to][y]+f[0][x]*dp[to][y]%mod*Siz[to]%mod*y)%mod;
		}
		for(int x=0;x<=siz[a]+siz[to];x++)f[0][x]=g[0][x],f[1][x]=g[1][x];
		siz[a]+=siz[to];
	}
	ans=(ans+Siz[a]-1)%mod;
	for(int x=0;x<=siz[a];x++)ans=(ans-f[1][x]*inv[x])%mod;
	for(int x=0;x<=siz[a];x++)dp[a][x]=0;
	if(!op)dp[a][1]=1;
	else{
		sort(e[a].begin(),e[a].end(),cmp);
		for(int x=0;x<=siz[a];x++)f[0][x]=0;
		int son=0,lim=0,last=0;
		for(int to:e[a]){
			if(to==fa)continue;
			son=to;lim=last;last=siz[to];
		}
		for(int len=1;len<=lim+1;len++)for(int x=len-1;x<=siz[a];x++)F[len][x]=0;
		siz[a]=1;f[0][0]=1;last=0;
		for(int to:e[a]){
			if(to==fa||to==son)continue;
			for(int x=0;x<=siz[a]+siz[to];x++)g[0][x]=0;
			for(int len=0;len<=last+1;len++)for(int x=0;x<=siz[a]+siz[to];x++)G[len][x]=0;
			for(int x=0;x<=siz[a];x++)if(f[0][x])for(int y=1;y<=siz[to];y++)g[0][x+y]=(g[0][x+y]+f[0][x]*dp[to][y])%mod;
			for(int len=1;len<=last+1;len++)for(int x=len-1;x<=siz[a];x++)if(F[len][x])for(int y=1;y<=siz[to];y++)if(dp[to][y])G[len][x+y]=(G[len][x+y]+F[len][x]*dp[to][y])%mod;
			for(int len=1;len<=last+1;len++)for(int x=len-1;x<=siz[a]+siz[to];x++)F[len][x]=G[len][x];
			for(int x=0;x<=siz[a];x++)if(f[0][x])for(int y=1;y<=siz[to];y++)if(dp[to][y])F[y+1][x+y]=(F[y+1][x+y]+f[0][x]*dp[to][y]%mod*y)%mod;
			for(int x=0;x<=siz[a]+siz[to];x++)f[0][x]=g[0][x];
			siz[a]+=siz[to];last=siz[to];
		}
		for(int len=1;len<=last+1;len++){
			for(int x=len-1;x<=siz[a];x++)if(F[len][x])for(int y=1;y<=siz[son];y++)if(dp[son][y])dp[a][len]=(dp[a][len]+F[len][x]*dp[son][y]%mod*inv[x+y])%mod;
		}
		for(int x=0;x<=siz[a];x++)if(f[0][x])for(int y=1;y<=siz[son];y++)if(dp[son][y])dp[a][y+1]=(dp[a][y+1]+f[0][x]*dp[son][y]%mod*y%mod*inv[x+y]%mod)%mod;
	}
	siz[a]=1;
	for(int to:e[a]){
		if(to==fa)continue;
		siz[a]=max(siz[a],siz[to]+1);
	}
}
bool Mb_B;
signed main(){
//	cerr<<fabs(&Mb_B-&Mb_A)/1024/1024<<"\n";
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	
	int ID,T;cin>>ID>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++)e[i].clear();
		for(int i=1;i<n;i++){
			int a,b;cin>>a>>b;
			e[a].push_back(b);
			e[b].push_back(a);
		}
		for(int i=1;i<=n;i++)inv[i]=Pow(i,mod-2);
		ans=0;
		dfs(1,0);
		cout<<(ans+mod)%mod<<"\n";
	}
	return 0;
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
36
134
*/
