#include<bits/stdc++.h>
using namespace std;
constexpr long long mod=998244353;
#define FILE "recollector"
vector<int> inp[5001],G[5001];
int gson[5001],fa[5001];
int gsiz[5001];
long long cnt[5001],ans=0;
long long mul=1;
int n;
long long qpow(long long x,long long y){
	auto res=1ll;
	while(y){
		if(y&1){
			res=res*x%mod;
		}
		x=x*x%mod;
		y>>=1;
	}
	return res;
}
void dfs2(int u){
	cnt[u]=cnt[fa[u]]+(u>1 && gson[fa[u]]!=u);
	long long summ=0;
	for(auto &v:G[u]){
		dfs2(v);
		summ+=gsiz[v];
	}
	gsiz[u]=gsiz[gson[u]]+1;
	if(G[u].size())	mul=(mul*gsiz[gson[u]]%mod*qpow(summ,mod-2)%mod);
//	cout << "for u=" << u << ", " << ((u>1 && gson[fa[u]]!=u)?"is":"isn't") << " edge.\n";
	
}
void calc(){
//	cout << "calc.\n";
	mul=1;
	dfs2(1);
	long long tmpp=0;
	for(int i=1;i<=n;i++){
//		cout << cnt[i] << ' ';
		tmpp=(tmpp+cnt[i])%mod;
	}
//	cout << '\n';
//	cout << "mul=" << mul << ".\n";
	ans=(ans+tmpp*mul)%mod;
}
void dfs0(int u){
	for(auto &v:inp[u]){
		if(v==fa[u])	continue;
		G[u].push_back(v);
		fa[v]=u;
		dfs0(v);
	}
}
void dfs(int i){
	if(i>n){
		calc();
		return;
	}
	for(auto &v:G[i]){
		gson[i]=v;
//		cout << "gson[i=" << i << "]=" << v << ".\n";
		dfs(i+1);
	}
	if(G[i].empty())	dfs(i+1);
}
int main(){
	freopen(FILE".in","r",stdin);
	freopen(FILE".out","w",stdout);
	int c,T;
	cin >> c >> T;
	while(T--){
		cin >> n;
		for(int i=1;i<=n;i++){
			G[i].clear();
			inp[i].clear();
			gson[i]=gsiz[i]=0;
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin >> u >> v;
			inp[u].push_back(v);
			inp[v].push_back(u);
		}
		ans=0;
		dfs0(1);
		dfs(1);
//		for(int i=1;i<=n;i++){
//			cout << fa[i] << ' ';
//		}
//		cout << '\n';
		cout << ans << '\n';
	}
	
	return 0;
}
/*
f[i][j]表示i到根节点的轻边期望数量，其中本身的重链长度为j 
考虑选到重边的概率
E(j/(sum+j))=1-E(s/(s+j))
ps[fa][s]就表示了和为s的方案，其中j以ps[i][j]的权参与进去 
转为统计路径重边的期望
一条重边u->fa对答案的贡献是siz[u]
那么就是sum(siz[u]*P(u))，P(u)表示该边被选中的概率
枚举重链长度之和s，设使得和为s的方案数为T(s)，其中每一个方案中son的重链长度总和为G(s,son)，那么P(u)=sum(G(s,son)/T(s)^2)
 
*/
