#include<bits/stdc++.h>
#define int long long 
using namespace std;
int n,ans=0;
const int N=1510,mod=998244353;
int dp[N][N],g[N][N],f[N][N],dep[N],w[N],sum1[N],sum2[N],DP[N][N],siz[N],inv[N];
vector<int>e[N];
inline int read() {int t=0,f=1;char ch=getchar();while(ch<'0'||ch>'9') {if(ch=='-') f=-f;ch=getchar();}while(ch>='0'&&ch<='9') {t=t*10+ch-'0';ch=getchar();}return t*f;}
inline void write(int x) {
	if(x<0) {putchar('-');x=-x;}
	if(x>=10) write(x/10);
	putchar(char(x%10+'0'));
}
inline int ksm(int x,int y) {
	x%=mod;
	int t=1;
	while(y) {
		if(y&1) t=t*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return t;
}
void clear() {
	ans=0;
	for(int i=1;i<=n;i++) {e[i].clear();siz[i]=dep[i]=0;}
	for(int i=1;i<=n;i++) 
		for(int j=0;j<=n;j++) 
			dp[i][j]=DP[i][j]=0;
}
void dfs(int x,int fa) {
	int cnt=0;dep[x]=1;
	if(e[x].size()==1&&x!=1) {dp[x][1]=1;return ;}
	sum1[0]=0;
	for(auto y:e[x]) {
		if(y==fa) continue;
		dfs(y,x);
	}
	g[0][0]=1;
	for(int k=1;k<=n;k++) {g[0][k]=0;}
	for(auto y:e[x]) {
		if(y==fa) continue;
		dep[x]=max(dep[x],dep[y]+1);
		cnt++;
		for(int j=0;j<=sum1[cnt-1];j++) 
			for(int k=0;k<=dep[y];k++) 
				g[cnt][j+k]=0;
		for(int j=0;j<=sum1[cnt-1];j++) {
			for(int k=1;k<=dep[y];k++) {
				if(!dp[y][k]) continue;
				(g[cnt][j+k]+=(g[cnt-1][j]*dp[y][k])%mod)%=mod;
			}
		}
		sum1[cnt]=sum1[cnt-1]+dep[y];
	}
	f[cnt+1][0]=1;sum2[cnt+1]=0;
	int d=e[x].size();
	for(int i=d-1;i>=0;i--) {
		int y=e[x][i];
		if(y==fa) continue;
		for(int j=0;j<=sum2[cnt+1];j++) 
			for(int k=0;k<=dep[y];k++) 
				f[cnt][j+k]=0;
		for(int j=0;j<=sum2[cnt+1];j++) 
			for(int k=1;k<=dep[y];k++) {
				if(!dp[y][k]) continue;
				(f[cnt][j+k]+=(f[cnt+1][j]*dp[y][k])%mod)%=mod;
			}
		sum2[cnt]=dep[y]+sum2[cnt+1];
		cnt--;
	}
	cnt=0;
	for(auto y:e[x]) {
		if(y==fa) continue;
		cnt++;
		for(int j=0;j<=sum2[1];j++) w[j]=0ll;
		for(int k=0;k<=sum1[cnt-1];k++) 
			for(int j=0;j<=sum2[cnt+1];j++) 
				(w[k+j]+=g[cnt-1][k]*f[cnt+1][j]%mod)%=mod;
		for(int k=0;k<=n;k++) g[cnt-1][k]=f[cnt+1][k]=0;
		for(int k=0;k<=sum2[1];k++) {
			for(int j=1;j<=dep[y];j++) {
				if(!dp[y][j]) continue;
				(dp[x][j+1]+=j*w[k]%mod*dp[y][j]%mod*inv[k+j])%=mod;
				(DP[y][j]+=(j*w[k]%mod*dp[y][j]%mod*inv[k+j]%mod))%=mod;
			}
		}
	}
}
inline int get_add(int x,int y) {
	if(x+y>mod) return x+y-mod;
	return x+y;
}
void get_ans(int x,int fa) {
	siz[x]=1;
	for(auto y:e[x]) {
		if(y==fa) continue;
		get_ans(y,x);
		siz[x]+=siz[y];
	}
	int sum=0;
	if(x!=1) {
		for(int j=1;j<=dep[x];j++) {if(!dp[x][j]) continue;sum=get_add(sum,DP[x][j]);}
		ans=ans+(siz[x])-sum*siz[x]%mod;
		ans=(ans%mod+mod)%mod;
	}
} 
void work() {
	clear();
	n=read();
	for(int i=1;i<n;i++) {
		int u,v;
		u=read();v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	get_ans(1,0);
	write(ans);
	putchar('\n');
}
signed main() {
	auto fre1=freopen("recollector.in","r",stdin);
	auto fre2=freopen("recollector.out","w",stdout);
	for(int i=1;i<N;i++) {
		inv[i]=ksm(i,mod-2);
	}
	int c=read();int t=read();
	while(t--) work();
	return 0;
}
/*
2.5h 48pts

*/