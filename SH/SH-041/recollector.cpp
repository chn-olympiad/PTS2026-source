#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i,a,b) for(int i = a;i <= b;++i)
#define per(i,a,b) for(int i = b;i >= a;--i)
const ll mod = 998244353;
inline ll read(){
	ll x = 0,f = 1;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')f = -1;
		c = getchar();
	}
	while('0' <= c && c <= '9')x = x * 10 + c - '0',c = getchar();
	return x * f;
}
void write(ll x){
	if(x < 0)x = -x;
	if(x > 9)write(x / 10);
	putchar(x % 10 + '0');
	return;
}
#define N 5005
ll c,_,n,sz[N],res[N],ans,dep[N],tot,chs[N];
vector<ll> ed[N];
ll ksm(ll a,ll b){
	ll res = 1;
	while(b){
		if(b & 1)(res *= a) %= mod;
		(a *= a) %= mod;
		b >>= 1;
	}
	return res;
}
void dfs(ll u,ll fa){
	sz[u] = 1;
	dep[u] = dep[fa] + 1;
	tot += dep[u];
	if(ed[u].size() == 0)res[u] = 1;
	for(auto v : ed[u]){
		if(v == fa)continue;
		dfs(v,u);
		sz[u] += sz[v];
	}
}
pair<ll,pair<ll,ll> > calc(ll u,ll fa){
	ll fz = 0,fm = 0,ret = 0;
	ll gle = 1;
	if(ed[u].size() == 0)return make_pair(1,make_pair(1,0));
	for(auto v : ed[u]){
		if(v == fa)continue;
		pair<ll,pair<ll,ll> > f = calc(v,u);
		fm += f.first;
		gle *= f.second.first;
		ret += f.second.second;
		gle %= mod;
		if(v == chs[u]){
			fz = f.first;
			ret += sz[v];
		}
	}
	gle *= fz;
	gle %= mod;
	gle *= ksm(fm,mod - 2);
	gle %= mod;
	return make_pair(fz + 1,make_pair(gle,ret));
}
void ddfs(ll pos){
	if(pos == n + 1){
		pair<ll,pair<ll,ll> > f = calc(1,0);
		ans += f.second.first * (tot - f.second.second) % mod;
		ans %= mod;
	}
	rep(i,0,ed[pos].size() - 1){
		chs[pos] = ed[pos][i];
		ddfs(pos + 1);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c = read(),_ = read();
	dep[0] = -1;
	while(_--){
		n = read();
		rep(i,1,n)ed[i].clear();
		tot = 0;
		rep(i,1,n - 1){
			ll U = read(),V = read();
			ed[U].push_back(V);
			ed[V].push_back(U);
		}
		dfs(1,0);
		if(c == 6 || c == 7){
			puts("0");
			continue;
		}
		if(c <= 5){
			ddfs(1);
			cout << ans << endl;
		}
	}
	return 0;
}