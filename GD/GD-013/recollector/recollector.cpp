#include <bits/stdc++.h>
using namespace std;
const int mod=998244353;
int t,n,f[5005][5005],dp[5005][5005],h[5005],g[5005],p[5005],ans[5005],siz[5005],mx[5005],inv[5005];
vector<int> e[5005];
int Pow(int x,int y){
	int res=1;
	for(;y;y>>=1,x=1ll*x*x%mod)
		if(y&1)
			res=1ll*res*x%mod;
	return res;
}
void dfs(int x,int fa){
	if(e[x].size()<=(!!fa)){
		f[x][1]=mx[x]=1;
		return ;
	}
	mx[x]=siz[x]=0,dp[x][0]=1;
	for(int v:e[x]){
		if(v==fa) continue;
		dfs(v,x);
		memset(h,0,sizeof(h));
		for(int i=0;i<=siz[x];i++)
			for(int j=1;j<=mx[v];j++)
				h[i+j]=(h[i+j]+1ll*dp[x][i]*f[v][j])%mod;
		siz[x]+=mx[v],mx[x]=max(mx[x],mx[v]);
		for(int i=0;i<=siz[x];i++) dp[x][i]=h[i];
	}
	for(int v:e[x]){
		if(v==fa) continue;
		memset(h,0,sizeof(h)),memcpy(g,dp[x],sizeof(g));
		int iv=Pow(f[v][mx[v]],mod-2);
		for(int i=siz[x]-mx[v];~i;i--){
//			assert(f[v][mx[v]]);
			int tmp=1ll*g[i+mx[v]]*iv%mod;
			h[i]=tmp;
			for(int j=mx[v];j;j--)
				g[i+j]=(g[i+j]-1ll*tmp*f[v][j])%mod;
		}
//		x==2&&v==5&&cerr<<h[1]<<'\n';
		for(int i=0;i<=siz[x]-mx[v];i++)
			for(int j=1;j<=mx[v];j++){
				int tmp=1ll*h[i]*f[v][j]%mod*j%mod*inv[i+j]%mod;
//				x==1&&cerr<<v<<' '<<i<<' '<<j<<' '<<tmp<<'\n';
				p[v]=(p[v]+tmp)%mod,f[x][j+1]=(f[x][j+1]+tmp)%mod;
			}
	}
	mx[x]++;
//	cerr<<x<<' '<<mx[x]<<' '<<f[x][mx[x]]<<'\n';
}
void dfs2(int x,int fa,int res){
	for(int v:e[x])
		if(v^fa)
			ans[v]=(res+1-p[v])%mod,dfs2(v,x,(res+1-p[v])%mod);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	for(int i=1;i<=5000;i++) inv[i]=Pow(i,mod-2);
	cin>>n>>t;
	while(t--){
		cin>>n,memset(f,0,sizeof(f)),memset(p,0,sizeof(p)),memset(dp,0,sizeof(dp));
		for(int i=1;i<=n;i++) e[i].clear();
		for(int i=1,u,v;i<n;i++)
			cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
		dfs(1,0),dfs2(1,0,0);
//		cerr<<f[5][1]<<'\n';
//		cerr<<f[2][2]<<' '<<p[2]<<' '<<p[3]<<' '<<f[1][2]<<'\n';
		int res=0;
		for(int i=1;i<=n;i++) res=(res+ans[i])%mod;
		cout<<(res+mod)%mod<<'\n';
	}
	return 0;
} 
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
