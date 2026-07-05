#include<bits/stdc++.h>
#define int int64_t
using namespace std;
const int mod=998244353;
int tc,T,n=5000,f[5005][5005][2],g[5005][2],h[5005][2],tmp[5005][2],mxd[5005],inv[5005],siz[5005],ans;
vector<int>e[5005];
int chk(int x){
	return x>=mod?x-mod:x;
}
int qpow(int x,int y){
	int ret=1;
	while(y){
		if(y&1)
			ret=ret*x%mod;
		x=x*x%mod,y>>=1;
	}
	return ret;
}
void dfs(int cur,int fa){
	for(int x:e[cur])
		if(x!=fa)
			dfs(x,cur);
	for(int i=0;i<=n;i++)
		f[cur][i][0]=f[cur][i][1]=g[i][0]=g[i][1]=0;
	mxd[cur]=g[0][0]=siz[cur]=1;
	if(fa&&e[cur].size()==1)
		return f[cur][1][0]=1,void();
	int sum=0;
	for(int x:e[cur])
		if(x!=fa){
			mxd[cur]=max(mxd[cur],mxd[x]+1),siz[cur]+=siz[x];
			for(int i=sum+mxd[x],val0,val1;i>=0;i--){
				val0=val1=0;
				for(int j=max((int)1,i-sum);j<=min(i,mxd[x]);j++)
					val0=(val0+g[i-j][0]*f[x][j][0])%mod,
					val1=(val1+(f[x][j][0]*g[i-j][1]+g[i-j][0]*f[x][j][1]))%mod;
				g[i][0]=val0,g[i][1]=val1;
			}
			sum+=mxd[x];
		}
	for(int x:e[cur])
		if(x!=fa){
			int add=siz[cur]-siz[x]-1,iinv=qpow(f[x][mxd[x]][0],mod-2);
			for(int i=0;i<=sum;i++)
				tmp[i][0]=g[i][0],tmp[i][1]=g[i][1];
			for(int i=sum-mxd[x];i>=0;i--){
				h[i][0]=tmp[i+mxd[x]][0]*iinv%mod,
				h[i][1]=(tmp[i+mxd[x]][1]-h[i][0]*f[x][mxd[x]][1]%mod+mod)%mod*iinv%mod;
				for(int j=1,p1,p2,s;j<=mxd[x];j++)
					p1=h[i][0]*f[x][j][0]%mod,p2=j*inv[i+j]%mod,s=(f[x][j][0]*h[i][1]+h[i][0]*f[x][j][1])%mod,
					tmp[i+j][0]=chk(tmp[i+j][0]-p1+mod),tmp[i+j][1]=chk(tmp[i+j][1]-s+mod),
					f[cur][j+1][0]=(f[cur][j+1][0]+p1*p2)%mod,
					f[cur][j+1][1]=(f[cur][j+1][1]+(s+add*p1)%mod*p2)%mod;
			}
		}
}
int32_t main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cin>>tc>>T,inv[0]=inv[1]=1;
	for(int i=2;i<=n;i++)
		inv[i]=inv[mod%i]*(mod-mod/i)%mod;
	while(T--){
		cin>>n,ans=0;
		for(int i=1;i<=n;i++)
			e[i].clear();
		for(int i=1,u,v;i<n;i++)
			cin>>u>>v,e[u].emplace_back(v),e[v].emplace_back(u);
		dfs(1,0);
		for(int i=1;i<=n;i++)
			ans=chk(ans+f[1][i][1]);
		cout<<ans<<'\n';
	}
	return 0;
}