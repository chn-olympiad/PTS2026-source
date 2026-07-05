#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
const ll mod=998244353;
const int N=5005;
inline int read(){
	register int x(0);
	register char ch=getchar();
	while(!isdigit(ch))ch=getchar();
	do x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
	while(isdigit(ch));
	return x;
}
ll Pow(ll x,ll y){
	ll res(1);
	while(y){
		if(y&1)(res*=x)%=mod;
		(x*=x)%=mod;
		y>>=1;
	}
	return res;
}
vector<int>e[N],v1,v2;
ll g[N][N],dp[N],ans,inv[N],l[N][N],r[N][N];
int n,type,T,pr[N],dep[N],sz[N],mx[N];
bool cmp(int A,int B){return mx[A]>mx[B];}
void add(ll &x,ll y){x+y>=mod?x+=y-mod:x+=y;}
void dfs(int u,int fa){
	for(auto v : e[u]){
		if(v==fa)continue;
		dfs(v,u);
	}
	sort(e[u].begin(),e[u].end(),cmp);
	l[u][0]=sz[u]=dep[u]=1;
	mx[u]=0;
	int pre(0);
	for(auto v : e[u]){
		if(v==fa)continue;
		pr[v]=pre,pre=v;
		for(int j=0;j<=mx[u];++j)
			for(int k=1;k<=dep[v];++k)
				add(dp[j+k],l[u][j]*g[v][k]%mod);
		sz[u]+=sz[v];
		mx[u]+=dep[v];
		dep[u]=max(dep[u],dep[v]+1); 
		for(int j=0;j<=mx[u];++j)
			l[u][j]=l[v][j]=dp[j],dp[j]=0;
		mx[v]=mx[u];
	}
	if(!pre){
		g[u][1]=1;
		return;
	}
	reverse(e[u].begin(),e[u].end());
	r[u][0]=l[0][0]=r[0][0]=1;
	pre=mx[u]=0;
	for(auto v : e[u]){
		if(v==fa)continue;
		v1.clear(),v2.clear();
		int s=pr[v];
		for(int i=0;i<=mx[s];++i)
			if(l[s][i])v1.push_back(i);
		for(int i=0;i<=mx[pre];++i)
			if(r[pre][i])v2.push_back(i);
		for(auto i : v1)
			for(auto j : v2)
				add(dp[i+j],r[pre][j]*l[s][i]%mod);
		for(int i=0;i<=mx[s]+mx[pre];++i){
			for(int j=1;j<=dep[v];++j)
				add(ans,dp[i]*g[v][j]%mod*inv[i+j]%mod*i%mod*sz[v]%mod),add(g[u][j+1],dp[i]*g[v][j]%mod*inv[i+j]%mod*j%mod);
			dp[i]=0;
		}
		for(int j=0;j<=mx[u];++j)
			for(int k=1;k<=dep[v];++k)
				add(dp[j+k],r[u][j]*g[v][k]%mod);
		mx[u]+=dep[v];
		for(int j=0;j<=mx[u];++j)
			r[u][j]=r[v][j]=dp[j],dp[j]=0;
		mx[v]=mx[u];
		pre=v;
	}
}
void solve(){
	n=read();
	ans=0;
	for(int i=1;i<=n;++i){
		for(int j=1;j<=n;++j)
			l[i][j]=g[i][j]=r[i][j]=0;
		e[i].clear();
		inv[i]=Pow(i,mod-2);
		pr[i]=dep[i]=sz[i]=mx[i]=0;
	}
	for(int i=1,u,v;i<n;++i){
		u=read(),v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	printf("%lld\n",ans);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	type=read(),T=read();
	while(T--)
		solve(); 
	return 0;
}
/*

我真求你了一定要过啊，后面两题加起来也就那么42pts...目前不知道怎么卡，还望放我一马。

*/ 
