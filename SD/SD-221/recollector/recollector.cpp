#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define fi first
#define se second
int read(){
	int x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-f;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*f;
}
const int N=5e3+5,mod=998244353;
int ksm(int x,int y){
	if(!y)return 1;
	int k=ksm(x,y>>1);
	if(y&1)return 1ll*k*k%mod*x%mod;
	return 1ll*k*k%mod;
}
int f[N][N],g[N][N],h[N][N];
int n,fa[N],ans,l[N],r[N];
vector<int>v[N];
void add(int &x,int y){
	x+=y;
	if(x>=mod)x-=mod;
	if(x<=-mod)x+=mod;
}
int dep[N];
int sz[N];
void dfs(int x){
	sz[x]=1;
	l[x]=dep[x];
	for(int i=0;i<v[x].size();i++){
		int u=v[x][i];
		if(u==fa[x])continue;
		fa[u]=x;
		dep[u]=dep[x]+1;
		dfs(u);
		sz[x]+=sz[u];
		l[x]=max(l[x],l[u]);
	}
	ans+=sz[x];
}
int fac[N],inv[N],ny[N];
void get(int x){
//	cout<<x<<" "<<dep[x]<<" "<<l[x]<<"?!!?\n";
	bool flag=0;
	for(int i=0;i<v[x].size();i++){
		int u=v[x][i];
		if(u==fa[x])continue;
		flag=1;
		get(u);
	}
	if(!flag){
		f[x][1]=1;
		return;
	}
	int sum=0;
	for(int j=0;j<v[x].size();j++){
		int u=v[x][j];
		if(u==fa[x])continue;
		for(int i=0;i<=sum;i++)g[x][i]=0;
		g[x][0]=1;
		sum=0;
		for(int i=0;i<v[x].size();i++){
			int up=v[x][i];
			if(up==u||up==fa[x])continue;
			for(int k=0;k<=sum;k++){
				for(int p=1;p<=l[up]-dep[up]+1;p++){
					add(h[x][k+p],1ll*g[x][k]*f[up][p]%mod);
				}
			}
			sum+=l[up]-dep[up]+1;
			for(int k=0;k<=sum;k++){
				g[x][k]=h[x][k];
				h[x][k]=0;
			}
		}
		for(int i=2;i<=l[x]-dep[x]+1;i++){
			int smm=0;
			for(int k=i-1;k<=sum+l[u]-dep[u]+1;k++){
				if(g[x][k-i+1])add(smm,1ll*g[x][k-i+1]*ny[k]%mod);
			}
			add(ans,1ll*-smm*sz[u]%mod*(i-1)%mod*f[u][i-1]%mod);
			add(f[x][i],1ll*smm*(i-1)%mod*f[u][i-1]%mod);
		}
	}
	
}
void sl(){
	cin>>n;
	ans=-n;
	fac[0]=1;
	for(int i=1;i<=n;i++){
		fac[i]=1ll*fac[i-1]*i%mod;
		inv[i]=1ll*ksm(fac[i],mod-2);
		ny[i]=1ll*fac[i-1]*inv[i]%mod;
	}
	inv[0]=1;
	for(int i=1;i<=n;i++){
		v[i].clear();
	}
	for(int i=1;i<n;i++){
		int x=read(),y=read();
		v[x].push_back(y);
		v[y].push_back(x);
	}
	for(int i=0;i<=n;i++){
		for(int j=0;j<=n;j++){
			f[i][j]=g[i][j]=0;
		}
	}
	dfs(1);
//	cout<<mx<<" "<<dep[4]<<"\n";
	get(1);
//	for(int i=1;i<=n;i++){
//		for(int j=1;j<=n;j++){
//			cout<<i<<" "<<j<<" "<<f[i][j]<<"\n";
//		}
//	}
	cout<<(ans+mod)%mod<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c=read(),t=1;
	cin>>t;
	while(t--){
//		int T=clock();
		sl();
//		cout<<clock()-T<<"\n";
	}
	return 0;
}/*
为啥，这退背包我不会退
每个都强制选我确实不会
没招了写个暴力
9:51 能跑到recollector6 ，理论上来说应该是 n^3的，但是可能是l-dep+1<<sz，所以背包的那个n^2跑不满能很快 
但是6的最后一个跑了1s，真要卡的话应该就只有48pts了 
不是每个都必选的背包，真能退吗 
我去我发现了一个严肃的问题
我过不去不是因为背包退不了，而是因为统计答案太慢了？？
背包做的瞬间出来了 
但是似乎这个也确实很难卡 
艹，这是一个卷积的形式，但我不会/ll 
10：15 将recollector6的最后一个卡至 0.7s
10：18 0.375s 这似乎几乎能过了 
10:25 先放了 
10:40突然发现竟然会91分 
11:00郁郁症了还是91，回来加了个smy优化把最大点卡到0.14s了，这肯定过64了 7跑了6s 
define int long long 去了 5.5s 
11:23 分数终于>100了 
12:24 糖糖拿下64+30+12=106
*/
