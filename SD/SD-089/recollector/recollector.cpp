#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010,mod=998244353;
bool stttt;
int n,mxdep[N],siz[N],pre[N][N],suf[N][N],f[N][N],pree[N],suff[N],inv[2*N],g[N],ans;
vector<int> v[N];
bool edddd;
int mo(int x){
	return x>=mod?x-mod:x;
}
void dfs(int u,int fath){
	siz[u]=1,mxdep[u]=1;
	for(int j:v[u])if(j^fath)dfs(j,u),siz[u]+=siz[j],mxdep[u]=max(mxdep[j]+1,mxdep[u]);
	if(v[u].size()==(fath!=0)){
		f[u][1]=1;
		return;
	}
	for(int i=0;i<=v[u].size()+1;i++){
		for(int j=0;j<=siz[u];j++)pre[i][j]=suf[i][j]=0;
		pree[i]=suff[i]=0;
	}
	pre[0][0]=1;
	for(int j=0;j<v[u].size();j++){
		if(v[u][j]==fath){
			for(int i=0;i<=pree[j];i++)pre[j+1][i]=pre[j][i];
			pree[j+1]=pree[j];
			continue;
		}
		pree[j+1]=pree[j]+mxdep[v[u][j]];
		for(int ii=0;ii<=pree[j];ii++)
			for(int jj=0;jj<=mxdep[v[u][j]];jj++)(pre[j+1][ii+jj]+=pre[j][ii]*f[v[u][j]][jj])%=mod;
	}
	suf[v[u].size()+1][0]=1;
	for(int j=(int)v[u].size()-1;j>=0;j--){
		if(v[u][j]==fath){
			for(int i=0;i<=suff[j+2];i++)suf[j+1][i]=suf[j+2][i];
			suff[j+1]=suff[j+2];
			continue;
		}
		suff[j+1]=suff[j+2]+mxdep[v[u][j]];
		for(int ii=0;ii<=suff[j+2];ii++)
			for(int jj=0;jj<=mxdep[v[u][j]];jj++)(suf[j+1][ii+jj]+=suf[j+2][ii]*f[v[u][j]][jj])%=mod;
	}
	for(int j=0;j<v[u].size();j++)if(v[u][j]^fath){
		vector<pair<int,int> > bb;
		for(int i=0;i<=pree[j]+suff[j+2];i++)g[i]=0;
		for(int i=0;i<=suff[j+2];i++)if(suf[j+2][i])bb.push_back(make_pair(i,suf[j+2][i]));
		for(int i=0;i<=pree[j];i++)if(pre[j][i])for(pair<int,int> jj:bb)(g[i+jj.first]+=pre[j][i]*jj.second)%=mod;
		int sum=0;
		for(int ii=0;ii<=pree[j]+suff[j+2];ii++)
			for(int jj=0;jj<=mxdep[v[u][j]];jj++){
				int tt=jj*inv[ii+jj]%mod*g[ii]%mod*f[v[u][j]][jj]%mod;
				sum=mo(sum+tt);
				f[u][jj+1]=mo(f[u][jj+1]+tt);
			}
		(ans+=(mod+1-sum)*siz[v[u][j]])%=mod;
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int tes,T;cin>>tes>>T;
	inv[1]=1;
	for(int i=2;i<=10000;i++)inv[i]=inv[mod%i]*(mod-mod/i)%mod;
	while(T--){
		scanf("%lld",&n);
		for(int i=0;i<=n;i++){
			pree[i]=suff[i]=siz[i]=g[i]=0,v[i].clear();
			for(int j=0;j<=n;j++)pre[i][j]=suf[i][j]=f[i][j]=0;
		}ans=0;
		for(int i=1;i<n;i++){
			int aa,bb;
			scanf("%lld%lld",&aa,&bb);
			v[aa].push_back(bb);
			v[bb].push_back(aa);
		}
		dfs(1,0);
		printf("%lld\n",ans);
	}
}
