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
const ll N=2e3+5,mod=1e9+7,inf=2e18;
const ld eps=1e-6;
ll n,f[N][N],dep[N],mx,dis[N];
vector<ll> v[N],num[N];
void dfsl (ll x,ll fa) {
	ll sum=0;
	for (auto it : v[x]) {
		if (it==fa) {
			continue;
		}
		dfsl(it,x);
		for (auto itt : num[it]) {
			num[x].push_back(itt);
			sum=max(sum,itt);
		}
	}
	sum++;
	num[x].push_back(sum);
}
inline void solve () {
	n=read();
	for (ll i=1;i<n;i++) {
		ll ul=read(),vl=read();
		v[ul].push_back(vl);
		v[vl].push_back(ul);
	}
	ll q=read();
	while (q--) {
		ll s=read(),t=read(),opx=read(),opy=read(),rk=read();
		if (!f[s][t]) {
			for (ll i=1;i<=n;i++) {
				dis[i]=i;
				num[i].clear();
			}
			dfsl(s,0);
			for (ll i=1;i<=n;i++) {
				sort(num[i].begin(),num[i].end(),greater<ll>());
//				if (s==2) {
//					cout<<i<<':';
//					for (auto it : num[i]) {
//						cout<<it<<' ';
//					}
//					puts("");
//				}
			}
			sort(dis+1,dis+1+n,[] (ll a,ll b) {
				ll kl=min(num[a].size(),num[b].size());
				for (ll i=0;i<kl;i++) {
					if (num[a][i]==num[b][i]) {
						continue;
					}
					return num[a][i]>num[b][i];
				}
				return num[a].size()>num[b].size();
			});
			ll lt=0;
			for (ll i=1;i<=n;i++) {
				bool fl=0;
				if (num[dis[i]].size()==num[dis[i-1]].size()) {
					fl=1;
					for (ll j=0;j<num[dis[i]].size();j++) {
						if (num[dis[i]][j]==num[dis[i-1]][j]) {
							continue;
						}
						fl=0;
						break;
					}
				}
				if (!fl) {
					lt++;
				}
				f[s][dis[i]]=lt;
			}
		}
		puts(f[s][t]<=rk?"1":"0");
	}
}
int main () {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ll C,T=1;
	C=read();
	while (T--) {
		solve();
	}
	return 0;
}
/*
我们曾默默承受，

破碎的山，午夜的黑。

就在这长夜之后，

凝结一座新宇宙。

那太阳闪耀宇宙，

照亮胚胎，

照亮墓碑。

随无数生命漂流，

向阳而生。
*/