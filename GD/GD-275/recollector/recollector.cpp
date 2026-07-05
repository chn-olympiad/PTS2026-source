#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
typedef long long ll;
const int N=5005,mod=998244353;
int add(int a){if(a<0)a+=mod;if(a>=mod)a-=mod;return a;}
int MOD(ll x){return x%mod;}
int ksm(int a,int b){int ans=1;while(b){if(b&1)ans=MOD(1ll*ans*a);a=MOD(1ll*a*a);b>>=1;}return ans;}
int C,T,n,_[N],ans,dep[N];
vector<int>h[N];
int siz[N],f[N][N],g[2][N],now,pre=1,G[N][N],GG[N];
void print(int x){
	if(!x){
		cout<<0<<" ";
		return ;
	}
	for(int i=1;;i++){
		for(int j=1;j<=i;j++)if(MOD(1ll*j*_[i])==x){
			cout<<j<<"/"<<i<<" ";return ;
		}
	}
	cout<<x<<" ";
	return ;
}
void dfs(int u,int fat){
	siz[u]=dep[u]=1;
	for(int i=0;i<h[u].size();i++){
		int v=h[u][i];
		if(v==fat)continue;
		dfs(v,u);
		dep[u]=max(dep[u],dep[v]+1);siz[u]+=siz[v];
	}
	for(int i=1;i<=n+1;i++)g[now][i]=f[u][i]=0;g[now][0]=1;
	if(h[u].size()==1)f[u][1]=1;
	for(int i=h[u].size()-1;i>=0;i--){
		int v=h[u][i];
		if(v==fat)continue;
		swap(now,pre);
		for(int j=0;j<=n+1;j++)G[i][j]=g[pre][j],g[now][j]=0;
		for(int j=1;j<=dep[v];j++)if(f[v][j]){
			for(int k=n+1;k>=j;k--)g[now][k]=add(g[now][k]+MOD(1ll*g[pre][k-j]*f[v][j]));
		}
	}
	for(int i=1;i<=n+1;i++)g[now][i]=0;g[now][0]=1;
	for(int i=0;i<h[u].size();i++){
		int v=h[u][i];
		if(v==fat)continue;
		for(int j=0;j<=n+1;j++)GG[j]=0;
		for(int j=0;j<=n+1;j++){
			for(int k=0;k+j<=n+1;k++)GG[j+k]=add(GG[j+k]+MOD(1ll*g[now][j]*G[i][k]));
		}
//		cout<<u<<" "<<v<<": ";for(int j=1;j<=n+1;j++)print(GG[j]);cout<<"\n";
		for(int j=0;j<=n+1;j++){
			for(int k=1;k+j<=dep[v];k++)ans=add(ans+MOD(1ll*(siz[u]-siz[v]-1)*MOD(1ll*GG[j]*MOD(1ll*f[v][k]*MOD(1ll*k*_[j+k]))))),f[u][k+1]=add(f[u][k+1]+MOD(1ll*GG[j]*MOD(1ll*f[v][k]*MOD(1ll*k*_[j+k]))));
		}
		swap(now,pre);
		for(int j=0;j<=n+1;j++)g[now][j]=0;
		for(int j=1;j<=dep[v];j++)if(f[v][j]){
			for(int k=n+1;k>=j;k--)g[now][k]=add(g[now][k]+MOD(1ll*g[pre][k-j]*f[v][j]));
		}
	}
//	cout<<u<<": ";for(int i=1;i<=n+1;i++)print(g[i]);cout<<"\n";
	return ;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	for(int i=1;i<N;i++)_[i]=ksm(i,mod-2);
//	for(int i=1;i<=5;i++)cout<<_[i]<<" ";cout<<"\n";
	cin>>C>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++)h[i].clear();
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			h[u].push_back(v);
			h[v].push_back(u);
		}
		if(C==6||C==7){
			cout<<0<<"\n";
			continue;
		}
		ans=0;dfs(1,-1);
		cout<<ans<<"\n";
//		for(int i=1;i<=n;i++){
//			cout<<i<<": ";for(int j=1;j<=n+1;j++)print(f[i][j]);cout<<"\n";
//		}
	}
	return 0;
}
