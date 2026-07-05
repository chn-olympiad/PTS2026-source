#include<bits/stdc++.h>
#define int long long 
#define pb push_back
#define eb emplace_back
#define pii pair<int,int>
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define Rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
const int N=2e5+10;
const int mod=998244353;

int n,m;
int l[N],p[N],siz[N];
vector<pii> e[N];
inline int qpow(int x,int y=mod-2) {
	int res=1;
	while (y) {
		if (y&1) res=res*x%mod;
		x=x*x%mod,y>>=1;
	}
	return res;
}
int ans=0;
void dfs(int u,int fa) {
	siz[u]=1;
	if (e[u].size()==1) {
		l[u]=1;
		return ;
	}
	int sum=0;
	for (auto x : e[u]) {
		int v=x.first;
		if (v==fa) continue;
		dfs(v,u);
		siz[u]+=siz[v];
		sum=(sum+l[v])%mod;
	}
	const int inv=qpow(sum);
	for (auto x : e[u]) {
		int v=x.first,idx=x.second;
		if (v==fa) continue;
		p[idx]=l[v]*inv%mod;
		l[u]=(l[u]+p[idx]*(l[v]+1)%mod)%mod;
		ans=(ans+p[idx]*siz[v]%mod)%mod;
	}
	return ;
}
void Clear() {
	rep(i,1,n) {
		e[i].clear();
		l[i]=p[i]=siz[i]=0;
	}
	ans=0;
	return ;
}
void solve() {
	cin>>n;
	rep(i,1,n-1) {
		int u,v;cin>>u>>v;
		e[u].eb(v,i),e[v].eb(u,i);
	}
	dfs(1,0);
	cout<<ans<<endl;
	return Clear();
}
namespace Baoli {
	const int M=1e3+10;
	int f[M][M],siz[N];
	vector<int> e[N];
	vector<int> son;
	vector<int> vec[N];
	int up,now,ans[N];
	vector<int> seq;
	void df5(int dep) {
		if (dep==up) {
			int sum=0,fac=1;
			rep(i,0,up-1) sum+=seq[i],fac=fac*f[son[i]][seq[i]]%mod;
			rep(i,0,up-1) {
				f[now][seq[i]+1]=(f[now][seq[i]+1]+seq[i]*qpow(sum)%mod*fac%mod)%mod;
				ans[son[i]]=(ans[son[i]]+seq[i]*qpow(sum)%mod*fac%mod)%mod;
			} 
			return ;
		}
		for (auto v : vec[son[dep]]) {
			seq.eb(v);
			df5(dep+1);
			seq.pop_back();
		}
	}
	void dp() {
		up=son.size();
		df5(0);
		return ;
	}
	void dfs(int u,int fa) {
		siz[u]=1;
		if (e[u].size()==1) {
			f[u][1]=1;
			vec[u].eb(1);
			return ;
		}
		for (auto v : e[u]) {
			if (v==fa) continue;
			dfs(v,u);
			son.eb(v);
			siz[u]+=siz[v];
		}
		now=u;
		dp();
		son.clear();
		rep(i,0,n) if (f[u][i]) vec[u].eb(i);
		return ;
	}
	void Clear() {
		rep(i,1,n) {
			e[i].clear();
			vec[i].clear();
			up=now=0;
			siz[i]=ans[i]=0;
			rep(j,0,n) f[i][j]=0;
		}
		return ;
	}
	void solve() {
		cin>>n;
		rep(i,1,n-1) {
			int u,v;cin>>u>>v;
			e[u].eb(v),e[v].eb(u);
		}
		dfs(1,0);
		rep(i,2,n) ans[i]=((1-ans[i])%mod+mod)%mod;
		int res=0;
		rep(i,2,n) res=(res+ans[i]*siz[i]%mod)%mod;
		cout<<res<<endl;
		return Clear();
	}
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int op,_;cin>>op>>_;
	while (_--) Baoli::solve();
	return (0-0);
}
/*
我 tm 必须把这题凹出来。

首先你肯定有一个 DP

设 f[u][j] 表示以 u 为根的子树中，重链长度为 j 的概率。

这个烂东西正确性应该是对的吧？

考虑怎么优化一下。

感觉没啥前途？

你想一下每条链被选为重链的概率怎么算？

知不可乎骤得，托遗响于悲风
*/