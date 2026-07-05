#include<bits/stdc++.h>
#define x0 x_0
#define x1 x_1
#define y0 y_0
#define y1 y_1
#define yn y_n
#define j0 j_0
#define j1 j_1
#define jn j_n
#define k0 k_0
#define k1 k_1
#define d0 d_0
#define d1 d_1
#define LL long long
#define LD long double
#define Big __int128
#define STR string
#define US unsigned
#define ZPB push_back
#define ZPF push_front
#define PPB pop_back
#define PPF pop_front
#define next NXTNXT
#define UPB upper_bound
#define LWB lower_bound
#define mem(x,val) memset(x,val,sizeof(x))
using namespace std;
int c,t,n,dp[5010][5010],sz[5010],f[5010][5010],s[5010][5010],inv[5010];
vector<int> E[5010];
LL g[5010],gf[5010],G[5010],GF[5010],C[5010];
const int mod=998244353;
LL qpow(LL a,LL b){
	LL ret=1,pan=a%mod;
	while(b){
		if(b&1) ret=(ret*pan)%mod;
		pan=(pan*pan)%mod,b>>=1;
	}
	return ret;
}
void Init(){
	for(int i=0;i<5010;++i) E[i].clear();
	mem(dp,0),mem(f,0);
	return ;
}
void LRZ(int l,int r,int s[],int up,int x){
	if(l==r){
		// do something...
		int u=s[l],upj;
		for(int i=0;i<=sz[u]+1;++i) C[i]=0;
		for(int i=0;i<=up;++i){
			upj=min(sz[u],up-i);
			for(int j=1;j<=upj;++j) C[j+1]=(C[j+1]+gf[i]*inv[i+j])%mod;
		}
		for(int i=2,t=1;t<=sz[u];++i,++t){
			dp[x][i]=(dp[x][i]+C[i]*(((LL)f[u][t]*(t*sz[u]))%mod))%mod,
			f[x][i]=(f[x][i]+C[i]*(((LL)f[u][t]*t)%mod))%mod;
//			cerr<<"cdp="<<((LL)f[u][i]*(i*sz[u]))%mod<<" cf="<<((LL)f[u][i]*i)%mod<<"\n";
		}
		return ;
	}
	int mid=(l+r)>>1;
	// * [l,mid]
	LL cg[5010],cgf[5010];
	for(int j=0;j<=up;++j) cg[j]=g[j],cgf[j]=gf[j];
	for(int i=l;i<=mid;++i){
		int u=s[i],upk;
		for(int j=0;j<=up;++j){
			upk=min(sz[u],up-j);
			for(int k=1;k<=upk;++k)
				GF[j+k]=(GF[j+k]+gf[j]*f[u][k])%mod,
				G[j+k]=(G[j+k]+g[j]*f[u][k]+((LL)f[u][k]*(k*sz[u]))%mod*gf[j])%mod;
		}
		for(int j=0;j<=up;++j) g[j]=G[j],gf[j]=GF[j],G[j]=GF[j]=0;
	}
	LRZ(mid+1,r,s,up,x);
	for(int j=0;j<=up;++j) g[j]=cg[j],gf[j]=cgf[j];
	for(int i=mid+1;i<=r;++i){
		int u=s[i],upk;
		for(int j=0;j<=up;++j){
			upk=min(sz[u],up-j);
			for(int k=1;k<=upk;++k)
				GF[j+k]=(GF[j+k]+gf[j]*f[u][k])%mod,
				G[j+k]=(G[j+k]+g[j]*f[u][k]+((LL)f[u][k]*(k*sz[u]))%mod*gf[j])%mod;
		}
		for(int j=0;j<=up;++j) g[j]=G[j],gf[j]=GF[j],G[j]=GF[j]=0;
	}
	LRZ(l,mid,s,up,x);
	for(int j=0;j<=up;++j) g[j]=cg[j],gf[j]=cgf[j];
	return ;
}
void dfs(int x,int fa){
	sz[x]=1;
	int son=0,sum=0;
	for(int i=0;i<(int)E[x].size();++i){
		int u=E[x][i];
		if(u==fa) continue;
		dfs(u,x),++son,sz[x]+=sz[u],s[x][son]=u,sum=(sum+sz[u])%mod;
		for(int j=1;j<=sz[u];++j) sum=(sum+dp[u][j])%mod;
	}
	if(!son) {f[x][1]=1;return ;}
	if(son>1){
		mem(g,0),mem(gf,0),gf[0]=1,LRZ(1,son,s[x],sz[x],x);
	}else{
		int u=s[x][1];
		for(int t=1;t<=sz[u];++t){
			dp[x][t+1]=(dp[x][t+1]+inv[t]*(((LL)f[u][t]*(t*sz[u]))%mod))%mod,
			f[x][t+1]=(f[x][t+1]+inv[t]*(((LL)f[u][t]*t)%mod))%mod;
		}
	}
	for(int i=1;i<=sz[x];++i)
		dp[x][i]=((((LL)sum*f[x][i]-dp[x][i])%mod+mod)%mod)%mod;
	return ;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	for(int i=0;i<=5005;++i) inv[i]=qpow(i,mod-2);
	while(t--){
		Init(),cin>>n;
		for(int i=1;i<n;++i){
			int u,v;
			cin>>u>>v,E[u].ZPB(v),E[v].ZPB(u);
		}
		dfs(1,0);
		LL ans=0;
		for(int i=1;i<=n;++i) ans=(ans+dp[1][i])%mod;
		cout<<ans<<"\n";
	}
	return 0;
}

/*
input1:

0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

output1:

665496238
549034400
 
*/ 
