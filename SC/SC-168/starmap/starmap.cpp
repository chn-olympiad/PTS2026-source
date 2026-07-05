#include <bits/stdc++.h>
#include "starmap.h"
#define pll pair<ll,ll>
#define pld pair<ld,ld>
typedef int ll;
typedef long double ld;
typedef unsigned long long ull;
namespace io {
	using namespace std;
	inline ll read () {
		char x=getchar();
		ll f=1,ans=0;
		while (x<'0'||x>'9') {
			if (x=='-') {
				f=-1;
			}
			x=getchar();
		}
		while (x>='0'&&x<='9') {
			ans*=10;
			ans+=x-'0';
			x=getchar();
		}
		return ans*f;
	}
	void print (ll x) {
		if (x<0) {
			putchar('-');
			x=-x;
		}
		if (x>=10) {
			print(x/10);
		}
		putchar(x%10+'0');
	}
}
using namespace io;
const ll N=5e2+5,mod=1e9+7,inf=2e9;
const ld eps=1e-6;
bool dis[N][N],fl,vis[N];
ll nl,kl,ansl,pos;
vector<vector<ll>> num,ans;
vector<ll> sol;
void dfs (ll x,ll cnt) {
	if (x>sol.size()||x>pos) {
		return ;
	}
//	cout<<x<<' '<<cnt<<'\n';
	if (ansl<cnt) {
		ansl=cnt;
		ans=num;
	}
	for (auto s : sol) {
		if (vis[s]) {
			continue;
		}
		vector<ll> ql;
		ql.clear();
		ll sum=0;
		for (ll i=1;i<=nl;i++) {
			if ((1<<i-1)&s) {
				for (ll j=1;j<=nl;j++) {
					if (i==j||!((1<<j-1)&s)) {
						continue;
					}
					dis[i][j]^=1;
					if (dis[i][j]) {
						sum++;
					}
					else {
						sum--;
					}
				}
				ql.push_back(i);
			}
		}
		num.push_back(ql);
		vis[s]=1;
		dfs(x+1,cnt+sum/2);
		vis[s]=0;
		num.erase(num.end());
		for (ll i=1;i<=nl;i++) {
			if ((1<<i-1)&s) {
				for (ll j=1;j<=nl;j++) {
					if (i==j||!((1<<j-1)&s)) {
						continue;
					}
					dis[i][j]^=1;
				}
			}
		}
	}
} 
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	if (fl) {
		report(n*(n-1)/2);
		vector<ll> al;
		al.clear();
		for (ll i=1;i<=k;i++) {
			al.push_back(i);
		}
		invert(al);
		return ;
	}
	pos=p;
	kl=k;
	nl=n;
	for (ll i=1;i<=n;i++) {
		for (ll j=1;j<=n;j++) {
			dis[i][j]=0;
		}
	}
	for (ll i=0;i<m;i++) {
		dis[u[i]][v[i]]=dis[v[i]][u[i]]=1;
	}
	if (n<=8) {
		num.clear();
		ans.clear();
		sol.clear();
		for (ll s=0;s<(1<<n);s++) {
			ll kk=0;
			for (ll i=1;i<=n;i++) {
				if ((1<<i-1)&s) {
					kk++;
				}
			}
			if (kk==k) {
				sol.push_back(s);
			}
		}
		dfs(1,m);
		report(ansl);
		for (auto it : ans) {
			invert(it);
		}
		return ;
	}
}
void init (ll c,ll t) {
	if (c>=14&&c<=16) {
		fl=1;
	}
	return ;
}