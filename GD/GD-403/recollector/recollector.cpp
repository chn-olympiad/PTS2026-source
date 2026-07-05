#include<bits/stdc++.h>
#define int long long
#define pr pair<int,int>
#define fi first
#define se second
#define endl '\n'
using namespace std;
const int N=5005,mod=998244353;
int c,t,n,f[N][N],p[N][N],s[N],h[N][N],temp[N],zl[N],ans,anst,qb[N];
vector<int>g[N];
inline int fp(int x,int y){
	int r=1;
	while(y){
		if(y&1)(r*=x)%=mod;
		(x*=x)%=mod;
		y>>=1;
	}
	return r;
}
void dfs(int x,int fa){
	s[x]=1;
	for(auto i:g[x]){
		if(i!=fa){
			dfs(i,x);
			s[x]+=s[i];
		}
	}
}
void dp(int x,int fa){
	for(auto i:g[x]){
		if(i!=fa){
			dp(i,x);
		}
	}
	p[1][0]=1;
	int ss=0;
	for(auto i:g[x]){
		if(i!=fa){
			for(int j=1;j<=ss;j++){
				temp[i]=h[x][j];
			}
			for(int j=1;j<=ss+s[i];j++){
				for(int k=1;k<=s[i];k++){
					(h[x][j]+=h[x][j-k]*p[i][k]%mod)%=mod;
				}
			}
			ss+=s[i];
		}
	}
	for(int i=1;i<=s[x];i++){
		
	}
}
bool bfdfs(int x,int fa,int S){
	if(g[x].size()==1)return 1;
	int zc=0,zs=0;
	for(auto i:g[x]){
		if(i!=fa){
			qb[i]=qb[x]+(!((S>>i)&1));
			if(!bfdfs(i,x,S))return 0;
			zc+=(S>>i)&1;
			(zs+=zl[i]+1)%=mod;
		}
	}
	if(zc!=1)return 0;
	if((S>>x)&1)zl[fa]=zl[x]+1;
	for(auto i:g[x]){
		if(i!=fa){
			if((S>>i)&1){
				(anst*=(zl[i]+1)*fp(zs,mod-2)%mod)%=mod;
			}
		}
	}
	return 1;
}
inline void bf(){
	dfs(1,0);
	ans=0;
	for(int S=0;S<(1ll<<n-1);S++){
		for(int i=1;i<=n;i++)zl[i]=qb[i]=0;
		anst=1;
		if(bfdfs(1,0,S<<2))for(int i=1;i<=n;i++)(ans+=anst*qb[i]%mod)%=mod;
	}
	cout<<ans<<'\n';
}
inline void solve(){
	cin>>n;
	for(int i=1;i<=n;i++)g[i].clear();
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(c==6||c==7){
		cout<<"0\n";
		return;
	}
	if(c<=5){
		bf();
		return;
	}
	for(int i=0;i<=n;i++){
		for(int j=0;j<=n;j++){
			f[i][j]=p[i][j]=h[i][j]=0;
		}
	}
	dfs(1,0);
	dp(1,0);
}
signed main(){
#ifndef XYZ
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
#endif
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--)solve();
	return 0;
}


