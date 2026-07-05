#include<bits/stdc++.h>
#define ll long long
#define mt(x) memset(x,0,sizeof(x))
#define pb push_back
#define mk make_pair
using namespace std;
const int N=5e3+5,mod=998244353;
ll C,T,n,siz[N],dep[N],mx[N];
ll dp[N][N],ans;
vector<int>vt[N];
ll ksm(ll x,ll y){
	ll res=1,base=x;
	while(y){
		if(y&1) res=res*base%mod;
		base=base*base%mod;
		y>>=1;
	}
	return res;
}
int read(){
	int n=0,k=1;
	char c='+';
	while(c>'9'||c<'0'){
		if(c=='-') k=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		n=(n<<1)+(n<<3)+c-'0';
		c=getchar();
	}
	return n*k;
}
vector<int>son[N];
ll f[N][N],g[N][N],lmx[N],rmx[N];
void dfs(int u,int fa){
	siz[u]=1;
	for(auto v:vt[u]){
		if(v==fa) continue;
		dep[v]=dep[u]+1;
		son[u].pb(v);
		dfs(v,u);
		siz[u]+=siz[v];
	}
}
void dfs2(int u){
	if(son[u].size()<=1){
		if(!son[u].size()) dp[u][1]=1,mx[u]=1;
		else{
			dfs2(son[u][0]);
			mx[u]=mx[son[u][0]]+1;
			dp[u][mx[u]]=1;
		}
	}else{
		for(int i=0;i<son[u].size();i++){
			int v=son[u][i];
			dfs2(v);
			mx[u]=max(mx[u],mx[v]+1);
		}
		for(int i=0;i<son[u].size()-1;i++){
			int v=son[u][i];
			if(!i){
				lmx[i]=mx[v];
				for(int j=0;j<=mx[v];j++) f[i][j]=dp[v][j];
			}else{
				lmx[i]=lmx[i-1]+mx[v];
				for(int j=0;j<=lmx[i];j++) f[i][j]=0;
				for(int j=0;j<=lmx[i-1];j++){
					for(int k=1;k<=mx[v];k++){
						f[i][j+k]=(f[i][j+k]+f[i-1][j]*dp[v][k]%mod)%mod;
					}
				}
			}
		}
		for(int i=son[u].size()-1;i>=1;i--){
			int v=son[u][i];
			if(i==son[u].size()-1){
				rmx[i]=mx[v];
				for(int j=0;j<=mx[v];j++) g[i][j]=dp[v][j];
			}else{
				rmx[i]=rmx[i+1]+mx[v];
				for(int j=0;j<=rmx[i];j++) g[i][j]=0;
				for(int j=0;j<=rmx[i+1];j++){
					for(int k=1;k<=mx[v];k++){
						g[i][j+k]=(g[i][j+k]+g[i+1][j]*dp[v][k]%mod)%mod;
					} 
				}
			}
		}
		for(int i=0;i<son[u].size();i++){
			int v=son[u][i];
			if(!i){
				for(int j=1;j<=rmx[i+1];j++){
					for(int k=1;k<=mx[v];k++){
						ll gl=dp[v][k]*k%mod*ksm(k+j,mod-2)%mod*g[i+1][j]%mod;
						ans=(ans+gl*(siz[u]-1-siz[v])%mod)%mod;
						dp[u][k+1]=(dp[u][k+1]+gl)%mod;
					}
				}
			}else{
				if(i==son[u].size()-1){
					for(int j=1;j<=lmx[i-1];j++){
						for(int k=1;k<=mx[v];k++){
							ll gl=dp[v][k]*k%mod*ksm(k+j,mod-2)%mod*f[i-1][j]%mod;
							ans=(ans+gl*(siz[u]-1-siz[v])%mod)%mod;
							dp[u][k+1]=(dp[u][k+1]+gl)%mod;
						}
					}
				}else{
					for(int p=1;p<=lmx[i-1];p++){
						for(int q=1;q<=rmx[i+1];q++){
							for(int k=1;k<=mx[v];k++){
								ll gl=dp[v][k]*k%mod*ksm(p+q+k,mod-2)%mod*f[i-1][p]%mod*g[i+1][q]%mod;
								ans=(ans+gl*(siz[u]-1-siz[v])%mod)%mod;
								dp[u][k+1]=(dp[u][k+1]+gl)%mod;
							}
						}
					}
				}
			}
		}
	}
}
void work(){
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		u=read(),v=read();
		vt[u].pb(v);
		vt[v].pb(u);
	}
	dfs(1,1);
	dfs2(1);
	cout<<ans<<endl;
	ans=0;
	for(int i=1;i<=n;i++) vt[i].clear(),son[i].clear();
	mt(dp);mt(mx);mt(siz);mt(dep);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>C>>T;
	while(T--) work();
	return 0;
}
/*
*/
