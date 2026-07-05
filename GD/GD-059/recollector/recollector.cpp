#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mod 998244353
#define N 5005
int fpow(int x,int y){
	int r=1;
	while(y){
		if(y&1)r=r*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return r;
}
int fac[N],inv[N];
int f[N][N],g[N][N],h[N],val[N],sz[N];
int ans[N];
int t,n;
int iv[N],qwq[N];
void gen(int *o,int len){
	qwq[0]=1;
	for(int i=1;i<=len;i++)qwq[i]=max(1ll,o[i]);
	int op=1;
	for(int i=1;i<=len;i++)op=op*qwq[i]%mod;
	op=fpow(op,mod-2);
	for(int i=len;i;i--)iv[i]=op*qwq[i-1]*(o[i]==0?0:1)%mod,op=op*qwq[i]%mod;
}
vector<int>mp[N];
void clr(){
	for(int i=1;i<=n;i++)mp[i].clear();
	memset(f,0,sizeof(f)),memset(g,0,sizeof(g)),memset(ans,0,sizeof(ans));
}
void dfs(int x,int fa){
	sz[x]=1;
	g[x][0]=1;
	for(int v:mp[x]){
		if(v==fa)continue;
		dfs(v,x);
		for(int i=0;i<=sz[x]+sz[v];i++)h[i]=0;
		for(int i=0;i<sz[x];i++){
			for(int j=1;j<=sz[v];j++){
				(h[i+j]+=g[x][i]*f[v][j])%=mod;
			}
		}
		for(int i=0;i<=sz[x]+sz[v];i++)g[x][i]=h[i];
		sz[x]+=sz[v];
	}
	if(sz[x]==1){
		f[x][1]=1;
		return;
	}
	for(int o=mp[x].size(),v;o;o--){
		v=mp[x][o-1];
		if(v==fa)continue;
		for(int i=0;i<=sz[x];i++)h[i]=0;
		gen(f[v],sz[v]);
		int l,r;
		for(l=1;!f[v][l];l++);
		for(r=sz[v];!f[v][r];r--);
		for(int i=0;i<=sz[x];i++)val[i]=g[x][i];
		for(int i=0;i+l<=sz[x];i++){
			h[i]=val[i+l]*iv[l]%mod;
//			if(x==13)cout<<val[i+l+1]<<' '<<h[i]*f[v][l+]
			if(h[i]){
				for(int j=l;j<=r;j++)(val[i+j]+=mod-h[i]*f[v][j]%mod)%=mod;
			}
		}
		
//		if(x==13){
//		for(int i=0;i<sz[x]-sz[v];i++)cout<<h[i]<<' ';cout<<endl;	
//		}
		
		for(int i=1;i<=sz[v];i++){
			for(int j=0;j<sz[x]-sz[v];j++)
				(f[x][i+1]+=inv[i+j]*i%mod*f[v][i]%mod*h[j]%mod)%=mod;
		}
	}
}
void cal(int x,int fa){
	if(mp[x].size()==1&&x!=1)return;
	for(int o=mp[x].size(),v;o;o--){
		v=mp[x][o-1];
		if(v==fa)continue;
		for(int i=0;i<=sz[x];i++)h[i]=0;
		gen(f[v],sz[v]);
		int l,r;
		for(l=1;!f[v][l];l++);
		for(r=sz[v];!f[v][r];r--);
		for(int i=0;i<=sz[x];i++)val[i]=g[x][i];
		for(int i=0;i+l<=sz[x];i++){
			h[i]=val[i+l]*iv[l]%mod;
			if(h[i]){
				for(int j=l;j<=r;j++)(val[i+j]+=mod-h[i]*f[v][j]%mod)%=mod;
			}
		}
		for(int i=1;i<=sz[v];i++){
			for(int j=0;j<sz[x]-sz[v];j++)
				(ans[v]+=inv[i+j]*i%mod*f[v][i]%mod*h[j]%mod)%=mod;
		}
		ans[v]=(1+mod-ans[v]+ans[x])%mod;
	}
	for(int v:mp[x]){
		if(v==fa)continue;
		cal(v,x);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	fac[0]=1;
	for(int i=1;i<N;i++)fac[i]=fac[i-1]*i%mod;
	inv[N-1]=fpow(fac[N-1],mod-2);
	for(int i=N-1;i;i--)inv[i-1]=inv[i]*i%mod;
	for(int i=1;i<N;i++)inv[i]=inv[i]*fac[i-1]%mod;
	cin>>t>>t;
	while(t--){
		cin>>n;
		for(int i=1,v,u;i<n;i++){
			cin>>u>>v;
			mp[u].push_back(v),mp[v].push_back(u);
		}
		dfs(1,0);
		cal(1,0);
//		for(int i=1;i<=n;i++){
//			cout<<i<<endl;
//			for(int j=0;j<=sz[i];j++)cout<<f[i][j]<<' ';cout<<endl;
//		}
		int tot=0;
		for(int i=1;i<=n;i++)(tot+=ans[i])%=mod;
		cout<<tot<<'\n';
		clr();
	}
	return 0;
} 
