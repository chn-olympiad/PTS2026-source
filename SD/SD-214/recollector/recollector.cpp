#include<bits/stdc++.h>
#define int long long
#define dp(x,y) f[dfn[(x)]+(y)-1]
using namespace std;
const int N=5010,mod=998244353;
int c,T,n,inv[N],f[N],big[N],dfn[N],timestamp,mxd[N],siz[N],b[N],res[N],ans,tmp[N];
vector<int>g[N],son[N];
inline int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod,b>>=1;
	}
	return res;
}
void dfs1(int u,int fa){
	siz[u]=mxd[u]=1;
	for(int j:g[u]){
		if(j==fa)continue;
		dfs1(j,u),siz[u]+=siz[j];
		if(mxd[j]+1>mxd[u])mxd[u]=mxd[j]+1,big[u]=j;
	}
	for(int j:g[u])if(j!=fa&&j!=big[u])son[u].emplace_back(j);
}
void dfs2(int u){
	dfn[u]=++timestamp;
	if(!big[u])return f[dfn[u]]=1,void();
	int v=big[u];
	dfs2(v);
	for(int j:son[u])dfs2(j);
	memset(b,0,sizeof(b)),memset(res,0,sizeof(res));
	b[0]=1;
	int nw=0;
	for(int j:son[u]){
		for(int i=nw;~i;i--){
			for(int k=1;k<=mxd[j];k++)(b[i+k]+=b[i]*dp(j,k))%=mod;
			b[i]=0;
		}
		nw+=mxd[j];
	}
	for(int i=1;i<=mxd[v];i++)
		for(int j=0;j<=nw;j++){
			int p=dp(v,i)*b[j]%mod*inv[i+j]%mod*i%mod;
			res[i+1]+=p;
			(ans+=p*siz[v])%=mod;
		}
	memset(b,0,sizeof(b));
	for(int i=1;i<=mxd[v];i++)b[i]=dp(v,i);
	nw=mxd[v];
	for(int j:son[u]){
		for(int i=nw;~i;i--){
			for(int k=1;k<=mxd[j];k++)(b[i+k]+=b[i]*dp(j,k))%=mod;
			b[i]=0;
		}
		nw+=mxd[j];
	}
	for(int j:son[u]){
		memset(tmp,0,sizeof(tmp));
		for(int i=1;i<=mxd[j];i++)tmp[i]=dp(v,i);
		for(int jj:son[u]){
			if(j==jj)continue;
			for(int i=mxd[j];~i;i--){
				for(int k=1;(k<=mxd[jj])&&(i+k<=mxd[j]);k++)
					(tmp[i+k]+=tmp[i]*dp(jj,k))%=mod;
				tmp[i]=0;
			}
		}
		int nr=1;
		while(!dp(j,nr))nr++;
		int iv=qpow(dp(j,nr),mod-2);
		for(int i=mxd[j]+1;i<=nw;i++){
			tmp[i]=b[i];
			for(int k=nr+1;k<=mxd[j];k++){
				(tmp[i]-=tmp[i-k]*dp(j,k))%=mod;
			}
			if(tmp[i])tmp[i-nr]=tmp[i]*iv%mod;
			else tmp[i-nr]=0;
		}
		for(int i=nr;i<=mxd[j];i++)
			for(int k=1;k<=nw-i;k++){
				int p=dp(j,i)*tmp[k]%mod*inv[i+k]%mod*i%mod;
				res[i+1]+=p;
				(ans+=p*siz[j])%=mod;
			}
	}
	for(int i=1;i<=mxd[u];i++)dp(u,i)=res[i]%mod;
}
signed main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>T; 
	while(T--){
		cin>>n,inv[1]=1,timestamp=ans=0,memset(big,0,sizeof(big));
		for(int i=1;i<=n;i++)g[i].clear(),son[i].clear();
		for(int i=2;i<N;i++)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
		for(int i=1,a,b;i<n;i++)cin>>a>>b,g[a].emplace_back(b),g[b].emplace_back(a);
		dfs1(1,0),dfs2(1);
		ans=-ans;
		for(int i=2;i<=n;i++)ans+=siz[i];
		ans=(ans%mod+mod)%mod,cout<<ans<<"\n";
	}
	return 0;
}
