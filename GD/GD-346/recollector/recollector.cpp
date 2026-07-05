#include<bits/stdc++.h>
using namespace std;
#define File(x) (freopen(x".in","r",stdin),freopen(x".out","w",stdout))
#define int long long
const int N=5005,mod=998244353;
int qpow(int a,int b=mod-2){
	int ans=1,mul=a%mod;
	while(b){
		if(b%2==1)ans=ans*mul%mod;
		mul=mul*mul%mod;
		b/=2;
	}
	return ans;
}
int n;
vector<int>g[N];
int dep[N];
int p[N][N];
int X[N];
int dp[N],dp2[N],clen[N],clen2[N];
int f[N][N],f2[N][N];
void dfs(int u,int fa){
	dep[u]=1;
	if(g[u].size()==1&&fa!=0)return p[u][1]=1,void();
	for(auto v:g[u])
		if(v!=fa)dfs(v,u),dep[u]=max(dep[u],dep[v]+1);
	//
	for(int i=0;i<=n;i++)
		dp[i]=dp2[i]=0;
	dp[0]=dp2[0]=1;
	int siz=0;
	for(auto v:g[u]){
		if(v==fa)continue;
		for(int i=0;i<=siz;i++)f[v][i]=dp[i];clen[v]=siz;
		siz+=dep[v];
		for(int i=siz;i>=0;i--){
			dp[i]=0;
			for(int len=1;len<=dep[v]&&i-len>=0;len++){
				dp[i]=(dp[i]+dp[i-len]*p[v][len]%mod)%mod;
			}
		}
	}
	reverse(g[u].begin(),g[u].end());
	siz=0;
	for(auto v:g[u]){
		if(v==fa)continue;
		for(int i=0;i<=siz;i++)f2[v][i]=dp2[i];clen2[v]=siz;
		siz+=dep[v];
		for(int i=siz;i>=0;i--){
			dp2[i]=0;
			for(int len=1;len<=dep[v]&&i-len>=0;len++)
				dp2[i]=(dp2[i]+dp2[i-len]*p[v][len]%mod)%mod;
		}
	}
	reverse(g[u].begin(),g[u].end());
	for(auto v:g[u]){
		if(v==fa)continue;
		for(int len=1;len<=dep[v];len++)
			for(int l1=0;l1<=clen[v];l1++)
				for(int l2=0;l2<=clen2[v];l2++){
					X[v]=(X[v]+p[v][len]*f[v][l1]%mod*f2[v][l2]%mod*len%mod*qpow(l1+l2+len)%mod)%mod;
				}
	}
	//
	for(auto v:g[u])
		if(v!=fa)
			for(int len=2;len<=dep[u];len++)
				p[u][len]=(p[u][len]+X[v]*p[v][len-1]%mod)%mod;
}
int Siz[N],ans;
void dfs2(int u,int fa){
	Siz[u]=1;
	for(auto v:g[u])
		if(v!=fa)dfs2(v,u),Siz[u]+=Siz[v];
	if(u!=1)
		ans=(ans+(1-X[u]+mod)%mod*Siz[u]%mod)%mod;
}
void work(){
	cin>>n;
	for(int i=2,u,v;i<=n;i++)
		cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
	for(int i=1;i<=n;i++)
		sort(g[i].begin(),g[i].end());
	dfs(1,0);
	dfs2(1,0);
	cout<<ans<<"\n";
}
void clear(){
	ans=0;
	for(int i=0;i<=n;i++)
	 	g[i].clear(),Siz[i]=0,dep[i]=0,X[i]=0,dp[i]=dp2[i]=0,clen[i]=clen2[i]=0;
	for(int i=0;i<=n;i++)
		for(int j=0;j<=n;j++)
			p[i][j]=0,f[i][j]=0,f2[i][j]=0;
}
signed main(){
	File("recollector");
	int c,_;cin>>c>>_;
	while(_--)work(),clear();
	return 0;
}
/*
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4


1:0
3:628833698
4:369410656
5:10092604
6:658563983
9:20796758
11:988151750
13:64387123
14:933857231
19:318883613
*/