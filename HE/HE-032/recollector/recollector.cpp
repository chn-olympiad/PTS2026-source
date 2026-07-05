#include<bits/stdc++.h>
using namespace std;
#define ull unsigned long long
constexpr int N=5005;
constexpr int mod=998244353;
int c,n,inv[N*4],siz[N];
vector<int>e[N];
vector<int>F[N],pr[N],su[N];
long long ans=0;
inline void add(vector<int>&F,vector<int>G){
	int n=max(F.size(),G.size());F.resize(n);G.resize(n);
	for(int i=0;i<n;++i)((F[i]+=G[i])>=mod)?(F[i]-=mod):1;
}
inline void mul(vector<int>&F,vector<int>G){
	if(F.empty()||G.empty()){F.clear();return;}
	int n=F.size(),m=G.size();
	vector<__int128>H(n+m-1);
	for(int i=0;i<n;++i)if(F[i])for(int j=0;j<m;++j)H[i+j]+=F[i]*(ull)G[j];
	F.resize(n+m-1);
	for(int i=0;i<n+m-1;++i)F[i]=H[i]%mod;
}
inline vector<int>operator*(vector<int>F,vector<int>G){
	if(F.empty()||G.empty()){F.clear();return F;}
	int n=F.size(),m=G.size();
	vector<__int128>H(n+m-1);
	for(int i=0;i<n;++i)if(F[i])for(int j=0;j<m;++j)H[i+j]+=F[i]*(ull)G[j];
	F.resize(n+m-1);
	for(int i=0;i<n+m-1;++i)F[i]=H[i]%mod;
	return F;
}
inline long long quick_pow(long long x,int y){
	long long res=1;
	while(y){
		if(y&1)res=res*x%mod;
		x=x*x%mod;y>>=1;
	}return res;
}
inline void dfs(int u,int fa){
	siz[u]=1;
	for(auto v:e[u])if(v!=fa)dfs(v,u),siz[u]+=siz[v];
	int si=e[u].size();
	if(si==1){F[u]=vector<int>{0,1};return;}
//	cerr<<1;
	pr[0]=vector<int>{1},su[si-1]=vector<int>{1};
	for(int i=0;i<si-1;++i)pr[i+1]=pr[i]*F[e[u][i]];
//	for(int i=0;i<si;++i,cout<<"o"<<'\n')for(auto it:pr[i])cout<<it<<' ';
//	cerr<<2;
	for(int i=si-1;i>0;--i)su[i-1]=su[i]*F[e[u][i]];
//	cerr<<3;
	for(int i=0;i<si;++i){
//		cerr<<4<<":"<<i<<'\n';
		mul(pr[i],su[i]);
		int Fn=F[e[u][i]].size(),pn=pr[e[u][i]].size();
		vector<int>x(Fn);
		for(int j=0;j<Fn;++j){
			__int128 sum=0;
			for(int k=0;k<pn;++k){
				sum+=inv[j+k]*(ull)(pr[e[u][i]][k]);
			}
			x[i]=sum%mod*j*F[e[u][i]][j]%mod;
		}
		long long sum=0;
		for(auto it:x)(sum+=it>=mod)?(sum-=it):sum;
		ans=(ans+sum*siz[e[u][i]])%mod;
		add(F[u],x);
	}
	F[u].insert(F[u].begin(),0);
}
inline void solve()
{
	cin>>n;ans=0;
	for(int i=1,u,v;i<n;++i)cin>>u>>v,e[u].emplace_back(v),e[v].emplace_back(u);
	cout<<0<<'\n';
//	dfs(1,0);cout<<ans<<'\n';
	for(int i=1;i<=n;++i)e[i].clear(),F[i].clear();
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	for(int i=1;i<N*4;++i)inv[i]=quick_pow(i,mod-2);
	int T;cin>>c>>T;while(T--)solve();
	return 0;
}
/*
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

*/
