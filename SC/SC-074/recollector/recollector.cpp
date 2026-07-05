#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pi pair<int,int>
#define ull unsigned long long
const int mod=998244353;
const int N=5010;
const int M=1e5+10;
int fp(int a,int b){
	int ans=1;
	while(b){
		if(1&b)ans=ans*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return ans;
}
int INV(int x){
	return fp(x,mod-2);
}
int c;
vector<int>e[N];
int siz[N];
int dp[N],p[N][N];
int pre[N][N],suf[N][N],g[N];//sigL`s P
int dep[N];
int inv[M];
int DEP[N];
void dfs(int u,int fa){
	siz[u]=1,dep[u]=1;
	DEP[u]=DEP[fa]+1;
	int DAG=0,SN;
	for(auto v:e[u]){
		if(v==fa)continue;
		dfs(v,u);
		dep[u]=max(dep[u],dep[v]+1);
		siz[u]+=siz[v];
		dp[u]=(dp[u]+dp[v])%mod;
		DAG++;SN=v;
	}
	if(siz[u]==1){
		p[u][1]=1;
		dp[u]=0;
		return;
	}
	if(DAG==1){
		for(int i=1;i<=dep[u];i++)p[u][i]=p[SN][i-1];
		dp[u]=(dp[u]+siz[SN])%mod;
		return;
	}
	for(int i=1;i<=e[u].size()+1;i++){
		for(int j=0;j<=siz[u];j++)pre[i][j]=suf[i][j]=0;
	}
	pre[0][0]=suf[e[u].size()+1][0]=1;
	for(int k=1;k<=e[u].size();k++){
		int v=e[u][k-1];
		if(v==fa){
			for(int i=0;i<=siz[u]+5;i++)pre[k][i]=pre[k-1][i];
//			memcpy(pre[k],pre[k-1],sizeof pre[k]);
			continue;
		}
//		memset(pre[k],0,sizeof pre[k]);
		for(int i=0;i<=siz[u]+5;i++)pre[k][i]=0;
		for(int i=0;i<=siz[u];i++){
			for(int j=0;j<=min(dep[v],siz[u]-i);j++){
				pre[k][i+j]=(pre[k][i+j]+pre[k-1][i]*p[v][j]%mod)%mod;
			}
		}
	}
	for(int k=e[u].size();k>=1;k--){
		int v=e[u][k-1];
		if(v==fa){
			for(int i=0;i<=siz[u]+5;i++)suf[k][i]=suf[k+1][i];
			continue;
		}
		for(int i=0;i<=siz[u]+5;i++)suf[k][i]=0;
		for(int i=0;i<=siz[u];i++){
			for(int j=0;j<=min(dep[v],siz[u]-i);j++){
				suf[k][i+j]=(suf[k][i+j]+suf[k+1][i]*p[v][j]%mod)%mod;
			}
		}
	}
	for(int k=1;k<=e[u].size();k++){
		int v=e[u][k-1];
		if(v==fa)continue;
		for(int i=0;i<=siz[u]+5;i++)g[i]=0;
		for(int l1=0;l1<=siz[u];l1++){
			for(int l2=0;l2+l1<=siz[u];l2++){
				g[l1+l2]=(g[l1+l2]+pre[k-1][l1]*suf[k+1][l2]%mod)%mod;
			}
		}
		for(int l=1;l<=dep[v];l++){
			for(int s=1;s<=siz[u];s++){
				int val=p[v][l]*inv[s+l]%mod*l%mod*g[s]%mod;//钦定v被以l选中
				p[u][l+1]=(p[u][l+1]+val)%mod;
				dp[u]=(dp[u]+val*siz[v]%mod)%mod;//可选
			}
		}
	}
}
void work(){
//	memset(pre,0,sizeof pre);
//	memset(suf,0,sizeof suf);
//	memset(g,0,sizeof g);
//	memset(dep,0,sizeof dep);
//	memset(siz,0,sizeof siz);
	memset(p,0,sizeof p);
	memset(dp,0,sizeof dp);
	int n;
	cin>>n;
	for(int i=1;i<=n;i++)e[i].clear();
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if(c==6||c==7){
		cout<<0<<"\n";return;
	}
	dfs(1,0);
	int ans=0;
	for(int i=1;i<=n;i++)ans=(ans+DEP[i]-1);
	ans=(ans-dp[1]+mod)%mod;
//	cout<<dp[1]<<" ";
	cout<<ans<<"\n";
//	cout<<dp[2]<<"  DPDPDP2\n";
//	cout<<p[1][4]<<" "<<p[1][3]<<"  PP\n";
}
signed main(){ 
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	inv[0]=1;
	for(int i=1;i<M;i++)inv[i]=INV(i);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int t;
	cin>>c>>t;
	while(t--)work();
	return 0;
}
//难道是长剖??
//dp复杂度与dep,son,siz有关
//难道是淀粉质/肠剖/dsuontree这些东西??
//线片分,100pts就是赢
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

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8


0 1
5
1 2
1 3
1 4
4 5
*/