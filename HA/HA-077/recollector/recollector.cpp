#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){char ch=getchar();int f=1;while(ch>'9'||ch<'0'){if(ch=='-')f=-1;ch=getchar();}ll x=0;while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}return x*f;}
inline void write(ll x){if(x<0){putchar('-');x=-x;}if(x<10){putchar(x+'0');return;}write(x/10);putchar(x%10+'0');}
const int mod=998244353;
const int N=5005;
int c,t;
int n;
vector<int> e[N];
ll f[N][N];
int h[N];
//ll dp[2][N];
int presiz[N],bacsiz[N];
int sizz[N];
ll qpow(ll a,ll b){
	if(!b)return 1;
	ll x=qpow(a,b/2);
	x=x*x%mod;
	if(b&1)x=x*a%mod;
	return x;
}
ll g[N][N];
ll dp2[N][N],dp4[N][N];
int pre[N],bac[N];
ll dp3[N];
ll inv[N];

void dfs(int u,int fa){
	h[u]=1;
	sizz[u]=1;
	int siz=e[u].size();
	int son=0;
	for(int i=0;i<siz;i++){
		int v=e[u][i];
		if(v==fa)continue;
		son++;
		dfs(v,u);
		h[u]=max(h[u],h[v]+1);
		sizz[u]+=sizz[v];
	}
	if(!son){
		f[u][1]=1;
		return;
	}
	for(int i=0;i<siz;i++){
		int v=e[u][i];
		if(v==fa)continue;
		pre[v]=bac[v]=0;
	}
	int lst=0;
	dp2[0][0]=1;
	for(int i=0;i<siz;i++){
		int v=e[u][i];
		if(v==fa)continue;
		pre[v]=lst;
		presiz[v]=presiz[lst]+sizz[v];
		for(int k=1;k<=h[v];k++)
			if(f[v][k])
			for(int w=0;w<=presiz[lst];w++){
				dp2[v][w+k]=(dp2[v][w+k]+dp2[lst][w]*f[v][k]%mod)%mod;
			}
		lst=v;
	}
	lst=n+1;
	dp4[n+1][0]=1;
	for(int i=siz-1;i>=0;i--){
		int v=e[u][i];
		if(v==fa)continue;
		bac[v]=lst;
		bacsiz[v]=bacsiz[lst]+sizz[v];
		for(int k=1;k<=h[v];k++)
			if(f[v][k])
			for(int w=0;w<=bacsiz[lst];w++){
				dp4[v][w+k]=(dp4[v][w+k]+dp4[lst][w]*f[v][k]%mod)%mod;
			}
		lst=v;
	}
	for(int i=0;i<siz;i++){
		int v=e[u][i];
		if(v==fa)continue;
		memset(dp3,0,sizeof dp3);
		for(int j=0;j<=presiz[pre[v]];j++){
			if(dp2[pre[v]][j])
			for(int k=0;k<=bacsiz[bac[v]];k++){
				if(dp4[bac[v]][k])
				dp3[j+k]=(dp3[j+k]+dp2[pre[v]][j]*dp4[bac[v]][k]%mod)%mod;
			}
		}
		for(int j=1;j<=h[v];j++)
			if(f[v][j])
			for(int w=0;j+w<=sizz[u];w++){
				f[u][j+1]=(f[u][j+1]+f[v][j]*dp3[w]%mod*j%mod*inv[j+w]%mod)%mod;
				g[u][v]=(g[u][v]+f[v][j]*dp3[w]%mod*j%mod*inv[j+w]%mod)%mod;
			}
	}
/*	for(int i=0;i<siz;i++){
		int v=e[u][i];
		if(v==fa)continue;
		g[u][v]=0;
		for(int j=1;j<=h[v];j++){
			if(!f[v][j])continue;
			int now=0;
			for(int j=1;j<=sizz[u];j++){
				dp[now][j]=0;
			}
			dp[now][0]=1;
			for(int l=0;l<siz;l++){
				int oth=e[u][l];
				if(oth==fa||oth==v)continue;
				now^=1;
				for(int j=0;j<=sizz[u];j++){
					dp[now][j]=0;
				}
				for(int w=sizz[u];w>=1;w--)
					for(int k=1;k<=min(h[oth],w);k++){
						dp[now][w]=(dp[now][w]+dp[now^1][w-k]*f[oth][k]%mod)%mod;
					}
			}
			for(int w=0;w<=sizz[u];w++){
				f[u][j+1]=(f[u][j+1]+f[v][j]*dp[now][w]%mod*j%mod*qpow(j+w,mod-2)%mod)%mod;
				g[u][v]=(g[u][v]+f[v][j]*dp[now][w]%mod*j%mod*qpow(j+w,mod-2)%mod)%mod;
			}
		}
	}*/
}
ll ans;
void dfs2(int u,int fa,ll sum){
	ans=(ans+sum)%mod;
	for(int v:e[u]){
		if(v==fa)continue;
		dfs2(v,u,(sum+(1-g[u][v]+mod)%mod)%mod);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read();t=read();
	for(int i=1;i<=5000;i++){
		inv[i]=qpow(i,mod-2);
	}
	while(t--){
		n=read();
		for(int i=1;i<=n;i++){
			e[i].clear();
		}
		memset(f,0,sizeof f);
		memset(g,0,sizeof g);
//		memset(dp,0,sizeof dp);
		memset(dp2,0,sizeof dp2);
		memset(dp4,0,sizeof dp4);
//		memset(pre,0,sizeof pre);
//		memset(bac,0,sizeof bac);
//		memset(presiz,0,sizeof presiz);
//		memset(bacsiz,0,sizeof bacsiz);
		for(int i=1;i<n;i++){
			int u=read(),v=read();
			e[u].push_back(v);
			e[v].push_back(u); 
		}
//		for(int v:e[2]){
//			cout<<v<<"-->";
//		}
//		return 0;
		dfs(1,0);
		ans=0;
		dfs2(1,0,0);
		write(ans);
		puts("");
	}
	return 0;
}
/*
0 1
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12

0 1
5
1 2
1 3
2 4
2 5
*/

