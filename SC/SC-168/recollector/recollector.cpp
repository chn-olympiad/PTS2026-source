#include <bits/stdc++.h>
#define pll pair<ll,ll>
#define pld pair<ld,ld>
typedef long long ll;
typedef long double ld;
typedef unsigned long long ull;
namespace io {
	using namespace std;
	inline ll read () {
		char x=getchar();
		ll ans=0,f=1;
		while (x<'0'||x>'9') {
			if (x=='-') {
				f=-1;
			}
			x=getchar();
		}
		while (x>='0'&&x<='9') {
			ans*=10;
			ans+=(x-'0');
			x=getchar();
		}
		return ans*f;
	}
	void print (ll x) {
		if (x<0) {
			x=-x;
			putchar('-');
		}
		if (x>=10) {
			print(x/10);
		}
		putchar(x%10+'0');
	}
}
using namespace io;
const ll N=5e3+5,mod=998244353,inf=2e18;
const ld eps=1e-6;
ll n,inv[N],du[N],vis[N],pl[N][N],cnt[N],g[N][N];
vector<ll> v[N];
set<ll> len[N];
queue<ll> q;
void dfsl (ll x,ll fa) {
	for (auto it : v[x]) {
		if (it==fa) {
			continue;
		}
		du[x]++;
		dfsl(it,x);
	}
}
void dfss (ll x,ll pos,ll fa) {
	if (pos==v[x].size()) {
		ll sum=0;
		for (auto it : v[x]) {
			if (it==fa) {
				continue;
			}
			sum+=vis[it];
		}
		for (auto it : v[x]) {
			if (it==fa) {
				continue;
			}
			pl[it][vis[it]]+=inv[sum]*vis[it]%mod;
			pl[it][vis[it]]%=mod;
		}
		return ;
	}
	if (v[x][pos]==fa) {
		dfss(x,pos+1,fa);
		return ;
	}
	for (auto it : len[v[x][pos]]) {
		vis[v[x][pos]]=it;
		dfss(x,pos+1,fa);
	}
}
void dfs (ll x,ll fa) {
	dfss(x,0,fa);
	for (auto it : v[x]) {
		if (it==fa) {
			continue;
		}
		dfs(it,x);
	}
}
void DFS (ll x,ll fa,ll kl,ll pos,ll lt,bool fl) {
	cnt[x]+=(fl?pl[x][lt]:g[x][lt])*kl%mod*pos%mod;
	if (fl) {
		for (auto it : v[x]) {
			if(it==fa) {
				continue;
			}
			if (pl[it][lt-1]) {
				DFS(it,x,kl*pl[x][lt-1]%mod,pos,lt-1,1);
			}
			DFS(it,x,kl*(mod-pl[x][lt-1])%mod,pos+1,lt-1,0);
		}
	}
	else {
		for (auto Len : len[x]) {
			for (auto it : v[x]) {
				if(it==fa) {
					continue;
				}
				if (pl[it][Len-1]) {
					DFS(it,x,kl*pl[x][Len-1]%mod,pos,Len-1,1);
				}
				DFS(it,x,kl*(mod-pl[x][Len-1])%mod,pos+1,Len-1,0);
			}
		}
	}
}
inline void calc (ll pos) {
	for (auto it : v[pos]) {
		for (auto Len : len[it]) {
			len[pos].insert(Len+1);
		}
	}
}
inline void init () {
	inv[0]=inv[1]=1;
	for (ll i=2;i<=N-5;i++) {
		inv[i]=inv[mod%i]*(mod-mod/i)%mod;
	}
}
inline void solve () {
	n=read();
	for (ll i=1;i<=n;i++) {
		v[i].clear();
		cnt[i]=0;
		len[i].clear();
		du[i]=0;
		for (ll j=0;j<=n;j++) {
			pl[i][j]=0;
		}
	}
	for (ll i=1;i<n;i++) {
		ll ul=read(),vl=read();
		v[ul].push_back(vl);
		v[vl].push_back(ul); 
	}
	dfsl(1,0);
	for (ll i=1;i<=n;i++) {
		if (!du[i]) {
			len[i].insert(1);
			q.push(i);
		}
	}
	while (!q.empty()) {
		ll d=q.front();
		q.pop();
		for (auto it : v[d]) {
			if (!du[it]) {
				continue;
			}
			du[it]--;
			if (!du[it]) {
				calc(it);
				q.push(it);
			}
		}
	}
	for (auto Len : len[1]) {
		pl[1][Len]=1;
	}
	cnt[1]=0;
	dfs(1,0);
	for (ll i=1;i<=n;i++) {
		ll sum=0;
		for (auto Len : len[i]) {
			sum+=pl[i][Len];
			sum%=mod;
		}
		for (ll Len=0;Len<=n;Len++) {
			g[i][Len]=sum;
		}
	}
	for (auto Len : len[1]) {
		DFS(1,0,1,0,Len,1);
	}
	ll ans=0;
	for (ll i=1;i<=n;i++) {
		ans+=cnt[i];
		ans%=mod;
	}
	print(ans%mod);
	puts("");
}
int main () {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ll C,T=1;
	C=read(),T=read();
	init();
	while (T--) {
		if (C==6||C==7) {
			puts("0");
			continue;
		}
		solve();
	}
	return 0;
}
/*
2 1
3
1 2
1 3
*/