#include<bits/stdc++.h>
#define mod 998244353
#define int long long
using namespace std;
int t,n,u,v,f[5005][5005],iv[5005][5005],sz[5005],s[5005],g[5005],inv[5005],ans;
vector<int>ve[5005];
int ksm(int a,int b){
	int res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod,b>>=1;
	}
	return res;
}
void dfs(int u,int fa){
	int cnt=0,now=0;sz[u]=1;
	for(int v:ve[u])if(v!=fa)dfs(v,u),cnt++,sz[u]+=sz[v];
	if(cnt==0){f[u][1]=iv[u][1]=1;return;}for(int i=0;i<=sz[u];i++)s[i]=i==0;
	for(int v:ve[u])if(v!=fa){
		memset(g,0,sizeof g);
		for(int i=0;i<=now;i++)for(int j=1;j<=sz[v];j++)g[i+j]=(g[i+j]+s[i]*f[v][j])%mod;
		now+=sz[v],memcpy(s,g,sizeof g);
	}
	for(int v:ve[u])if(v!=fa){
		memcpy(g,s,sizeof g);
		int p=0;while(!f[v][p])p++;
		for(int j=0;j<=now-sz[v];j++){
			g[j]=g[j+p]*iv[v][p]%mod;
			for(int k=p;k<=sz[v];k++)g[j+k]=(g[j+k]+mod-g[j]*f[v][k]%mod)%mod;
		}
		for(int j=0;j<=now-sz[v];j++)for(int k=1;k<=sz[v];k++){
			int o=f[v][k]*g[j]%mod*inv[j+k]%mod*k%mod;
			f[u][k+1]=(f[u][k+1]+o)%mod,ans=(ans+o*sz[v])%mod;
		}
	}
	for(int i=1;i<=sz[u];i++)iv[u][i]=f[u][i]==0?0:ksm(f[u][i],mod-2);
}
signed main(){
	freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>t>>t;
	for(int i=1;i<=5e3;i++)inv[i]=ksm(i,mod-2);
	while(t--){
		cin>>n,ans=0;
		for(int i=1;i<=n;i++)ve[i].clear();
		for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)f[i][j]=0;
		for(int i=1;i<n;i++)cin>>u>>v,ve[u].emplace_back(v),ve[v].emplace_back(u);
		dfs(1,0);int sum=0;for(int i=2;i<=n;i++)sum+=sz[i];cout<<(sum+mod-ans)%mod<<"\n";
	}
} 
