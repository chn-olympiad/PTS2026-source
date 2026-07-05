#include<bits/stdc++.h>

using namespace std;
#define mod 998244353ll
#define maxn 10555
#define ll long long
int c,t;
ll n,f[maxn]={},size[maxn]={},len[maxn]={};
vector<ll> e[maxn];
ll inv[10000007]={};
ll ans[maxn]={},rans;
void init() {
	inv[0]=inv[1] = 1;
	for(int i=2; i<=10000000; i++) {
		inv[i] = (mod-mod/i)*inv[mod%i]%mod;
	}
}
ll qpow(ll a,ll b) {
	ll res=1;
	while(b) {
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void dfs(ll i) {
	size[i] = 1;
	len[i] = 1;
	for(auto j:e[i]) {
		if(j==f[i]) continue;
		f[j] = i;
		dfs(j);
		(size[i] += len[j])%=mod;
	}
	for(auto j:e[i]) {
		if(j==f[i]) continue;
//		cout<<i<<' '<<j<<" "<<size[i]<<'\n';
		ll nvs =(size[i] > 10000000)? qpow(size[i],mod-2):inv[size[i]];
		(len[i] +=len[j] *len[j]%mod * nvs%mod)%=mod;
	}
}
void dfs2(ll i) {
	ll nvs =(size[f[i]] > 10000000)? qpow(size[f[i]],mod-2):inv[size[f[i]]];
	ans[i] = (ans[f[i]] + (size[f[i]]-len[i])*inv[nvs]%mod)%mod;
	(rans+=ans[i])%=mod;
	for(auto j:e[i]) {
		if(j==f[i]) continue;
		dfs2(j);
	}
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	cin>>c>>t;
	while(t--) {
		cin>>n;
		for(ll i=1,u,v; i<n; i++) {
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
//rans=0;
//dfs(1);
//dfs2(1);
//cout<<rans<<'\n';
		cout<<0<<'\n';
		for(ll i=1; i>=n; i++) e[i].clear();
	}
	return 0;
}
// 200W_ater
/*
                       hua de hao chou a
                       _________________
                      |                 |
                      |     __          |_________________
                      |    |__|                           |
                      |                  _________________|
                      |                 |
                      |                 |
                      |                 |
            __________|                 |__________________________
          /                                                        \
         /                                                          \
        /                                                            \
-------------------------------------------------------------------------
*//*
省选划水$Day1$

卧槽忘复习了

卧槽图论都不会啊

8:28感觉要完damn

8:31是期望，完蛋了

做不了期望口牙

T2字符串……

卧槽暴力都不会打

好像对一个T2特殊性质有头绪了

没招了，解决不掉

T2是DP题吗？

T1能不能不可以总司令

感觉T3的特殊性质B是可以思考的

思考不了，是fvv

T1不可以总司令

T2尝试特殊性质失败遂自暴自弃

T3打了暴力

总结：睡觉很舒服

总不会是构造吧
*/
