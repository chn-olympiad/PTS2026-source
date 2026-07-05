/*
SN-1003 邓宇辰 西北工业大学附属中学 
*/
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010;
const int mod=998244353;
int c,T;
int n;
vector<int> G[N];
int fa[N];
int siz[N],dep[N],son[N],l[N];
int top[N];
int p[N][N];
int dp[N];
int qpow(int a,int b){
	int ans=1;
	while(b){
		if(b&1) ans=ans*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return ans;
}
int inv(int k){
	return qpow(k,mod-2);
}
void dfs1(int u,int f){
	fa[u]=f;
	siz[u]=1;
	dep[u]=dep[f]+1;
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==f) continue;
		dfs1(v,u);
		siz[u]+=siz[v];
		if(siz[son[u]]<siz[v]) son[u]=v;
	}
}
void dfs2(int u,int tp){
	top[u]=tp;
	l[u]=1;
	if(son[u]){
		dfs2(son[u],tp);
		l[u]+=l[son[u]];
	}
	int sum=0;
	sum+=l[son[u]];
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==fa[u]||v==son[u]) continue;
		dfs2(v,v);
		sum+=l[v];
	}
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		p[u][v]=l[v]*inv(sum)%mod;
	}
}
void DP(int u,int f){
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==f) continue;
		dp[v]=dp[u]+(1-p[u][v]+mod)%mod;
		dp[v]%=mod;
		DP(v,u);
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++){
			G[i].clear();
			l[i]=fa[i]=siz[i]=dep[i]=son[i]=dp[i]=top[i]=0;
			for(int j=1;j<=n;j++) p[i][j]=0;
		}
		int flag=1;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			if(u!=i||v!=i+1) flag=0;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		if(flag){
			cout<<"0\n";
			continue;
		}
		dfs1(1,0);
		dfs2(1,1);
		DP(1,0);
		int ans=0;
		for(int i=1;i<=n;i++){
			ans=(ans+dp[i])%mod;
//			cout<<l[i]<<" ";
		}
		cout<<ans<<"\n";
	}
	return 0;
}
