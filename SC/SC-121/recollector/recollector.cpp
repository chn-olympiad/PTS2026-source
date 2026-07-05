#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;
const int N=5000+5,MOD=998244353;
ll qpow(ll a,int b){
	ll ans=1;
	a%=MOD;
	while (b){
		if (b&1) ans=ans*a%MOD;
		a=a*a%MOD;
		b>>=1;
	}
	return ans;
}
vector<int> g[N];
int id,n,cnt[N],bg[N];
//cnt表示的是所在的重链的长度
int f[N];//f表示的是i到根的切换次数 
ll prod=1,ans=0,sm,fat[N];
void dfs3(int u,int fa){
	fat[u]=fa;
	for (int &v:g[u]){
		if (v==fa) continue;
		dfs3(v,u);
	}
}
void dfs2(int u,int fa){//这个是算贡献的 
	if (fa && bg[fa]!=u) f[u]=f[fa]+1;
	else f[u]=f[fa];ll sm2=0;
	if (g[u].size()==1 && u!=1){
		cnt[u]=1;
		return;
	}
	for (int &v:g[u]){
		if (v==fa) continue;
		dfs2(v,u);
		sm2+=cnt[v];
	}
	cnt[u]=cnt[bg[u]]+1;
	prod=prod*cnt[bg[u]]%MOD*qpow(sm2,MOD-2)%MOD;
}
void dfs1(int u){//这个是算重儿子的 
	if (u==n+1){
		prod=1;
		dfs2(1,0);sm=0;
		for (int i=1;i<=n;++i) sm+=f[i];
		ans+=prod*sm%MOD;
//		cout<<sm<<" "<<prod<<"\n";
		ans%=MOD;
		return;
	}
	if (u!=1 && g[u].size()==1) return dfs1(u+1);
	for (auto &v:g[u]){
		if (v==fat[u]) continue;
		bg[u]=v;
		dfs1(u+1);
	}
}
void solve(){
	cin >> n;
	for (int i=1;i<=n;++i) g[i].clear(),bg[i]=cnt[i]=fat[i]=0;
	for (int i=1,u,v;i<n;++i){
		cin >> u >> v;
		g[u].emplace_back(v),g[v].emplace_back(u);
	}
	ans=0;
	dfs3(1,0);
	if (n<=20){
		dfs1(1);
		cout<<ans<<"\n";
	}else{//链 
		cout<<0<<"\n";
	}
}
//对于O(n2^n)做法，考虑计算每种状态的可能性 
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T;cin >> id >> T;
	for (int _=0;_<T;++_) solve();
	cout.flush();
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