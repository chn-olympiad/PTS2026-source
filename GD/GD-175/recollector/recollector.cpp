#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5e3+10,mod=998244353;
int qp(int a,int b){
	int c=1;
	while(b){
		if(b&1)c*=a,c%=mod;
		a*=a,a%=mod;
		b>>=1;
	}
	return c;
}
int dp[N][N],c,n,ans,lmax[N],siz[N],fans[N];
vector<int>g[N];
void get(int i,vector<int>&s,int str,int cd,int len,int u,int sum){
	if(i==s.size()){
		if(str!=0){
			int add=((sum*str)%mod*qp(len,mod-2))%mod;
			dp[u][str+1]+=add;
			fans[cd]+=add;
			fans[cd]%=mod;
			dp[u][str+1]%=mod;
			ans%=mod;
		}
		return ;
	}
	int v=s[i];
	for(int j=1;j<=lmax[v];j++){
		if(dp[v][j]==0)continue;
		get(i+1,s,str,cd,len+j,u,(sum*dp[v][j])%mod);
		if(str==0)get(i+1,s,j,v,len+j,u,(sum*dp[v][j])%mod);
	}
}
void dfs(int u,int fa){
	int fla=1,mul=1;
	lmax[u]=1;
	siz[u]=1;
	vector<int>son;
	for(auto v:g[u]){
		if(fa==v)continue;
		fla=0;
		dfs(v,u);
		siz[u]+=siz[v];
		lmax[u]=max(lmax[v]+1,lmax[u]);
		son.push_back(v);
	}
	if(fla)dp[u][1]=1;
	else{
		get(0,son,0,0,0,u,1);
	}
//	cout<<u<<" "<<lmax[u]<<" ";
//	for(int i=1;i<=lmax[u];i++)cout<<dp[u][i]<<" ";
//	cout<<"\n";
}
void sol(){
	cin>>n;
	memset(dp,0,sizeof dp);
	ans=0; 
	for(int i=1;i<=n;i++){
		g[i].clear(),lmax[i]=0;
		fans[i]=0;
	}
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	for(int i=2;i<=n;i++){
		int sum=fans[i];
		sum=(1-sum+mod)%mod;
		ans=(ans+sum*siz[i])%mod;
	}
//	print(ans);
	cout<<ans<<'\n';
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int _;
	cin>>c>>_;
	while(_--){
		sol();
	}
	return 0;
}
